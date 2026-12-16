#pragma once

#include <lvgl/lvgl.h>
#include <chrono>
#include <cstdint>
#include "displayapp/apps/Apps.h"
#include "displayapp/screens/Screen.h"
#include "displayapp/Controllers.h"
#include "components/datetime/DateTimeController.h"
#include "components/settings/Settings.h"
#include "components/ble/SimpleWeatherService.h"
#include <optional>
#include "utility/DirtyValue.h"

namespace Pinetime {
  namespace Controllers {
    class Battery;
    class Ble;
    class NotificationManager;
    class MotionController;
  }

  namespace Applications {
    namespace Screens {

      // Sci-fi control panel look with German labels: rounded frame, colored bars,
      // large condensed time, date, battery, bluetooth and steps.
      class WatchFaceBridge : public Screen {
      public:
        WatchFaceBridge(Controllers::DateTime& dateTimeController,
                        const Controllers::Battery& batteryController,
                        const Controllers::Ble& bleController,
                        Controllers::NotificationManager& notificationManager,
                        Controllers::Settings& settingsController,
                        Controllers::MotionController& motionController,
                        Controllers::SimpleWeatherService& weatherService);
        ~WatchFaceBridge() override;

        void Refresh() override;

      private:
        struct Row {
          lv_obj_t* side;
          lv_obj_t* caption;
          lv_obj_t* value;
        };

        lv_obj_t* CreateRect(lv_coord_t x, lv_coord_t y, lv_coord_t w, lv_coord_t h, lv_color_t color, lv_coord_t radius = 0);
        lv_obj_t* CreateLabel(const lv_font_t* font, lv_color_t color, const char* text);
        Row CreateRow(lv_coord_t y, const char* caption, lv_color_t color, bool last);
        void SetRowColor(const Row& row, lv_color_t color);

        Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::minutes>> currentDateTime {};
        Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::days>> currentDate {};
        Utility::DirtyValue<uint8_t> batteryPercentRemaining {};
        Utility::DirtyValue<bool> powerPresent {};
        Utility::DirtyValue<bool> bleConnected {};
        Utility::DirtyValue<bool> bleRadioEnabled {};
        Utility::DirtyValue<uint32_t> stepCount {};
        Utility::DirtyValue<std::optional<Controllers::SimpleWeatherService::CurrentWeather>> currentWeather {};
        Utility::DirtyValue<bool> notificationState {};

        lv_obj_t* topEnd;
        lv_obj_t* labelWeekday;
        lv_obj_t* labelTime;
        lv_obj_t* labelAmPm;
        lv_obj_t* labelDate;
        Row rowBattery;
        Row rowBle;
        Row rowWeather;
        lv_obj_t* weatherIcon;
        Row rowSteps;

        Controllers::DateTime& dateTimeController;
        const Controllers::Battery& batteryController;
        const Controllers::Ble& bleController;
        Controllers::NotificationManager& notificationManager;
        Controllers::Settings& settingsController;
        Controllers::MotionController& motionController;
        Controllers::SimpleWeatherService& weatherService;

        lv_task_t* taskRefresh;
      };
    }

    template <>
    struct WatchFaceTraits<WatchFace::Bridge> {
      static constexpr WatchFace watchFace = WatchFace::Bridge;
      static constexpr const char* name = "Brücke";

      static Screens::Screen* Create(AppControllers& controllers) {
        return new Screens::WatchFaceBridge(controllers.dateTimeController,
                                            controllers.batteryController,
                                            controllers.bleController,
                                            controllers.notificationManager,
                                            controllers.settingsController,
                                            controllers.motionController,
                                            *controllers.weatherController);
      };

      static bool IsAvailable(Pinetime::Controllers::FS& /*filesystem*/) {
        return true;
      }
    };
  }
}
