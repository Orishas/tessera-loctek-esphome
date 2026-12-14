#pragma once
#include "esphome/components/smart_display/plugin_api.h"
#include "model.h"
#include "target.h"

namespace esphome::loctek_esp {
class HeightPopup : public tessera::Popup {
public:
  HeightPopup(const tessera::Plugin *plugin, const tessera::Text &target,
              const tessera::Text &stop)
      : plugin_(plugin), target_(target), stop_(stop) {}
  void open(const tessera::PopupContext &c) override;
  void on_state(JsonObjectConst data) override;
  void on_theme() override { paint(); }
  void on_tap() override;

private:
  enum Control { MINUS, PLUS, CANCEL, STOP, GO, COUNT };
  void paint();
  void add(lv_obj_t *parent, Control id, const char *text, Rect r);
  const tessera::Plugin *plugin_;
  tessera::Text target_, stop_;
  Editor edit_;
  Rect rects_[COUNT]{};
  lv_obj_t *buttons_[COUNT]{}, *labels_[COUNT]{}, *title_{}, *value_{},
      *slider_{};
  bool can_stop_{}, failed_{}, busy_{}, inches_{};
};
} // namespace esphome::loctek_esp
