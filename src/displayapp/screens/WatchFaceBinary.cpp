#include "displayapp/screens/WatchFaceBinary.h"

using namespace Pinetime::Applications::Screens;

namespace {
  constexpr lv_color_t rowColors[3] = {
    LV_COLOR_MAKE(0xff, 0xa8, 0x2e), // hours
    LV_COLOR_MAKE(0x2e, 0xd3, 0xb7), // minutes
    LV_COLOR_MAKE(0x9d, 0x8c, 0xff), // seconds
  };
  constexpr lv_color_t colorSecondary = LV_COLOR_MAKE(0x8c, 0x8c, 0x8c);
  constexpr lv_color_t colorCaption = LV_COLOR_MAKE(0x4a, 0x4a, 0x4a);

  constexpr lv_coord_t dotSize = 26;
  constexpr lv_coord_t pitch = 36;
  constexpr lv_coord_t left = (240 - 5 * pitch - dotSize) / 2;
  constexpr lv_coord_t top = 44;
  constexpr lv_coord_t rowPitch = 46;
  constexpr const char* bitValues[6] = {"32", "16", "8", "4", "2", "1"};
}

WatchFaceBinary::WatchFaceBinary(Controllers::DateTime& dateTimeController, Controllers::Settings& settingsController)
  : dateTimeController {dateTimeController}, settingsController {settingsController} {

  for (uint8_t col = 0; col < nbBits; col++) {
    lv_obj_t* caption = lv_label_create(lv_scr_act(), nullptr);
    lv_obj_set_style_local_text_color(caption, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorCaption);
    lv_label_set_text_static(caption, bitValues[col]);
    lv_obj_align(caption, nullptr, LV_ALIGN_IN_TOP_MID, left + col * pitch + dotSize / 2 - 120, top - 30);
  }

  for (uint8_t row = 0; row < nbRows; row++) {
    for (uint8_t col = 0; col < nbBits; col++) {
      lv_obj_t* dot = lv_obj_create(lv_scr_act(), nullptr);
      lv_obj_set_size(dot, dotSize, dotSize);
      lv_obj_set_pos(dot, left + col * pitch, top + row * rowPitch);
      lv_obj_set_style_local_radius(dot, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_RADIUS_CIRCLE);
      lv_obj_set_style_local_border_width(dot, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 2);
      lv_obj_set_style_local_border_color(dot, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_mix(rowColors[row], LV_COLOR_BLACK, LV_OPA_40));
      lv_obj_set_style_local_bg_color(dot, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, rowColors[row]);
      lv_obj_set_style_local_bg_opa(dot, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);
      dots[row][col] = dot;
    }
  }
  // hours never need the 32 bit
  lv_obj_set_hidden(dots[0][0], true);

  labelTime = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(labelTime, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorSecondary);
  lv_label_set_text_static(labelTime, "");
  lv_obj_align(labelTime, nullptr, LV_ALIGN_IN_BOTTOM_MID, 0, -34);
  lv_obj_set_auto_realign(labelTime, true);

  labelDate = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(labelDate, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorCaption);
  lv_label_set_text_static(labelDate, "");
  lv_obj_align(labelDate, nullptr, LV_ALIGN_IN_BOTTOM_MID, 0, -8);
  lv_obj_set_auto_realign(labelDate, true);

  Refresh();
  taskRefresh = lv_task_create(RefreshTaskCallback, LV_DISP_DEF_REFR_PERIOD, LV_TASK_PRIO_MID, this);
}

WatchFaceBinary::~WatchFaceBinary() {
  lv_task_del(taskRefresh);
  lv_obj_clean(lv_scr_act());
}

void WatchFaceBinary::SetRow(uint8_t row, uint8_t value) {
  for (uint8_t col = 0; col < nbBits; col++) {
    const bool on = (value >> (nbBits - 1 - col)) & 1;
    lv_obj_set_style_local_bg_opa(dots[row][col], LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, on ? LV_OPA_COVER : LV_OPA_TRANSP);
  }
}

void WatchFaceBinary::Refresh() {
  currentDateTime = std::chrono::time_point_cast<std::chrono::seconds>(dateTimeController.CurrentDateTime());
  if (!currentDateTime.IsUpdated()) {
    return;
  }

  uint8_t hour = dateTimeController.Hours();
  const uint8_t minute = dateTimeController.Minutes();
  const uint8_t second = dateTimeController.Seconds();
  const char* suffix = "";
  if (settingsController.GetClockType() == Controllers::Settings::ClockType::H12) {
    suffix = hour < 12 ? " AM" : " PM";
    hour = hour % 12;
    if (hour == 0) {
      hour = 12;
    }
  }

  SetRow(0, hour);
  SetRow(1, minute);
  SetRow(2, second);
  lv_label_set_text_fmt(labelTime, "%02d:%02d:%02d%s", hour, minute, second, suffix);

  currentDate = std::chrono::time_point_cast<std::chrono::days>(currentDateTime.Get());
  if (currentDate.IsUpdated()) {
    lv_label_set_text_fmt(labelDate,
                          "%s %d %s",
                          dateTimeController.DayOfWeekShortToString(),
                          dateTimeController.Day(),
                          dateTimeController.MonthShortToString());
  }
}
