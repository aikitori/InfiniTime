#pragma once

#include <lvgl/lvgl.h>
#include <chrono>
#include <cstdint>
#include "displayapp/apps/Apps.h"
#include "displayapp/screens/Screen.h"
#include "displayapp/Controllers.h"
#include "components/datetime/DateTimeController.h"
#include "components/settings/Settings.h"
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

      // Three concentric rings: hours (outer), minutes (middle) and the daily step goal (inner).
      class WatchFaceRings : public Screen {
      public:
        WatchFaceRings(Controllers::DateTime& dateTimeController,
                       const Controllers::Battery& batteryController,
                       const Controllers::Ble& bleController,
                       Controllers::NotificationManager& notificationManager,
                       Controllers::Settings& settingsController,
                       Controllers::MotionController& motionController);
        ~WatchFaceRings() override;

        void Refresh() override;

      private:
        Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::minutes>> currentDateTime {};
        Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::days>> currentDate {};
        Utility::DirtyValue<uint32_t> stepCount {};
        Utility::DirtyValue<uint8_t> batteryPercentRemaining {};
        Utility::DirtyValue<bool> powerPresent {};
        Utility::DirtyValue<bool> bleConnected {};
        Utility::DirtyValue<bool> notificationState {};

        lv_obj_t* CreateRing(lv_coord_t size, lv_color_t color);

        lv_obj_t* hourRing;
        lv_obj_t* minuteRing;
        lv_obj_t* stepRing;
        lv_obj_t* labelTime;
        lv_obj_t* labelAmPm;
        lv_obj_t* labelDate;
        lv_obj_t* labelSteps;
        lv_obj_t* labelBattery;
        lv_obj_t* labelBle;
        lv_obj_t* notificationDot;

        Controllers::DateTime& dateTimeController;
        const Controllers::Battery& batteryController;
        const Controllers::Ble& bleController;
        Controllers::NotificationManager& notificationManager;
        Controllers::Settings& settingsController;
        Controllers::MotionController& motionController;

        lv_task_t* taskRefresh;
      };
    }

    template <>
    struct WatchFaceTraits<WatchFace::Rings> {
      static constexpr WatchFace watchFace = WatchFace::Rings;
      static constexpr const char* name = "Rings";

      static Screens::Screen* Create(AppControllers& controllers) {
        return new Screens::WatchFaceRings(controllers.dateTimeController,
                                           controllers.batteryController,
                                           controllers.bleController,
                                           controllers.notificationManager,
                                           controllers.settingsController,
                                           controllers.motionController);
      };

      static bool IsAvailable(Pinetime::Controllers::FS& /*filesystem*/) {
        return true;
      }
    };
  }
}
