#include "displayapp/screens/WeatherSymbols.h"

const char* Pinetime::Applications::Screens::Symbols::GetSymbol(const Pinetime::Controllers::SimpleWeatherService::Icons icon,
                                                                const bool isNight) {
  switch (icon) {
    case Pinetime::Controllers::SimpleWeatherService::Icons::Sun:
      if (isNight) {
        return Symbols::moon;
      }
      return Symbols::sun;
      break;
    case Pinetime::Controllers::SimpleWeatherService::Icons::CloudsSun:
      if (isNight) {
        return Symbols::cloudMoon;
      }
      return Symbols::cloudSun;
      break;
    case Pinetime::Controllers::SimpleWeatherService::Icons::Clouds:
      return Symbols::cloud;
      break;
    case Pinetime::Controllers::SimpleWeatherService::Icons::BrokenClouds:
      return Symbols::cloudMeatball;
      break;
    case Pinetime::Controllers::SimpleWeatherService::Icons::Thunderstorm:
      return Symbols::bolt;
      break;
    case Pinetime::Controllers::SimpleWeatherService::Icons::Snow:
      return Symbols::snowflake;
      break;
    case Pinetime::Controllers::SimpleWeatherService::Icons::CloudShowerHeavy:
      return Symbols::cloudShowersHeavy;
      break;
    case Pinetime::Controllers::SimpleWeatherService::Icons::CloudSunRain:
      if (isNight) {
        return Symbols::cloudMoonRain;
      }
      return Symbols::cloudSunRain;
      break;
    case Pinetime::Controllers::SimpleWeatherService::Icons::Smog:
      return Symbols::smog;
      break;
    default:
      return Symbols::ban;
      break;
  }
}

const char* Pinetime::Applications::Screens::Symbols::GetCondition(const Pinetime::Controllers::SimpleWeatherService::Icons icon) {
  switch (icon) {
    case Pinetime::Controllers::SimpleWeatherService::Icons::Sun:
      return "Klar";
    case Pinetime::Controllers::SimpleWeatherService::Icons::CloudsSun:
      return "Leicht bewölkt";
    case Pinetime::Controllers::SimpleWeatherService::Icons::Clouds:
      return "Wolkig";
    case Pinetime::Controllers::SimpleWeatherService::Icons::BrokenClouds:
      return "Stark bewölkt";
    case Pinetime::Controllers::SimpleWeatherService::Icons::CloudShowerHeavy:
      return "Schauer";
    case Pinetime::Controllers::SimpleWeatherService::Icons::CloudSunRain:
      return "Regen";
    case Pinetime::Controllers::SimpleWeatherService::Icons::Thunderstorm:
      return "Gewitter";
    case Pinetime::Controllers::SimpleWeatherService::Icons::Snow:
      return "Schnee";
    case Pinetime::Controllers::SimpleWeatherService::Icons::Smog:
      return "Nebel";
    default:
      return "";
  }
}

const char* Pinetime::Applications::Screens::Symbols::GetSimpleCondition(const Pinetime::Controllers::SimpleWeatherService::Icons icon) {
  switch (icon) {
    case Pinetime::Controllers::SimpleWeatherService::Icons::Sun:
    case Pinetime::Controllers::SimpleWeatherService::Icons::CloudsSun:
      return "Klar";
    case Pinetime::Controllers::SimpleWeatherService::Icons::Clouds:
    case Pinetime::Controllers::SimpleWeatherService::Icons::BrokenClouds:
      return "Bewölkt";
    case Pinetime::Controllers::SimpleWeatherService::Icons::CloudShowerHeavy:
      return "Schauer";
    case Pinetime::Controllers::SimpleWeatherService::Icons::CloudSunRain:
      return "Regen";
    case Pinetime::Controllers::SimpleWeatherService::Icons::Thunderstorm:
      return "Gewitter";
    case Pinetime::Controllers::SimpleWeatherService::Icons::Snow:
      return "Schnee";
    case Pinetime::Controllers::SimpleWeatherService::Icons::Smog:
      return "Nebel";
    default:
      return "";
  }
}
