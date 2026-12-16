#pragma once

#include <lvgl/lvgl.h>

namespace Pinetime {
  namespace Applications {
    namespace Widgets {
      // Frame in the style of the Bridge watch face: a side bar on the left that bends into a top bar.
      // The top bar carries a label (e.g. the time) in black; content goes to the right of contentLeft
      // and below contentTop.
      class ConsoleFrame {
      public:
        static constexpr lv_coord_t sideWidth = 20;
        static constexpr lv_coord_t barHeight = 24;
        static constexpr lv_coord_t contentLeft = sideWidth + 8;
        static constexpr lv_coord_t contentTop = barHeight + 8;

        // barEnd: x where the top bar ends (status icons may sit to the right of it)
        void Create(lv_coord_t barEnd);

        // place a label on the top bar, black text
        void PutOnBar(lv_obj_t* label);
      };
    }
  }
}
