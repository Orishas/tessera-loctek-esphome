#include "loctek_esp.h"
#include "desk_tile.h"

namespace esphome::loctek_esp {

void LoctekEsp::setup() {
  // The id is the tile's id in the manifest; the core makes a DeskTile for every card that shows one.
  add_tile("desk", [this]() { return new DeskTile(this); });
}

}  // namespace esphome::loctek_esp
