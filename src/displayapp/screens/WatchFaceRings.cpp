#include "displayapp/screens/WatchFaceRings.h"

#include "displayapp/screens/Symbols.h"
#include "components/battery/BatteryController.h"
#include "components/ble/BleController.h"
#include "components/ble/NotificationManager.h"
#include "components/motion/MotionController.h"

using namespace Pinetime::Applications::Screens;

namespace {
  constexpr lv_color_t colorHour = LV_COLOR_MAKE(0xff, 0xa8, 0x2e);
  constexpr lv_color_t colorMinute = LV_COLOR_MAKE(0x2e, 0xd3, 0xb7);
  constexpr lv_color_t colorSteps = LV_COLOR_MAKE(0xff, 0x5c, 0x8a);
  constexpr lv_color_t colorText = LV_COLOR_MAKE(0xf2, 0xf2, 0xf2);
  constexpr lv_color_t colorSecondary = LV_COLOR_MAKE(0x8c, 0x8c, 0x8c);
  constexpr lv_color_t colorLow = LV_COLOR_MAKE(0xe8, 0x43, 0x3c);
  constexpr lv_color_t colorBle = LV_COLOR_MAKE(0x37, 0x8a, 0xdd);
  constexpr lv_color_t colorCharging = LV_COLOR_MAKE(0x2e, 0xcc, 0x71);

  constexpr lv_coord_t ringWidth = 11;
  constexpr lv_coord_t ringGap = 3;
}

lv_obj_t* WatchFaceRings::CreateRing(lv_coord_t size, lv_color_t color) {
  lv_obj_t* ring = lv_arc_create(lv_scr_act(), nullptr);
  lv_arc_set_rotation(ring, 270);
  lv_arc_set_bg_angles(ring, 0, 360);
  lv_arc_set_range(ring, 0, 360);
  lv_arc_set_adjustable(ring, false);
  lv_obj_set_size(ring, size, size);
  lv_obj_align(ring, nullptr, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_local_bg_opa(ring, LV_ARC_PART_BG, LV_STATE_DEFAULT, LV_OPA_TRANSP);
  lv_obj_set_style_local_border_width(ring, LV_ARC_PART_BG, LV_STATE_DEFAULT, 0);
  lv_obj_set_style_local_pad_all(ring, LV_ARC_PART_BG, LV_STATE_DEFAULT, 0);
  lv_obj_set_style_local_line_width(ring, LV_ARC_PART_BG, LV_STATE_DEFAULT, ringWidth);
  lv_obj_set_style_local_line_color(ring, LV_ARC_PART_BG, LV_STATE_DEFAULT, lv_color_mix(color, LV_COLOR_BLACK, LV_OPA_20));
  lv_obj_set_style_local_line_width(ring, LV_ARC_PART_INDIC, LV_STATE_DEFAULT, ringWidth);
  lv_obj_set_style_local_line_color(ring, LV_ARC_PART_INDIC, LV_STATE_DEFAULT, color);
  lv_obj_set_style_local_line_rounded(ring, LV_ARC_PART_INDIC, LV_STATE_DEFAULT, true);
  lv_arc_set_value(ring, 0);
  return ring;
}

WatchFaceRings::WatchFaceRings(Controllers::DateTime& dateTimeController,
                               const Controllers::Battery& batteryController,
                               const Controllers::Ble& bleController,
                               Controllers::NotificationManager& notificationManager,
                               Controllers::Settings& settingsController,
                               Controllers::MotionController& motionController)
  : dateTimeController {dateTimeController},
    batteryController {batteryController},
    bleController {bleController},
    notificationManager {notificationManager},
    settingsController {settingsController},
    motionController {motionController} {

  hourRing = CreateRing(240, colorHour);
  minuteRing = CreateRing(240 - 2 * (ringWidth + ringGap), colorMinute);
  stepRing = CreateRing(240 - 4 * (ringWidth + ringGap), colorSteps);

  labelTime = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_font(labelTime, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, &jetbrains_mono_42);
  lv_obj_set_style_local_text_color(labelTime, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorText);
  lv_label_set_text_static(labelTime, "00:00");
  lv_obj_align(labelTime, nullptr, LV_ALIGN_CENTER, 0, -2);

  labelAmPm = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(labelAmPm, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorSecondary);
  lv_label_set_text_static(labelAmPm, "");
  lv_obj_align(labelAmPm, labelTime, LV_ALIGN_OUT_TOP_MID, 0, 2);
  lv_obj_set_auto_realign(labelAmPm, true);

  labelDate = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(labelDate, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorSecondary);
  lv_label_set_text_static(labelDate, "");
  lv_obj_align(labelDate, nullptr, LV_ALIGN_CENTER, 0, -46);
  lv_obj_set_auto_realign(labelDate, true);

  labelSteps = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(labelSteps, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorSteps);
  lv_label_set_text_static(labelSteps, "0");
  lv_obj_align(labelSteps, nullptr, LV_ALIGN_CENTER, 0, 36);
  lv_obj_set_auto_realign(labelSteps, true);

  labelBattery = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(labelBattery, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorSecondary);
  lv_label_set_text_static(labelBattery, "");
  lv_obj_align(labelBattery, nullptr, LV_ALIGN_CENTER, 0, 60);
  lv_obj_set_auto_realign(labelBattery, true);

  labelBle = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(labelBle, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorBle);
  lv_label_set_text_static(labelBle, "");

  notificationDot = lv_obj_create(lv_scr_act(), nullptr);
  lv_obj_set_size(notificationDot, 8, 8);
  lv_obj_set_style_local_radius(notificationDot, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_RADIUS_CIRCLE);
  lv_obj_set_style_local_border_width(notificationDot, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 0);
  lv_obj_set_style_local_bg_color(notificationDot, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, colorHour);
  lv_obj_align(notificationDot, nullptr, LV_ALIGN_CENTER, 0, -66);
  lv_obj_set_hidden(notificationDot, true);

  Refresh();
  taskRefresh = lv_task_create(RefreshTaskCallback, LV_DISP_DEF_REFR_PERIOD, LV_TASK_PRIO_MID, this);
}

WatchFaceRings::~WatchFaceRings() {
  lv_task_del(taskRefresh);
  lv_obj_clean(lv_scr_act());
}

void WatchFaceRings::Refresh() {
  currentDateTime = std::chrono::time_point_cast<std::chrono::minutes>(dateTimeController.CurrentDateTime());
  if (currentDateTime.IsUpdated()) {
    uint8_t hour = dateTimeController.Hours();
    const uint8_t minute = dateTimeController.Minutes();

    lv_arc_set_value(hourRing, (hour % 12) * 30 + minute / 2);
    lv_arc_set_value(minuteRing, minute * 6);

    if (settingsController.GetClockType() == Controllers::Settings::ClockType::H12) {
      lv_label_set_text_static(labelAmPm, hour < 12 ? "AM" : "PM");
      hour = hour % 12;
      if (hour == 0) {
        hour = 12;
      }
    } else {
      lv_label_set_text_static(labelAmPm, "");
    }
    lv_label_set_text_fmt(labelTime, "%02d:%02d", hour, minute);
    lv_obj_align(labelTime, nullptr, LV_ALIGN_CENTER, 0, -2);

    currentDate = std::chrono::time_point_cast<std::chrono::days>(currentDateTime.Get());
    if (currentDate.IsUpdated()) {
      lv_label_set_text_fmt(labelDate,
                            "%s %d %s",
                            dateTimeController.DayOfWeekShortToString(),
                            dateTimeController.Day(),
                            dateTimeController.MonthShortToString());
    }
  }

  stepCount = motionController.NbSteps();
  if (stepCount.IsUpdated()) {
    const uint32_t goal = settingsController.GetStepsGoal();
    const uint32_t steps = stepCount.Get();
    lv_arc_set_value(stepRing, (goal == 0 || steps >= goal) ? 360 : static_cast<int16_t>(steps * 360 / goal));
    lv_label_set_text_fmt(labelSteps, "%lu %s", steps, Symbols::shoe);
  }

  notificationState = notificationManager.AreNewNotificationsAvailable();
  if (notificationState.IsUpdated()) {
    lv_obj_set_hidden(notificationDot, !notificationState.Get());
  }

  batteryPercentRemaining = batteryController.PercentRemaining();
  powerPresent = batteryController.IsPowerPresent();
  if (batteryPercentRemaining.IsUpdated() || powerPresent.IsUpdated()) {
    const uint8_t percent = batteryPercentRemaining.Get();
    if (powerPresent.Get()) {
      lv_label_set_text_fmt(labelBattery, "%s %d%%", Symbols::plug, percent);
    } else {
      lv_label_set_text_fmt(labelBattery, "%d%%", percent);
    }
    lv_obj_set_style_local_text_color(labelBattery,
                                      LV_LABEL_PART_MAIN,
                                      LV_STATE_DEFAULT,
                                      powerPresent.Get() ? colorCharging
                                      : percent > 20     ? colorSecondary
                                                         : colorLow);
  }

  bleConnected = bleController.IsConnected();
  if (bleConnected.IsUpdated() || batteryPercentRemaining.IsUpdated() || powerPresent.IsUpdated()) {
    lv_label_set_text_static(labelBle, bleConnected.Get() ? Symbols::bluetooth : "");
    lv_obj_align(labelBle, labelBattery, LV_ALIGN_OUT_RIGHT_MID, 6, 0);
  }
}
