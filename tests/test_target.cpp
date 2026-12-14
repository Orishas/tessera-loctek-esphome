#include "target.h"
#include <cassert>
#include <cmath>
#include <initializer_list>
using namespace esphome::loctek_esp;

void test_target() {
  Editor edit;
  assert(!edit.ready());
  edit.update(73.5f, 123, 98.4f, 0.1f, true, false);
  assert(edit.value == 984 && !edit.ready());
  edit.adjust(5);
  assert(edit.value == 989 && edit.ready());
  edit.adjust(-5);
  assert(edit.value == 984 && !edit.ready());
  edit.select(9000);
  assert(edit.value == 1230);
  edit.select(0);
  assert(edit.value == 735);
  edit.select(955);
  edit.update(73.5f, 123, 98.4f, 0.1f, true, false);
  assert(edit.value == 955);
  edit.update(73.5f, 123, 98.4f, 0.1f, false, false);
  assert(!edit.ready());
  edit.update(73.5f, 123, 98.4f, 0.1f, true, true);
  assert(!edit.ready());
  edit.update(73.5f, 123, 98.4f, 0.1f, true, false);
  assert(!edit.ready());
  edit.select(955);
  float sent = 0;
  assert(edit.confirm(sent) && sent == 95.5f);
  assert(!edit.confirm(sent));
  edit.update(73.5f, 123, 96, 0.1f, true, false);
  assert(edit.value == 955);
  assert(!edit.ready());
  for (float invalid : {0.f, -1.f, NAN, 124.f}) {
    Editor t;
    t.update(73.5f, 123, invalid, 0.1f, true, false);
    assert(!t.valid);
  }
  Editor t;
  t.update(73.5f, 123, 93, 0.1f, true, false);
  t.select(1120);
  t.update(73.5f, 100, 93, 0.1f, true, false);
  assert(!t.ready() && t.value == 930);
  t.update(123, 73, 93, 0.1f, true, false);
  assert(!t.valid);
  t.update(73, 123, 93, 1, true, false);
  assert(!t.valid);
}
