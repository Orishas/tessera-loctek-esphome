#include "model.h"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace esphome {
namespace loctek_esp {

bool usable(const char *state) {
  return state && *state && strcmp(state, "unavailable") != 0 && strcmp(state, "unknown") != 0;
}

bool parse_number(const char *state, float *out) {
  if (!state || !*state) return false;
  char buf[32];
  if (strlen(state) >= sizeof buf) return false;
  strcpy(buf, state);
  if (isspace(static_cast<unsigned char>(buf[0]))) return false;
  for (char *p = buf; *p; ++p) {
    if (*p == 'x' || *p == 'X') return false;  // strtof reads hex
    if (*p == ',') *p = '.';
  }
  char *end = nullptr;
  float v = strtof(buf, &end);
  if (end == buf || *end != 0 || !std::isfinite(v)) return false;
  if (out) *out = v;
  return true;
}

bool height_text(const char *state, char *out, size_t size, float *value) {
  if (!out || size == 0) return false;
  out[0] = 0;
  float v;
  if (!parse_number(state, &v)) return false;
  int n = snprintf(out, size, "%.1f", v);
  if (n < 0 || size_t(n) >= size) {
    out[0] = 0;
    return false;
  }
  if (value) *value = v;
  return true;
}

bool key_usable(const char *state) { return state && *state && strcmp(state, "unavailable") != 0; }

bool relative_height(float height, float low, float high, int *out) {
  if (!out || !std::isfinite(height) || !std::isfinite(low) || !std::isfinite(high) || high <= low) return false;
  const double fraction = (double(height) - low) / (double(high) - low);
  *out = fraction <= 0 ? 0 : fraction >= 1 ? 100 : int(fraction * 100 + 0.5);
  return true;
}

bool motion_active(const char *state) {
  if (!state) return false;
  static const char *const active[] = {
    "up", "down", "starting", "waiting",
    "Hochfahren", "Runterfahren", "Anfahren", "Warte auf Höhe",
    "Moving up", "Moving down", "Starting", "Waiting for height",
    "Montée", "Descente", "Démarrage", "En attente de la hauteur",
    "Subiendo", "Bajando", "Iniciando", "Esperando altura",
    "Omhoog", "Omlaag", "Starten", "Wachten op hoogte"
  };
  for (auto word : active) if (strcmp(word, state) == 0) return true;
  return false;
}

void Motion::feed(float value, uint32_t now_ms) {
  if (!std::isfinite(value)) return;  // NaN is unequal to everything: it would read as moving on every feed
  if (seen_ && value != last_) {
    changed_ = true;
    changed_ms_ = now_ms;
  }
  last_ = value;
  seen_ = true;
}

void Motion::reset() { seen_ = false; }

bool Motion::moving(uint32_t now_ms) const { return changed_ && now_ms - changed_ms_ < MOVING_MS; }

namespace {
struct Row {
  Key keys[4]{};
  int n = 0;
};
const Key GROUPS[2][3] = {{Key::SIT, Key::STOP, Key::STAND},
                          {Key::PRESET_1, Key::PRESET_2, Key::NONE}};
}  // namespace

Layout lay_out(int w, int h, const Have &have, int gap, int min_key) {
  Layout l;
  l.block = {0, 0, w, h};
  Row groups[4];
  int ng = 0;
  for (const auto &g : GROUPS) {
    Row r;
    for (Key k : g)
      if (k != Key::NONE && have.key[int(k)]) r.keys[r.n++] = k;
    if (r.n) groups[ng++] = r;
  }
  bool wide = have.columns >= 2 && have.rows < 2;
  const int offered = have.rows >= 2 ? 2 : wide ? 1 : 0;
  Row rows[2];
  int nrows = 0;
  for (int i = 0; i < offered && i < ng; ++i) rows[nrows++] = groups[i];
  int row_w = wide ? (w - gap) / 2 : w;
  const auto keep_wide_enough = [&]() {  // a row of too narrow keys is dropped whole
    int kept = 0;
    for (int i = 0; i < nrows; ++i) {
      const int m = rows[i].n;
      if ((row_w - (m - 1) * gap) / m >= min_key) rows[kept++] = rows[i];
      else if (i == 0 && have.key[int(Key::STOP)] && row_w >= min_key)
        rows[kept++] = Row{{Key::STOP}, 1};
    }
    nrows = kept;
  };
  keep_wide_enough();
  int rh = h;
  if (!wide) {
    // Roomy rows leave the block the height of two rows; tight rows are min_key high and leave it at least one.
    int roomy = nrows, tight = nrows;
    while (roomy > 0 && (h - roomy * gap) / (roomy + 2) < min_key) --roomy;
    while (tight > 0 && h - tight * (min_key + gap) < min_key) --tight;
    if (roomy > 0) {
      // Tight only where it gains a row.
      nrows = tight > roomy ? tight : roomy;
      rh = tight > roomy ? min_key : (h - roomy * gap) / (roomy + 2);
    } else {
      // No roomy row. A tile wider than high: the wide rule, with the first group.
      const Row first = rows[0];
      const int stacked = nrows;
      nrows = 0;
      if (offered > 0 && ng > 0 && w > h && h >= min_key) {
        row_w = (w - gap) / 2;
        rows[0] = groups[0];
        nrows = 1;
        keep_wide_enough();
        wide = nrows > 0;
        rh = h;
      }
      // Else tight rows under the block, where one fits.
      if (!wide) {
        row_w = w;
        rows[0] = first;
        nrows = tight < stacked ? tight : stacked;
        rh = min_key;
      }
    }
  }
  if (wide && h < min_key) nrows = 0;
  if (nrows == 0) return l;
  int x0, y0;
  if (wide) {
    l.block = {0, 0, row_w, h};
    x0 = w - row_w;
    y0 = 0;
  } else {
    l.block = {0, 0, w, h - nrows * (rh + gap)};
    x0 = 0;
    y0 = l.block.h + gap;
  }
  for (int i = 0; i < nrows; ++i) {
    const int m = rows[i].n;
    const int kw = (row_w - (m - 1) * gap) / m;
    for (int j = 0; j < m; ++j)
      l.slots[l.count++] = {rows[i].keys[j], {x0 + j * (kw + gap), y0 + i * (rh + gap), kw, rh}};
  }
  return l;
}

Key hit(const Layout &l, int x, int y) {
  for (int i = 0; i < l.count; ++i) {
    const Rect &r = l.slots[i].r;
    if (x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h) return l.slots[i].key;
  }
  return Key::NONE;
}

const char *service_of(Key key, const char *entity) {
  if (key == Key::NONE || !entity || strncmp(entity, "button.", 7) != 0 || !entity[7]) return nullptr;
  return "button.press";
}

bool may_send(Key key, bool height_valid, bool key_entity_usable) {
  return key != Key::NONE && key_entity_usable && (key == Key::STOP || height_valid);
}

void Feedback::set(Key k, bool sent, uint32_t now_ms) {
  key = k;
  failed = !sent;
  at_ms = now_ms;
}

bool Feedback::active(uint32_t now_ms) const {
  return key != Key::NONE && now_ms - at_ms < (failed ? FAILED_MS : PRESSED_MS);
}

Look look_of(Key key, bool usable, bool moving, const Feedback &feedback, uint32_t now_ms) {
  if (!usable) return Look::MUTED;
  if (feedback.key == key && feedback.active(now_ms)) return feedback.failed ? Look::ALERT : Look::PRESSED;
  if (key == Key::STOP && moving) return Look::ACCENT;
  return Look::NORMAL;
}

}  // namespace loctek_esp
}  // namespace esphome
