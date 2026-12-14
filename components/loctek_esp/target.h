#pragma once
#include <algorithm>
#include <cmath>

namespace esphome::loctek_esp {
// Desk v0.3.3 exposes a 0.1 step. Keep the draft in integer tenths.
struct Editor {
  int low{}, high{}, current{}, value{};
  bool valid{}, sent{};
  void update(float min, float max, float height, float step, bool available,
              bool busy) {
    if (sent) return;  // Keep the confirmed target visible as measurements change.
    const bool was_valid = valid;
    valid = available && !busy && min > 0 && max <= 999 && max > min &&
            height >= min && height <= max && std::fabs(step - 0.1f) < 0.0001f;
    if (!valid)
      return;
    const int first = std::lround(min * 10), last = std::lround(max * 10);
    const int measured = std::lround(height * 10);
    valid = first < last && first > 0 && std::fabs(min * 10 - first) < 0.001f &&
            std::fabs(max * 10 - last) < 0.001f;
    if (!was_valid || first != low || last != high || current != measured)
      value = measured;
    low = first;
    high = last;
    current = measured;
  }
  void select(int draft) {
    if (valid && !sent)
      value = std::clamp(draft, low, high);
  }
  void adjust(int delta) { select(value + delta); }
  bool ready() const { return valid && !sent && value != current; }
  bool confirm(float &target) {
    if (!ready())
      return false;
    target = value / 10.0f;
    sent = true;
    return true;
  }
};
} // namespace esphome::loctek_esp
