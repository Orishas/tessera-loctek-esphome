#include "height_popup.h"
#include "parts.h"
#include <cstdio>
#include <cstring>

namespace esphome::loctek_esp {
namespace ui = tessera::ui;
using tessera::Font;
using tessera::Tone;

static lv_obj_t *caption(lv_obj_t *parent, Rect r, Font font,
                         const char *text) {
  auto *label = ui::label(parent, font, theme::INK);
  lv_obj_set_width(label, r.w);
  lv_obj_set_pos(label, r.x, r.y + (r.h - ui::line_height(font)) / 2);
  set_align(label, LV_TEXT_ALIGN_CENTER);
  ui::set_text(label, text);
  return label;
}

void HeightPopup::add(lv_obj_t *parent, Control id, const char *text, Rect r) {
  rects_[id] = r;
  auto *button = buttons_[id] = key_block(parent);
  lv_obj_set_pos(button, r.x, r.y);
  lv_obj_set_size(button, r.w, r.h);
  const Font font = id <= PLUS ? Font::TITLE : Font::BODY;
  labels_[id] = caption(button, {0, 0, r.w, r.h}, font, text);
}

void HeightPopup::open(const tessera::PopupContext &c) {
  const int w = c.width, gap = ui::px(6);
  const int row = std::min(ui::mm(13), (c.height - c.key - 3 * gap) / 3);
  const int top = c.key + gap, bottom = top + 2 * (row + gap);
  const int side = std::min(w / 4, row * 3 / 2);
  title_ = caption(c.parent, {0, 0, w - c.corner, c.key}, Font::BODY,
                   plugin_->text("target"));
  set_align(title_, LV_TEXT_ALIGN_LEFT);
  add(c.parent, MINUS, "-", {0, top, side, row});
  add(c.parent, PLUS, "+", {w - side, top, side, row});
  Font font = Font::BODY;
  for (auto f : {Font::VALUE, Font::HEADLINE, Font::TITLE, Font::BODY_LARGE}) {
    if (ui::line_height(f) <= row &&
        ui::text_width("999.9 cm", f) <= w - 2 * side - gap) {
      font = f;
      break;
    }
  }
  value_ = caption(c.parent, {side, top, w - 2 * side, row}, font, "–");
  slider_ = lv_slider_create(c.parent);
  const int thickness = std::max(ui::px(6), row / 5);
  lv_obj_set_style_bg_opa(slider_, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_size(slider_, w - row, thickness);
  lv_obj_set_pos(slider_, row / 2, top + row + gap + (row - thickness) / 2);
  lv_obj_set_ext_click_area(slider_, (row - thickness) / 2);
  lv_obj_add_event_cb(
      slider_,
      [](lv_event_t *event) {
        auto *self = static_cast<HeightPopup *>(lv_event_get_user_data(event));
        self->edit_.select(lv_slider_get_value(self->slider_));
        self->failed_ = false;
        self->paint();
      },
      LV_EVENT_VALUE_CHANGED, this);
  const int key = (w - 2 * gap) / 3;
  add(c.parent, CANCEL, plugin_->text("cancel"), {0, bottom, key, row});
  add(c.parent, STOP, plugin_->text("stop"), {key + gap, bottom, key, row});
  add(c.parent, GO, plugin_->text("go"),
      {2 * (key + gap), bottom, w - 2 * (key + gap), row});
  paint();
}

void HeightPopup::on_state(JsonObjectConst data) {
  JsonObjectConst entities = data["entities"];
  JsonObjectConst target = entities["target"];
  JsonObjectConst attr = target["attributes"];
  const char *unit = data["attributes"]["unit_of_measurement"] | "";
  bool inches = strcmp(unit, "in") == 0;
  can_stop_ = service_of(Key::STOP, stop_.c_str()) &&
              key_usable(entities["stop"]["state"].as<const char *>());
  busy_ = motion_active(entities["motion"]["state"].as<const char *>());
  float height = 0;
  const bool available =
      can_stop_ && strncmp(target_.c_str(), "number.", 7) == 0 &&
      target_.size() > 7 && (inches || strcmp(unit, "cm") == 0) &&
      strcmp(attr["unit_of_measurement"] | "", unit) == 0 &&
      parse_number(data["state"].as<const char *>(), &height) &&
      parse_number(target["state"].as<const char *>(), nullptr) &&
      attr["min"].is<float>() && attr["max"].is<float>() &&
      attr["step"].is<float>();
  if (inches != inches_)
    edit_.valid = false;
  inches_ = inches;
  edit_.update(attr["min"].as<float>(), attr["max"].as<float>(), height,
               attr["step"].as<float>(), available, busy_);
  paint();
}

void HeightPopup::paint() {
  const bool enabled = edit_.valid && !edit_.sent;
  char buf[24] = "–";
  if (enabled || edit_.sent)
    snprintf(buf, sizeof buf, "%.1f %s", edit_.value / 10.0,
             inches_ ? "in" : "cm");
  ui::set_text(value_, buf);
  ui::set_text(title_, plugin_->text(failed_      ? "failed"
                                     : edit_.sent ? "sent"
                                     : busy_      ? "busy"
                                     : !can_stop_ ? "need_stop"
                                     : !enabled   ? "unavailable"
                                                  : "target"));
  ui::set_text(labels_[CANCEL], plugin_->text(edit_.sent ? "close" : "cancel"));
  ui::set_tone(title_, failed_ ? Tone::ALERT : Tone::NORMAL, theme::INK);
  ui::set_tone(value_, Tone::NORMAL, theme::INK);
  if (enabled) {
    lv_obj_remove_state(slider_, LV_STATE_DISABLED);
    lv_slider_set_range(slider_, edit_.low, edit_.high);
    if (lv_slider_get_value(slider_) != edit_.value)
      lv_slider_set_value(slider_, edit_.value, LV_ANIM_OFF);
  } else
    lv_obj_add_state(slider_, LV_STATE_DISABLED);
  set_style_color(slider_, LV_STYLE_BG_COLOR,
                  ui::tone_color(Tone::NORMAL, theme::TRACK));
  lv_obj_set_style_bg_color(
      slider_, ui::tone_color(Tone::NORMAL, theme::ACCENT), LV_PART_INDICATOR);
  lv_obj_set_style_bg_color(
      slider_, ui::tone_color(Tone::NORMAL, theme::ACCENT), LV_PART_KNOB);
  const bool active[COUNT] = {enabled && edit_.value > edit_.low,
                              enabled && edit_.value < edit_.high, true,
                              can_stop_, edit_.ready()};
  for (int i = 0; i < COUNT; ++i) {
    bool highlight =
        active[i] && (i == GO || (i == STOP && (edit_.sent || busy_)));
    ui::set_fill(buttons_[i], Tone::NORMAL,
                 highlight ? theme::ACCENT : theme::TRACK);
    ui::set_tone(labels_[i], Tone::NORMAL,
                 highlight   ? theme::ON_ACCENT
                 : active[i] ? theme::INK
                             : theme::SUBTLE);
  }
}

void HeightPopup::on_tap() {
  auto p = tessera::tap_point();
  for (int i = 0; i < COUNT; ++i) {
    const auto &r = rects_[i];
    if (p.x < r.x || p.x >= r.x + r.w || p.y < r.y || p.y >= r.y + r.h)
      continue;
    if (i == CANCEL) {
      tessera::close_popup(plugin_);
      return;
    }
    if (i == STOP && can_stop_) {
      if (tessera::action("button.press", roomy::plain(stop_))) {
        tessera::close_popup(plugin_);
        return;
      }
      failed_ = true;
    } else if (i == GO) {
      float target;
      if (!edit_.confirm(target))
        return;
      JsonDocument fields;
      fields["value"] = target;
      failed_ =
          !tessera::action("number.set_value", roomy::plain(target_), fields);
      if (failed_)
        edit_.sent = false;
    } else if ((i == PLUS || i == MINUS) && !edit_.sent) {
      edit_.adjust(i == PLUS ? 5 : -5);
      failed_ = false;
    }
    paint();
    return;
  }
}
} // namespace esphome::loctek_esp
