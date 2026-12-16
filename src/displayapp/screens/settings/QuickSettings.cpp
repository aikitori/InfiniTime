#include "displayapp/screens/settings/QuickSettings.h"
#include "displayapp/widgets/ConsoleFrame.h"
#include "displayapp/DisplayApp.h"
#include "displayapp/screens/Symbols.h"
#include "displayapp/screens/BatteryIcon.h"
#include "components/ble/BleController.h"
#include "displayapp/InfiniTimeTheme.h"

using namespace Pinetime::Applications::Screens;

namespace {
  void ButtonEventHandler(lv_obj_t* obj, lv_event_t event) {
    auto* screen = static_cast<QuickSettings*>(obj->user_data);
    if (event == LV_EVENT_CLICKED) {
      screen->OnButtonEvent(obj);
    }
  }

  enum class ButtonState : lv_state_t {
    NotificationsOn = LV_STATE_CHECKED,
    NotificationsOff = LV_STATE_DEFAULT,
    Sleep = 0x40,
  };
}

QuickSettings::QuickSettings(Pinetime::Applications::DisplayApp* app,
                             const Pinetime::Controllers::Battery& batteryController,
                             Controllers::DateTime& dateTimeController,
                             Controllers::BrightnessController& brightness,
                             Controllers::MotorController& motorController,
                             Pinetime::Controllers::Settings& settingsController,
                             const Controllers::Ble& bleController,
                             const Controllers::AlarmController& alarmController)
  : app {app},
    dateTimeController {dateTimeController},
    brightness {brightness},
    motorController {motorController},
    settingsController {settingsController},
    statusIcons(batteryController, bleController, alarmController) {

  Widgets::ConsoleFrame frame;
  frame.Create(160);
  statusIcons.Create();

  // This is the distance (padding) between all objects on this screen.
  static constexpr uint8_t innerDistance = 10;

  // Time
  label_time = lv_label_create(lv_scr_act(), nullptr);
  lv_label_set_align(label_time, LV_LABEL_ALIGN_CENTER);
  frame.PutOnBar(label_time);

  static constexpr uint8_t barHeight = 20 + innerDistance;
  static constexpr uint8_t buttonHeight = (LV_VER_RES_MAX - barHeight - innerDistance) / 2;
  static constexpr uint8_t buttonWidth = (LV_HOR_RES_MAX - innerDistance) / 2; // wide buttons
  // static constexpr uint8_t buttonWidth = buttonHeight; // square buttons
  static constexpr uint8_t buttonXOffset = (LV_HOR_RES_MAX - buttonWidth * 2 - innerDistance) / 2;

  lv_style_init(&btn_style);
  lv_style_set_radius(&btn_style, LV_STATE_DEFAULT, buttonHeight / 4);
  lv_style_set_bg_color(&btn_style, LV_STATE_DEFAULT, Colors::panelLilac);
  lv_style_set_text_color(&btn_style, LV_STATE_DEFAULT, LV_COLOR_BLACK);
  lv_style_set_text_color(&btn_style, LV_STATE_CHECKED, LV_COLOR_BLACK);

  btn1 = lv_btn_create(lv_scr_act(), nullptr);
  btn1->user_data = this;
  lv_obj_set_event_cb(btn1, ButtonEventHandler);
  lv_obj_add_style(btn1, LV_BTN_PART_MAIN, &btn_style);
  lv_obj_set_size(btn1, buttonWidth, buttonHeight);
  lv_obj_align(btn1, nullptr, LV_ALIGN_IN_TOP_LEFT, buttonXOffset, barHeight);

  btn1_lvl = lv_label_create(btn1, nullptr);

  lv_obj_set_style_local_text_color(btn1_lvl, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);
  lv_label_set_text_static(btn1_lvl, Symbols::sun);

  btn2 = lv_btn_create(lv_scr_act(), nullptr);
  btn2->user_data = this;
  lv_obj_set_event_cb(btn2, ButtonEventHandler);
  lv_obj_add_style(btn2, LV_BTN_PART_MAIN, &btn_style);
  lv_obj_set_size(btn2, buttonWidth, buttonHeight);
  lv_obj_align(btn2, nullptr, LV_ALIGN_IN_TOP_RIGHT, -buttonXOffset, barHeight);

  lv_obj_t* lbl_btn;
  lbl_btn = lv_label_create(btn2, nullptr);
  lv_obj_set_style_local_text_color(lbl_btn, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);
  lv_label_set_text_static(lbl_btn, Symbols::lightbulb);

  btn3 = lv_btn_create(lv_scr_act(), nullptr);
  btn3->user_data = this;
  lv_obj_set_event_cb(btn3, ButtonEventHandler);
  lv_obj_add_style(btn3, LV_BTN_PART_MAIN, &btn_style);
  lv_obj_set_style_local_bg_color(btn3, LV_BTN_PART_MAIN, static_cast<lv_state_t>(ButtonState::NotificationsOff), Colors::panelRed);
  lv_obj_set_style_local_bg_color(btn3, LV_BTN_PART_MAIN, static_cast<lv_state_t>(ButtonState::Sleep), Colors::panelBlue);
  lv_obj_set_size(btn3, buttonWidth, buttonHeight);
  lv_obj_align(btn3, nullptr, LV_ALIGN_IN_BOTTOM_LEFT, buttonXOffset, 0);

  btn3_lvl = lv_label_create(btn3, nullptr);

  lv_obj_set_style_local_text_color(btn3_lvl, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);

  if (settingsController.GetNotificationStatus() == Controllers::Settings::Notification::On) {
    lv_label_set_text_static(btn3_lvl, Symbols::bell);
    lv_obj_set_state(btn3, static_cast<lv_state_t>(ButtonState::NotificationsOn));
  } else if (settingsController.GetNotificationStatus() == Controllers::Settings::Notification::Off) {
    lv_label_set_text_static(btn3_lvl, Symbols::bellSlash);
  } else {
    lv_label_set_text_static(btn3_lvl, Symbols::moonSmall);
    lv_obj_set_state(btn3, static_cast<lv_state_t>(ButtonState::Sleep));
  }

  btn4 = lv_btn_create(lv_scr_act(), nullptr);
  btn4->user_data = this;
  lv_obj_set_event_cb(btn4, ButtonEventHandler);
  lv_obj_add_style(btn4, LV_BTN_PART_MAIN, &btn_style);
  lv_obj_set_size(btn4, buttonWidth, buttonHeight);
  lv_obj_align(btn4, nullptr, LV_ALIGN_IN_BOTTOM_RIGHT, -buttonXOffset, 0);

  lbl_btn = lv_label_create(btn4, nullptr);

  lv_obj_set_style_local_text_color(lbl_btn, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);
  lv_label_set_text_static(lbl_btn, Symbols::cog);

  // pills below each other, like the app menu: symbol on the left, text next to it
  static constexpr lv_coord_t pillGap = 6;
  static constexpr lv_coord_t pillWidth = LV_HOR_RES_MAX - Widgets::ConsoleFrame::contentLeft - 8;
  static constexpr lv_coord_t pillHeight = (LV_VER_RES_MAX - Widgets::ConsoleFrame::contentTop - 3 * pillGap) / 4;
  lv_obj_t* buttons[] = {btn1, btn2, btn3, btn4};
  const char* texts[] = {"", "Taschenlampe", "", "Einstellungen"};
  for (uint8_t i = 0; i < 4; i++) {
    lv_obj_set_size(buttons[i], pillWidth, pillHeight);
    lv_obj_set_pos(buttons[i], Widgets::ConsoleFrame::contentLeft, Widgets::ConsoleFrame::contentTop + i * (pillHeight + pillGap));
    lv_obj_set_style_local_radius(buttons[i], LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_RADIUS_CIRCLE);
    lv_btn_set_layout(buttons[i], LV_LAYOUT_OFF);
    lv_obj_t* icon = lv_obj_get_child_back(buttons[i], nullptr);
    lv_label_set_align(icon, LV_LABEL_ALIGN_CENTER);
    lv_label_set_long_mode(icon, LV_LABEL_LONG_CROP);
    lv_obj_set_width(icon, 34);
    lv_obj_align(icon, nullptr, LV_ALIGN_IN_LEFT_MID, 12, 0);
    lv_obj_t* text = lv_label_create(buttons[i], nullptr);
    lv_obj_set_style_local_text_color(text, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);
    lv_label_set_text_static(text, texts[i]);
    lv_obj_set_pos(text, 56, (pillHeight - lv_obj_get_height(text)) / 2);
    if (buttons[i] == btn3) {
      btn3_txt = text;
    } else if (buttons[i] == btn1) {
      btn1_txt = text;
    }
  }
  UpdateNotificationText();
  UpdateBrightnessText();
  lv_obj_set_style_local_bg_color(btn1, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, Colors::panelPeach);
  lv_obj_set_style_local_bg_color(btn2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, Colors::panelBlue);
  lv_obj_set_style_local_bg_color(btn4, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, Colors::panelLilac);

  Refresh();
  taskRefresh = lv_task_create(RefreshTaskCallback, LV_DISP_DEF_REFR_PERIOD, LV_TASK_PRIO_MID, this);
}

QuickSettings::~QuickSettings() {
  lv_style_reset(&btn_style);
  lv_task_del(taskRefresh);
  lv_obj_clean(lv_scr_act());
  settingsController.SaveSettings();
}

void QuickSettings::Refresh() {
  statusIcons.Update();
  currentDateTime = std::chrono::time_point_cast<std::chrono::minutes>(dateTimeController.CurrentDateTime());
  if (currentDateTime.IsUpdated()) {
    lv_label_set_text(label_time, dateTimeController.FormattedTime().c_str());
  }
}

void QuickSettings::UpdateBrightnessText() {
  switch (brightness.Level()) {
    case Controllers::BrightnessController::Levels::Low:
      lv_label_set_text_static(btn1_txt, "Helligkeit: niedrig");
      break;
    case Controllers::BrightnessController::Levels::Medium:
      lv_label_set_text_static(btn1_txt, "Helligkeit: mittel");
      break;
    default:
      lv_label_set_text_static(btn1_txt, "Helligkeit: hoch");
      break;
  }
}

void QuickSettings::UpdateNotificationText() {
  switch (settingsController.GetNotificationStatus()) {
    case Controllers::Settings::Notification::On:
      lv_label_set_text_static(btn3_txt, "Meldungen an");
      break;
    case Controllers::Settings::Notification::Off:
      lv_label_set_text_static(btn3_txt, "Meldungen aus");
      break;
    default:
      lv_label_set_text_static(btn3_txt, "Schlafmodus");
      break;
  }
}

void QuickSettings::OnButtonEvent(lv_obj_t* object) {
  if (object == btn2) {
    app->StartApp(Apps::FlashLight, DisplayApp::FullRefreshDirections::Up);
  } else if (object == btn1) {

    brightness.Step();
    UpdateBrightnessText();
    settingsController.SetBrightness(brightness.Level());

  } else if (object == btn3) {

    if (settingsController.GetNotificationStatus() == Controllers::Settings::Notification::On) {
      settingsController.SetNotificationStatus(Controllers::Settings::Notification::Off);
      lv_label_set_text_static(btn3_lvl, Symbols::bellSlash);
      lv_obj_set_state(btn3, static_cast<lv_state_t>(ButtonState::NotificationsOff));
    } else if (settingsController.GetNotificationStatus() == Controllers::Settings::Notification::Off) {
      settingsController.SetNotificationStatus(Controllers::Settings::Notification::Sleep);
      lv_label_set_text_static(btn3_lvl, Symbols::moonSmall);
      lv_obj_set_state(btn3, static_cast<lv_state_t>(ButtonState::Sleep));
    } else {
      settingsController.SetNotificationStatus(Controllers::Settings::Notification::On);
      lv_label_set_text_static(btn3_lvl, Symbols::bell);
      lv_obj_set_state(btn3, static_cast<lv_state_t>(ButtonState::NotificationsOn));
      motorController.RunForDuration(35);
    }
    UpdateNotificationText();
  } else if (object == btn4) {
    settingsController.SetSettingsMenu(0);
    app->StartApp(Apps::Settings, DisplayApp::FullRefreshDirections::Up);
  }
}
