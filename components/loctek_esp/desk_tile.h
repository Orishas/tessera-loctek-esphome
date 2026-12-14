#pragma once
#include "esphome/components/smart_display/plugin_api.h"
#include "model.h"

namespace esphome::loctek_esp {

// The desk tile: the height (or the position) on top or at the left, a bar of the position under it, and the keys the
// options give. The decisions are model.h's; this draws them and sends what a tap asks for. A tap writes no state: the
// tile paints from on_state, Motion and Feedback only.
class DeskTile : public tessera::Tile {
 public:
  static constexpr int MASKS = 2;      // SIT and STAND carry a mask of icons.h
  explicit DeskTile(const tessera::Plugin *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &c) override;
  void on_state(JsonObjectConst data) override;
  void on_tick(uint32_t epoch) override;
  void on_theme() override { paint(); }
  void on_tap() override;

 private:
  void paint();
  void paint_block(bool usable, bool moving, bool chosen, const char *note);
  void paint_key(int slot, Look look);
  bool key_takes(Key k) const;
  bool moving(uint32_t now_ms) const { return motion_.moving(now_ms) || status_active_; }

  const tessera::Plugin *plugin_;
  tessera::Text entity_, target_;
  tessera::Text option_[KEYS];
  Have have_{};
  Layout layout_{};
  Rect tile_{};                        // the whole tile: the block while no desk is chosen

  // From on_state.
  bool has_state_ = false, height_valid_ = false, wrong_ = false, status_active_ = false;
  bool has_position_ = false;
  int position_ = 0;
  char height_text_[16]{};
  char unit_[16]{};
  bool key_ok_[KEYS]{};                // the key's entity is under `entities` and key_usable()
  Motion motion_;
  bool painted_moving_ = false, painted_feedback_ = false;
  Feedback feedback_;

  // Parts.
  lv_obj_t *value_{}, *unit_label_{}, *track_{}, *fill_{}, *note_{};
  lv_obj_t *key_[KEYS]{}, *key_main_[KEYS]{}, *key_word_[KEYS]{};   // by slot
  bool key_masked_[KEYS]{};            // by slot: key_main_ is an image of a mask, not a label
  // The masks of SIT and STAND (by Key) at their key's size, made once in create(), and the images' descriptors.
  tessera::List<uint8_t> mask_[MASKS];
  lv_image_dsc_t image_[MASKS]{};
};

}  // namespace esphome::loctek_esp
