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
  namespace Applications {
    namespace Screens {

      // Hours, minutes and seconds as rows of binary dots, with the bit values on top.
      class WatchFaceBinary : public Screen {
      public:
        WatchFaceBinary(Controllers::DateTime& dateTimeController, Controllers::Settings& settingsController);
        ~WatchFaceBinary() override;

        void Refresh() override;

      private:
        static constexpr uint8_t nbRows = 3;
        static constexpr uint8_t nbBits = 6;

        void SetRow(uint8_t row, uint8_t value);

        Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds>> currentDateTime {};
        Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::days>> currentDate {};

        lv_obj_t* dots[nbRows][nbBits];
        lv_obj_t* labelTime;
        lv_obj_t* labelDate;

        Controllers::DateTime& dateTimeController;
        Controllers::Settings& settingsController;
        lv_task_t* taskRefresh;
      };
    }

    template <>
    struct WatchFaceTraits<WatchFace::Binary> {
      static constexpr WatchFace watchFace = WatchFace::Binary;
      static constexpr const char* name = "Binary";

      static Screens::Screen* Create(AppControllers& controllers) {
        return new Screens::WatchFaceBinary(controllers.dateTimeController, controllers.settingsController);
      };

      static bool IsAvailable(Pinetime::Controllers::FS& /*filesystem*/) {
        return true;
      }
    };
  }
}
