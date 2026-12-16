/*  Copyright (C) 2021  Adam Pigg

    This file is part of InfiniTime.

    InfiniTime is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published
    by the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    InfiniTime is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/
#pragma once

#include <FreeRTOS.h>
#include <lvgl/src/lv_core/lv_obj.h>
#include <string>
#include "displayapp/screens/Screen.h"
#include <array>
#include "displayapp/apps/Apps.h"
#include "displayapp/Controllers.h"
#include "Symbols.h"
#include "systemtask/WakeLock.h"

namespace Pinetime {
  namespace Controllers {
    class NavigationService;
    class MotorController;
    class FS;
  }

  namespace Applications {
    namespace Screens {
      class Navigation : public Screen {
      public:
        Navigation(Pinetime::Controllers::NavigationService& nav,
                   Pinetime::Controllers::MotorController& motorController,
                   Pinetime::System::SystemTask& systemTask);
        ~Navigation() override;

        void Refresh() override;
        static bool IsAvailable(Pinetime::Controllers::FS& filesystem);

      private:
        lv_obj_t* imgFlag;
        lv_obj_t* txtNarrative;
        lv_obj_t* txtManDist;
        lv_obj_t* txtUnit;
        lv_obj_t* barProgress;

        Pinetime::Controllers::NavigationService& navService;

        std::string flag;
        std::string narrative;
        std::string manDist;
        int progress = 0;
        int32_t distance = -1;
        char number[12] {};
        char unit[6] {};

        bool alertedNear = false;
        bool alertedNow = false;
        uint8_t pendingPulses = 0;
        uint8_t pulseDuration = 0;
        uint32_t nextPulseAt = 0;

        void AlignDistance();
        void UpdateColor();
        void Buzz(uint8_t pulses, uint8_t duration);

        Pinetime::Controllers::MotorController& motorController;
        Pinetime::System::WakeLock wakeLock;

        lv_task_t* taskRefresh;
      };
    }

    template <>
    struct AppTraits<Apps::Navigation> {
      static constexpr Apps app = Apps::Navigation;
      static constexpr const char* icon = Screens::Symbols::map;

      static Screens::Screen* Create(AppControllers& controllers) {
        return new Screens::Navigation(*controllers.navigationService, controllers.motorController, *controllers.systemTask);
      };

      static bool IsAvailable(Pinetime::Controllers::FS& filesystem) {
        return Screens::Navigation::IsAvailable(filesystem);
      };
    };
  }
}
