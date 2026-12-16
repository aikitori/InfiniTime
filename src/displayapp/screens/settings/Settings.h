#pragma once

#include <array>
#include <memory>
#include "displayapp/screens/Screen.h"
#include "displayapp/screens/ScreenList.h"
#include "displayapp/screens/Symbols.h"
#include "displayapp/screens/List.h"

namespace Pinetime {

  namespace Applications {
    namespace Screens {

      class Settings : public Screen {
      public:
        Settings(DisplayApp* app, Pinetime::Controllers::Settings& settingsController);
        ~Settings() override;

        bool OnTouchEvent(Pinetime::Applications::TouchEvents event) override;

      private:
        DisplayApp* app;
        auto CreateScreenList() const;
        std::unique_ptr<Screen> CreateScreen(unsigned int screenNum) const;

        Controllers::Settings& settingsController;

        static constexpr int entriesPerScreen = 4;

        // Increment this when more space is needed
        static constexpr int nScreens = 4;

        static constexpr std::array<List::Applications, entriesPerScreen * nScreens> entries {{
          {Symbols::sun, "Anzeige", Apps::SettingDisplay},
          {Symbols::eye, "Aufwecken", Apps::SettingWakeUp},
          {Symbols::clock, "Zeitformat", Apps::SettingTimeFormat},
          {Symbols::home, "Zifferblatt", Apps::SettingWatchFace},

          {Symbols::shoe, "Schritte", Apps::SettingSteps},
          {Symbols::heartBeat, "Puls", Apps::SettingHeartRate},
          {Symbols::clock, "Datum & Uhrzeit", Apps::SettingSetDateTime},
          {Symbols::cloudSunRain, "Wetter", Apps::SettingWeatherFormat},

          {Symbols::batteryHalf, "Akku", Apps::BatteryInfo},
          {Symbols::clock, "Zeitsignal", Apps::SettingChimes},
          {Symbols::tachometer, "Schütteln", Apps::SettingShakeThreshold},
          {Symbols::check, "Firmware", Apps::FirmwareValidation},

          {Symbols::shieldAlt, "Funk-Update", Apps::SettingOTA},
          {Symbols::bluetooth, "Bluetooth", Apps::SettingBluetooth},
          {Symbols::list, "Info", Apps::SysInfo},
        }};
        ScreenList<nScreens> screens;
      };
    }
  }
}
