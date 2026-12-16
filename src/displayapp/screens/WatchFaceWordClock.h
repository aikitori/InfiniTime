#pragma once

#include <lvgl/lvgl.h>
#include <chrono>
#include <cstdint>
#include "displayapp/apps/Apps.h"
#include "displayapp/screens/Screen.h"
#include "displayapp/Controllers.h"
#include "components/datetime/DateTimeController.h"
#include "utility/DirtyValue.h"

namespace Pinetime {
  namespace Applications {
    namespace Screens {

      // German word clock: the time is spelled out by lighting up words in a letter grid,
      // in steps of five minutes. Four dots at the bottom show the minutes in between.
      class WatchFaceWordClock : public Screen {
      public:
        explicit WatchFaceWordClock(Controllers::DateTime& dateTimeController);
        ~WatchFaceWordClock() override;

        void Refresh() override;

        static constexpr uint8_t nbRows = 10;
        static constexpr uint8_t nbCols = 11;

      private:
        Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::minutes>> currentDateTime {};

        void Light(uint8_t word);
        void UpdateText();

        // one bit per column for every row
        uint16_t lit[nbRows] {};
        // letters + recolor tags ("#rrggbb " + "#") per row, plus newlines
        char text[nbRows * (nbCols * 2 + 3 * 9) + nbRows] {};

        lv_obj_t* grid;
        lv_obj_t* minuteDots[4];

        Controllers::DateTime& dateTimeController;
        lv_task_t* taskRefresh;
      };
    }

    template <>
    struct WatchFaceTraits<WatchFace::WordClock> {
      static constexpr WatchFace watchFace = WatchFace::WordClock;
      static constexpr const char* name = "Wortuhr";

      static Screens::Screen* Create(AppControllers& controllers) {
        return new Screens::WatchFaceWordClock(controllers.dateTimeController);
      };

      static bool IsAvailable(Pinetime::Controllers::FS& /*filesystem*/) {
        return true;
      }
    };
  }
}
