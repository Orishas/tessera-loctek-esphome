// The pure logic of the loctek_esp tile: what its data says. No LVGL, no Tessera, so the host tests can run it:
// sh tests/run.sh
#pragma once
#include <cstddef>
#include <cstdint>

namespace esphome {
namespace loctek_esp {

// How long after its last change the desk still counts as moving.
static constexpr uint32_t MOVING_MS = 2000;

// A state that carries a value: not null, not "", not "unavailable", not "unknown".
bool usable(const char *state);
// A key's own entity can take a tap: not null, not "", not "unavailable". A button is "unknown" until it is first pressed.
bool key_usable(const char *state);
// The state as a number. A comma counts as a point. False for text that is no number or has anything after it.
bool parse_number(const char *state, float *out);
// One decimal, no unit: 73.5 -> "73.5", 114 -> "114.0". False (and out = "") when the state is no number.
bool height_text(const char *state, char *out, size_t size, float *value = nullptr);
bool motion_active(const char *state);
bool relative_height(float height, float low, float high, int *out);

// Whether the desk moves: its value changed within MOVING_MS. The first value is no change.
struct Motion {
  void feed(float value, uint32_t now_ms);
  bool moving(uint32_t now_ms) const;
  // Forgets the last value: the next feed is a first value, no change (when the source changes, height or position).
  void reset();

 private:
  float last_ = 0;
  uint32_t changed_ms_ = 0;
  bool seen_ = false, changed_ = false;
};

// How long a sent key shows PRESSED, and a key that could not send shows ALERT.
static constexpr uint32_t PRESSED_MS = 1000, FAILED_MS = 2000;

// The keys of the tile, in the order of their groups.
enum class Key : int8_t { NONE = -1, SIT, STAND, STOP, PRESET_1, PRESET_2, COUNT };
static constexpr int KEYS = int(Key::COUNT);
struct Rect {
  int x, y, w, h;
};
struct Slot {
  Key key = Key::NONE;
  Rect r{};
};
struct Layout {
  Rect block{};
  Slot slots[KEYS];
  int count = 0;
};

// Which keys exist: its option is filled in.
struct Have {
  bool key[KEYS]{};
  int columns = 1, rows = 1;
};
// The height block and the keys' places inside w x h. min_key is ui::mm(7).
// Keep Stop in the first row. The second row holds the two positions.
Layout lay_out(int w, int h, const Have &have, int gap, int min_key);
// The key at a point. NONE between keys and on the block.
Key hit(const Layout &l, int x, int y);

const char *service_of(Key key, const char *entity);
bool may_send(Key key, bool height_valid, bool key_entity_usable);

// How a key is drawn.
enum class Look { NORMAL, ACCENT, PRESSED, ALERT, MUTED };
// The last tap: which key, and whether it was sent.
struct Feedback {
  Key key = Key::NONE;
  bool failed = false;
  uint32_t at_ms = 0;
  // Replaces the one before.
  void set(Key k, bool sent, uint32_t now_ms);
  // Whether it still shows: PRESSED_MS when sent, FAILED_MS when not. Survives a wrap of the millisecond clock.
  bool active(uint32_t now_ms) const;
};
Look look_of(Key key, bool usable, bool moving, const Feedback &feedback, uint32_t now_ms);

}  // namespace loctek_esp
}  // namespace esphome
