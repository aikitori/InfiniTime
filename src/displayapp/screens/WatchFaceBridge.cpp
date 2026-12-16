#include "displayapp/screens/WatchFaceBridge.h"

#include "components/battery/BatteryController.h"
#include "components/ble/BleController.h"
#include "components/ble/NotificationManager.h"
#include "components/motion/MotionController.h"
#include "displayapp/screens/WeatherSymbols.h"

using namespace Pinetime::Applications::Screens;

namespace {
  constexpr lv_color_t colorOrange = LV_COLOR_MAKE(0xff, 0x99, 0x00);
  constexpr lv_color_t colorPeach = LV_COLOR_MAKE(0xff, 0xcc, 0x99);
  constexpr lv_color_t colorLilac = LV_COLOR_MAKE(0xcc, 0x99, 0xcc);
  constexpr lv_color_t colorBlue = LV_COLOR_MAKE(0x99, 0x99, 0xff);
  constexpr lv_color_t colorTan = LV_COLOR_MAKE(0xff, 0xaa, 0x66);
  constexpr lv_color_t colorRed = LV_COLOR_MAKE(0xdd, 0x55, 0x44);
  constexpr lv_color_t colorGrey = LV_COLOR_MAKE(0x66, 0x66, 0x77);
  constexpr lv_color_t colorGreen = LV_COLOR_MAKE(0x66, 0xcc, 0x88);
  constexpr lv_color_t colorSky = LV_COLOR_MAKE(0x99, 0xcc, 0xff);

  // frame geometry
  constexpr lv_coord_t sideWidth = 36;
  constexpr lv_coord_t barHeight = 28;
  constexpr lv_coord_t gap = 3;
  constexpr lv_coord_t contentLeft = sideWidth + 10;
  constexpr lv_coord_t rowHeight = 24;
  constexpr lv_coord_t firstRowY = 130;

  constexpr const char* weekdays[] = {"", "MONTAG", "DIENSTAG", "MITTWOCH", "DONNERSTAG", "FREITAG", "SAMSTAG", "SONNTAG"};
  constexpr const char* months[] =
    {"", "JANUAR", "FEBRUAR", "MÄRZ", "APRIL", "MAI", "JUNI", "JULI", "AUGUST", "SEPTEMBER", "OKTOBER", "NOVEMBER", "DEZEMBER"};

}

lv_obj_t* WatchFaceBridge::CreateRect(lv_coord_t x, lv_coord_t y, lv_coord_t w, lv_coord_t h, lv_color_t color, lv_coord_t radius) {
  lv_obj_t* obj = lv_obj_create(lv_scr_act(), nullptr);
  lv_obj_set_pos(obj, x, y);
  lv_obj_set_size(obj, w, h);
  lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, color);
  lv_obj_set_style_local_border_width(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 0);
  lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, radius);
  return obj;
}

lv_obj_t* WatchFaceBridge::CreateLabel(const lv_font_t* font, lv_color_t color, const char* text) {
  lv_obj_t* label = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_font(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, font);
  lv_obj_set_style_local_text_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, color);
  lv_label_set_text_static(label, text);
  return label;
}

WatchFaceBridge::Row WatchFaceBridge::CreateRow(lv_coord_t y, const char* caption, lv_color_t color, bool last) {
  Row row;
  if (last) {
    // round the bottom left corner of the side bar
    row.side = CreateRect(0, y, sideWidth, 240 - y, color, 20);
    CreateRect(0, y, sideWidth, rowHeight / 2, color);
  } else {
    row.side = CreateRect(0, y, sideWidth, rowHeight, color);
  }
  // caption pill: one label with a rounded background
  row.caption = CreateLabel(&bridge_text, LV_COLOR_BLACK, caption);
  lv_label_set_long_mode(row.caption, LV_LABEL_LONG_CROP);
  lv_label_set_align(row.caption, LV_LABEL_ALIGN_RIGHT);
  lv_obj_set_style_local_pad_right(row.caption, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, 9);
  lv_obj_set_style_local_bg_opa(row.caption, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
  lv_obj_set_style_local_bg_color(row.caption, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, color);
  lv_obj_set_style_local_radius(row.caption, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, rowHeight / 2);
  // the capitals sit low in the line box, pull them up to center them
  lv_obj_set_style_local_pad_top(row.caption, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, -1);
  lv_obj_set_size(row.caption, 88, rowHeight);
  lv_obj_set_pos(row.caption, contentLeft, y);
  row.value = CreateLabel(&bridge_text, color, "");
  lv_obj_align(row.value, row.caption, LV_ALIGN_OUT_RIGHT_MID, 8, -1);
  return row;
}

void WatchFaceBridge::SetRowColor(const Row& row, lv_color_t color) {
  lv_obj_set_style_local_bg_color(row.caption, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, color);
  lv_obj_set_style_local_text_color(row.value, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, color);
}

WatchFaceBridge::WatchFaceBridge(Controllers::DateTime& dateTimeController,
                                 const Controllers::Battery& batteryController,
                                 const Controllers::Ble& bleController,
                                 Controllers::NotificationManager& notificationManager,
                                 Controllers::Settings& settingsController,
                                 Controllers::MotionController& motionController,
                                 Controllers::SimpleWeatherService& weatherService)
  : dateTimeController {dateTimeController},
    batteryController {batteryController},
    bleController {bleController},
    notificationManager {notificationManager},
    settingsController {settingsController},
    motionController {motionController},
    weatherService {weatherService} {

  // ---- top elbow: side bar bending into the top bar ----
  const lv_coord_t elbowBottom = firstRowY - gap;
  CreateRect(0, 0, 60, 60, colorOrange, 30);                    // rounded outer corner
  CreateRect(0, 30, sideWidth, elbowBottom - 30, colorOrange);  // side bar
  CreateRect(sideWidth, barHeight, 16, 16, colorOrange);        // filler for the inner corner
  CreateRect(sideWidth, barHeight, 40, 40, LV_COLOR_BLACK, 16); // inner corner
  topEnd = CreateRect(190 + gap, 0, 240 - 190 - gap, barHeight, colorTan, barHeight / 2);
  CreateRect(190 + gap, 0, barHeight / 2, barHeight, colorTan); // square left end of the cap

  // top bar, carrying the weekday
  labelWeekday = CreateLabel(&bridge_text, LV_COLOR_BLACK, "");
  lv_label_set_long_mode(labelWeekday, LV_LABEL_LONG_CROP);
  lv_obj_set_style_local_bg_opa(labelWeekday, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
  lv_obj_set_style_local_bg_color(labelWeekday, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorOrange);
  lv_obj_set_style_local_pad_top(labelWeekday, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, 1);
  lv_obj_set_style_local_pad_left(labelWeekday, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, contentLeft + 4 - 30);
  lv_obj_set_size(labelWeekday, 160, barHeight);
  lv_obj_set_pos(labelWeekday, 30, 0);

  // ---- time and date ----
  labelTime = CreateLabel(&bridge_time, colorPeach, "");
  labelAmPm = CreateLabel(&bridge_text, colorPeach, "");
  labelDate = CreateLabel(&bridge_text, colorOrange, "");

  // ---- readouts ----
  rowBattery = CreateRow(firstRowY, "AKKU", colorLilac, false);
  rowBle = CreateRow(firstRowY + rowHeight + gap, "FUNK", colorBlue, false);
  rowWeather = CreateRow(firstRowY + 2 * (rowHeight + gap), "WETTER", colorSky, false);
  weatherIcon = CreateLabel(&fontawesome_weathericons, colorSky, "");
  rowSteps = CreateRow(firstRowY + 3 * (rowHeight + gap), "SCHRITTE", colorPeach, true);

  Refresh();
  taskRefresh = lv_task_create(RefreshTaskCallback, LV_DISP_DEF_REFR_PERIOD, LV_TASK_PRIO_MID, this);
}

WatchFaceBridge::~WatchFaceBridge() {
  lv_task_del(taskRefresh);
  lv_obj_clean(lv_scr_act());
}

void WatchFaceBridge::Refresh() {
  currentDateTime = std::chrono::time_point_cast<std::chrono::minutes>(dateTimeController.CurrentDateTime());
  if (currentDateTime.IsUpdated()) {
    uint8_t hour = dateTimeController.Hours();
    const uint8_t minute = dateTimeController.Minutes();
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
    lv_obj_align(labelTime, nullptr, LV_ALIGN_IN_TOP_MID, (contentLeft - 8) / 2, 29);
    lv_obj_align(labelAmPm, labelTime, LV_ALIGN_OUT_RIGHT_TOP, 2, 14);

    currentDate = std::chrono::time_point_cast<std::chrono::days>(currentDateTime.Get());
    if (currentDate.IsUpdated()) {
      lv_label_set_text_static(labelWeekday, weekdays[static_cast<uint8_t>(dateTimeController.DayOfWeek())]);
      lv_label_set_text_fmt(labelDate,
                            "%d. %s %d",
                            dateTimeController.Day(),
                            months[static_cast<uint8_t>(dateTimeController.Month())],
                            dateTimeController.Year());
      lv_obj_align(labelDate, nullptr, LV_ALIGN_IN_TOP_MID, (contentLeft - 8) / 2, 105);
    }
  }

  notificationState = notificationManager.AreNewNotificationsAvailable();
  if (notificationState.IsUpdated()) {
    lv_obj_set_style_local_bg_color(topEnd, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, notificationState.Get() ? colorRed : colorTan);
  }

  batteryPercentRemaining = batteryController.PercentRemaining();
  powerPresent = batteryController.IsPowerPresent();
  if (batteryPercentRemaining.IsUpdated() || powerPresent.IsUpdated()) {
    const uint8_t percent = batteryPercentRemaining.Get();
    if (powerPresent.Get()) {
      lv_label_set_text_fmt(rowBattery.value, "%d %% LÄDT", percent);
      SetRowColor(rowBattery, colorGreen);
    } else {
      lv_label_set_text_fmt(rowBattery.value, "%d %%", percent);
      SetRowColor(rowBattery, percent > 20 ? colorLilac : colorRed);
    }
  }

  bleConnected = bleController.IsConnected();
  bleRadioEnabled = bleController.IsRadioEnabled();
  if (bleConnected.IsUpdated() || bleRadioEnabled.IsUpdated()) {
    if (!bleRadioEnabled.Get()) {
      lv_label_set_text_static(rowBle.value, "AUS");
      SetRowColor(rowBle, colorGrey);
    } else if (bleConnected.Get()) {
      lv_label_set_text_static(rowBle.value, "VERBUNDEN");
      SetRowColor(rowBle, colorBlue);
    } else {
      lv_label_set_text_static(rowBle.value, "GETRENNT");
      SetRowColor(rowBle, colorGrey);
    }
  }

  currentWeather = weatherService.Current();
  if (currentWeather.IsUpdated()) {
    const auto& weather = currentWeather.Get();
    if (weather) {
      const bool imperial = settingsController.GetWeatherFormat() == Controllers::Settings::WeatherFormat::Imperial;
      lv_label_set_text_fmt(rowWeather.value,
                            "%d°%c",
                            imperial ? weather->temperature.Fahrenheit() : weather->temperature.Celsius(),
                            imperial ? 'F' : 'C');
      lv_label_set_text_static(weatherIcon, Symbols::GetSymbol(weather->iconId, weatherService.IsNight()));
      SetRowColor(rowWeather, colorSky);
    } else {
      lv_label_set_text_static(rowWeather.value, "KEINE DATEN");
      lv_label_set_text_static(weatherIcon, "");
      SetRowColor(rowWeather, colorGrey);
    }
    lv_obj_align(weatherIcon, rowWeather.value, LV_ALIGN_OUT_RIGHT_MID, 8, -1);
  }

  stepCount = motionController.NbSteps();
  if (stepCount.IsUpdated()) {
    lv_label_set_text_fmt(rowSteps.value, "%lu", stepCount.Get());
  }
}
