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
  }

  namespace Applications {
    namespace Screens {

      // Split-flap clock: hours and minutes on two cards, the top half flips down on every change.
      class WatchFaceFlip : public Screen {
      public:
        WatchFaceFlip(Controllers::DateTime& dateTimeController,
                      const Controllers::Battery& batteryController,
                      const Controllers::Ble& bleController,
                      Controllers::Settings& settingsController);
        ~WatchFaceFlip() override;

        void Refresh() override;

        struct Card {
          lv_obj_t* topLabel;
          lv_obj_t* bottomLabel;
          lv_obj_t* flapTop;
          lv_obj_t* flapTopLabel;
          lv_obj_t* flapBottom;
          lv_obj_t* flapBottomLabel;
          char text[3];
          char next[3];
        };

      private:
        void CreateCard(Card& card, lv_coord_t x);
        lv_obj_t* CreateHalf(lv_coord_t x, lv_coord_t y, lv_color_t color);
        lv_obj_t* CreateDigits(lv_obj_t* parent, lv_coord_t offsetY);
        void Show(Card& card, const char* text, bool animate);

        Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::minutes>> currentDateTime {};
        Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::days>> currentDate {};
        Utility::DirtyValue<uint8_t> batteryPercentRemaining {};
        Utility::DirtyValue<bool> bleConnected {};
        bool firstUpdate = true;

        Card hours {};
        Card minutes {};
        lv_obj_t* labelDate;
        lv_obj_t* labelAmPm;
        lv_obj_t* labelStatus;

        Controllers::DateTime& dateTimeController;
        const Controllers::Battery& batteryController;
        const Controllers::Ble& bleController;
        Controllers::Settings& settingsController;
        lv_task_t* taskRefresh;
      };
    }

    template <>
    struct WatchFaceTraits<WatchFace::Flip> {
      static constexpr WatchFace watchFace = WatchFace::Flip;
      static constexpr const char* name = "Klappzahlen";

      static Screens::Screen* Create(AppControllers& controllers) {
        return new Screens::WatchFaceFlip(controllers.dateTimeController,
                                          controllers.batteryController,
                                          controllers.bleController,
                                          controllers.settingsController);
      };

      static bool IsAvailable(Pinetime::Controllers::FS& /*filesystem*/) {
        return true;
      }
    };
  }
}
