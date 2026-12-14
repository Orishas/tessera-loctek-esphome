#include "model.h"
#include <cassert>
#include <cstdio>
#include <cstring>
using namespace esphome::loctek_esp;
void test_icon();
void test_target();
int main() {
  test_icon();
  test_target();
  assert(service_of(Key::STOP, "button.desk_stop") != nullptr);
  assert(!service_of(Key::STOP, "cover.desk"));
  assert(!service_of(Key::SIT, "switch.desk"));
  assert(!service_of(Key::NONE, "button.desk"));
  assert(key_usable("unknown") && !key_usable("unavailable"));
  assert(may_send(Key::STOP, false, true));
  assert(!may_send(Key::SIT, false, true));
  assert(!may_send(Key::STOP, true, false));
  Have all;
  for (auto &k : all.key)
    k = true;
  auto l = lay_out(300, 300, all, 6, 36);
  assert(!l.count && hit(l, 20, 20) == Key::NONE);
  all.rows = all.columns = 2;
  l = lay_out(300, 300, all, 6, 36);
  assert(l.count == 5 && l.slots[1].key == Key::STOP);
  for (int w = 40; w <= 480; w += 7)
    for (int h = 40; h <= 480; h += 11) {
      auto grid = lay_out(w, h, all, 6, 36);
      bool stop = false;
      for (int i = 0; i < grid.count; i++) {
        auto s = grid.slots[i];
        auto r = s.r;
        assert(r.w >= 36 && r.h >= 36 && r.x + r.w <= w && r.y + r.h <= h);
        assert(hit(grid, r.x + r.w / 2, r.y + r.h / 2) == s.key);
        stop |= s.key == Key::STOP;
      }
      assert(!grid.count || stop);
      assert(hit(grid, -1, -1) == Key::NONE);
    }
  char buf[16];
  assert(height_text("73,5", buf, sizeof buf) && !strcmp(buf, "73.5"));
  assert(!height_text("unknown", buf, sizeof buf));
  assert(!height_text("NaN", buf, sizeof buf));
  assert(!height_text("81cm", buf, sizeof buf));
  int pct = 0;
  assert(relative_height(98, 73, 123, &pct) && pct == 50);
  assert(relative_height(123.4f, 73, 123, &pct) && pct == 100);
  assert(relative_height(66, 73, 123, &pct) && pct == 0);
  assert(!relative_height(90, 73, 73, &pct));
  assert(!relative_height(90, 123, 73, &pct));
  assert(motion_active("Warte auf Höhe") && motion_active("Moving down"));
  assert(motion_active("Démarrage") && motion_active("Bajando") &&
         motion_active("Omhoog"));
  assert(!motion_active("Stillstand") && !motion_active(nullptr));
  Motion motion;
  motion.feed(80, UINT32_MAX - 200);
  assert(!motion.moving(UINT32_MAX - 150));
  motion.feed(81, UINT32_MAX - 100);
  assert(motion.moving(500) && !motion.moving(1899));
  for (int mask = 0; mask < (1 << KEYS); mask++) {
    for (int k = 0; k < KEYS; k++)
      all.key[k] = (mask & (1 << k)) != 0;
    for (int cols = 1; cols <= 2; cols++)
      for (int rows = 1; rows <= 2; rows++) {
        all.columns = cols;
        all.rows = rows;
        auto grid = lay_out(200 * cols, 200 * rows, all, 6, 38);
        assert(hit(grid, grid.block.x, grid.block.y) == Key::NONE);
        if (cols == 1 && rows == 1)
          assert(grid.count == 0);
        bool seen[KEYS] = {};
        for (int i = 0; i < grid.count; i++) {
          int k = int(grid.slots[i].key);
          assert(k >= 0 && k < KEYS && all.key[k] && !seen[k]);
          seen[k] = true;
        }
        if (cols == 2 && rows == 2)
          for (int k = 0; k < KEYS; k++)
            assert(seen[k] == all.key[k]);
      }
  }
  puts("Desk controls and layout OK");
}
