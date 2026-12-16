#include "displayapp/screens/AppPills.h"

#include "displayapp/DisplayApp.h"
#include "displayapp/InfiniTimeTheme.h"
#include "displayapp/widgets/ConsoleFrame.h"
#include "components/settings/Settings.h"

using namespace Pinetime::Applications::Screens;
using Pinetime::Applications::Widgets::ConsoleFrame;

namespace {
  const char* AppName(Pinetime::Applications::Apps app) {
    using Pinetime::Applications::Apps;
    switch (app) {
      case Apps::StopWatch:
        return "Stoppuhr";
      case Apps::Alarm:
        return "Wecker";
      case Apps::Timer:
        return "Timer";
      case Apps::Steps:
        return "Schritte";
      case Apps::HeartRate:
        return "Puls";
      case Apps::Music:
        return "Musik";
      case Apps::Paint:
        return "Malen";
      case Apps::Paddle:
        return "Pong";
      case Apps::Twos:
        return "2048";
      case Apps::Dice:
        return "Würfel";
      case Apps::Metronome:
        return "Metronom";
      case Apps::Navigation:
        return "Navigation";
      case Apps::Calculator:
        return "Rechner";
      case Apps::Weather:
        return "Wetter";
      case Apps::Motion:
        return "Bewegung";
      default:
        return "";
    }
  }

  void ClickHandler(lv_obj_t* obj, lv_event_t event) {
    if (event == LV_EVENT_CLICKED) {
      static_cast<AppPills*>(obj->user_data)->OnClicked(obj);
    }
  }

  constexpr lv_color_t pillColors[] = {Colors::panelOrange, Colors::panelLilac, Colors::panelBlue, Colors::panelPeach, Colors::panelLilac};
  constexpr lv_coord_t gap = 6;
  constexpr lv_coord_t pillWidth = LV_HOR_RES_MAX - ConsoleFrame::contentLeft - 10;
  constexpr lv_coord_t pillHeight =
    (LV_VER_RES_MAX - ConsoleFrame::contentTop - (AppPills::appsPerScreen - 1) * gap) / AppPills::appsPerScreen;
}

AppPills::AppPills(uint8_t screenID,
                   uint8_t numScreens,
                   DisplayApp* app,
                   Controllers::Settings& settingsController,
                   const Controllers::Battery& batteryController,
                   const Controllers::Ble& bleController,
                   const Controllers::AlarmController& alarmController,
                   Controllers::DateTime& dateTimeController,
                   const std::array<Tile::Applications, appsPerScreen>& applications)
  : app {app},
    dateTimeController {dateTimeController},
    pageIndicator(screenID, numScreens),
    statusIcons(batteryController, bleController, alarmController) {
  settingsController.SetAppMenu(screenID);

  ConsoleFrame frame;
  frame.Create(160);
  statusIcons.Create();
  lv_obj_align(statusIcons.GetObject(), lv_scr_act(), LV_ALIGN_IN_TOP_RIGHT, -8, 0);

  labelTime = lv_label_create(lv_scr_act(), nullptr);
  frame.PutOnBar(labelTime);

  pageIndicator.Create();

  for (uint8_t i = 0; i < appsPerScreen; i++) {
    apps[i] = applications[i].application;
    if (apps[i] == Apps::None) {
      continue;
    }
    const lv_color_t color = applications[i].enabled ? pillColors[i % 5] : Colors::bgAlt;

    lv_obj_t* pill = lv_btn_create(lv_scr_act(), nullptr);
    lv_obj_set_pos(pill, ConsoleFrame::contentLeft, ConsoleFrame::contentTop + i * (pillHeight + gap));
    lv_obj_set_size(pill, pillWidth, pillHeight);
    lv_btn_set_layout(pill, LV_LAYOUT_OFF);
    lv_obj_set_style_local_radius(pill, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_RADIUS_CIRCLE);
    lv_obj_set_style_local_bg_color(pill, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, color);
    lv_obj_set_style_local_bg_color(pill, LV_BTN_PART_MAIN, LV_STATE_PRESSED, LV_COLOR_WHITE);
    lv_obj_set_style_local_border_width(pill, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, 0);
    pill->user_data = this;
    lv_obj_set_event_cb(pill, ClickHandler);
    if (!applications[i].enabled) {
      lv_obj_set_click(pill, false);
    }
    buttons[i] = pill;

    lv_obj_t* icon = lv_label_create(pill, nullptr);
    lv_obj_set_style_local_text_color(icon, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);
    lv_label_set_text_static(icon, applications[i].icon);
    lv_label_set_align(icon, LV_LABEL_ALIGN_CENTER);
    lv_label_set_long_mode(icon, LV_LABEL_LONG_CROP);
    lv_obj_set_width(icon, 34);
    lv_obj_align(icon, nullptr, LV_ALIGN_IN_LEFT_MID, 12, 0);

    lv_obj_t* name = lv_label_create(pill, nullptr);
    lv_obj_set_style_local_text_color(name, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);
    lv_label_set_text_static(name, AppName(apps[i]));
    lv_obj_align(name, icon, LV_ALIGN_OUT_RIGHT_MID, 10, 0);
  }

  Refresh();
  taskRefresh = lv_task_create(RefreshTaskCallback, LV_DISP_DEF_REFR_PERIOD, LV_TASK_PRIO_MID, this);
}

AppPills::~AppPills() {
  lv_task_del(taskRefresh);
  lv_obj_clean(lv_scr_act());
}

void AppPills::Refresh() {
  statusIcons.Update();
  currentDateTime = std::chrono::time_point_cast<std::chrono::minutes>(dateTimeController.CurrentDateTime());
  if (currentDateTime.IsUpdated()) {
    lv_label_set_text(labelTime, dateTimeController.FormattedTime().c_str());
  }
}

void AppPills::OnClicked(lv_obj_t* obj) {
  for (uint8_t i = 0; i < appsPerScreen; i++) {
    if (buttons[i] == obj) {
      app->StartApp(apps[i], DisplayApp::FullRefreshDirections::Up);
      running = false;
      return;
    }
  }
}
