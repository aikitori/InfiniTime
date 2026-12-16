#pragma once

#include <array>
#include <chrono>
#include <cstdint>
#include <lvgl/lvgl.h>
#include "displayapp/screens/Screen.h"
#include "displayapp/screens/Tile.h"
#include "displayapp/widgets/PageIndicator.h"
#include "displayapp/widgets/StatusIcons.h"
#include "utility/DirtyValue.h"

namespace Pinetime {
  namespace Applications {
    namespace Screens {

      // App menu page in the style of the Bridge watch face: a list of colored pills with
      // symbol and name, inside the console frame.
      class AppPills : public Screen {
      public:
        static constexpr uint8_t appsPerScreen = 5;

        AppPills(uint8_t screenID,
                 uint8_t numScreens,
                 DisplayApp* app,
                 Controllers::Settings& settingsController,
                 const Controllers::Battery& batteryController,
                 const Controllers::Ble& bleController,
                 const Controllers::AlarmController& alarmController,
                 Controllers::DateTime& dateTimeController,
                 const std::array<Tile::Applications, appsPerScreen>& applications);
        ~AppPills() override;

        void Refresh() override;
        void OnClicked(lv_obj_t* obj);

      private:
        DisplayApp* app;
        Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::minutes>> currentDateTime {};
        Controllers::DateTime& dateTimeController;

        lv_task_t* taskRefresh;
        lv_obj_t* labelTime;
        lv_obj_t* buttons[appsPerScreen] {};
        Apps apps[appsPerScreen];

        Widgets::PageIndicator pageIndicator;
        Widgets::StatusIcons statusIcons;
      };
    }
  }
}
