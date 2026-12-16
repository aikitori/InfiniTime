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
#include "displayapp/screens/Navigation.h"
#include <cstdint>
#include "displayapp/DisplayApp.h"
#include "components/ble/NavigationService.h"
#include "components/motor/MotorController.h"
#include "displayapp/InfiniTimeTheme.h"

using namespace Pinetime::Applications::Screens;

/* Notes about the navigation icons :
 *  - Icons are generated from a TTF font converted in PNG images. Those images are all appended
 *    vertically into a single PNG images. Since LVGL support images width and height up to
 *    2048 px, the icons needs to be split into 2 separate PNG pictures. More info in
 *    src/displayapp/fonts/README.md
 *  - To make the handling of those icons easier, they must all have the same width and height
 *  - Those PNG are then converted into BINARY format using the classical image generator
 *    (in src/resources/generate-img.py)
 *  - The array `iconMap` maps each icon with an index. This index corresponds to the position of
 *    the icon in the file. All index lower than 25 (`maxIconsPerFile`) represent icons located
 *    in the first file (navigation0.bin). All the other icons are located in the second file
 *    (navigation1.bin). Since all icons have the same height, this index must be multiplied by
 *    80px (`iconHeight`) to get the actual position (in pixels) of the icon in the image.
 * - This is how the images are laid out in the PNG files :
 *  *---------------*
 *  | ICON 0        |
 *  | FILE 0        |
 *  | INDEX = 0     |
 *  | PIXEL# = 0    |
 *  *---------------*
 *  | ICON 1        |
 *  | FILE 0        |
 *  | INDEX = 1     |
 *  | PIXEL# = -80  |
 *  *---------------*
 *  | ICON 2        |
 *  | FILE 0        |
 *  | INDEX = 2     |
 *  | PIXEL# = -160 |
 *  *---------------*
 *  |     ...       |
 *  *---------------*
 *  | ICON 25       |
 *  | FILE 1        |
 *  | INDEX = 25    |
 *  | PIXEL# = 0    |
 *  *---------------*
 *  | ICON 26       |
 *  | FILE 1        |
 *  | INDEX = 26    |
 *  | PIXEL# = -80  |
 *  *---------------*
 *   - The source images are located in `src/resources/navigation0.png` and `src/resources/navigation1.png`
 */

namespace {
  struct Icon {
    const char* fileName;
    int16_t offset;
  };

  constexpr int16_t iconSize = 80;
  constexpr uint8_t flagIndex = 18;
  constexpr uint8_t maxIconsPerFile = 25;
  constexpr const char* iconFiles[] = {"F:/images/navigation0.bin", "F:/images/navigation1.bin"};

  constexpr std::array<std::pair<const char*, uint8_t>, 86> iconMap = {{
    {"arrive-left", 1},
    {"arrive-right", 2},
    {"arrive-straight", 0},
    {"arrive", 0},
    {"close", 3},
    {"continue-left", 5},
    {"continue-right", 6},
    {"continue-slight-left", 7},
    {"continue-slight-right", 8},
    {"continue-straight", 4},
    {"continue-uturn", 9},
    {"continue", 4},
    {"depart-left", 11},
    {"depart-right", 12},
    {"depart-straight", 10},
    {"end-of-road-left", 13},
    {"end-of-road-right", 14},
    {"ferry", 15},
    {"flag", 16},
    {"fork-left", 18},
    {"fork-right", 19},
    {"fork-slight-left", 20},
    {"fork-slight-right", 21},
    {"fork-straight", 22},
    {"invalid", 4},
    {"invalid-left", 5},
    {"invalid-right", 6},
    {"invalid-slight-left", 7},
    {"invalid-slight-right", 8},
    {"invalid-straight", 4},
    {"invalid-uturn", 9},
    {"merge-left", 23},
    {"merge-right", 24},
    {"merge-slight-left", 25},
    {"merge-slight-right", 26},
    {"merge-straight", 4},
    {"new-name-left", 5},
    {"new-name-right", 6},
    {"new-name-sharp-left", 27},
    {"new-name-sharp-right", 28},
    {"new-name-slight-left", 7},
    {"new-name-slight-right", 8},
    {"new-name-straight", 4},
    {"notification-left", 5},
    {"notification-right", 6},
    {"notification-sharp-left", 27},
    {"notification-sharp-right", 37},
    {"notification-slight-left", 7},
    {"notification-slight-right", 8},
    {"notification-straight", 4},
    {"off-ramp-left", 29},
    {"off-ramp-right", 30},
    {"off-ramp-slight-left", 31},
    {"off-ramp-slight-right", 32},
    {"on-ramp-left", 5},
    {"on-ramp-right", 6},
    {"on-ramp-sharp-left", 27},
    {"on-ramp-sharp-right", 37},
    {"on-ramp-slight-left", 7},
    {"on-ramp-slight-right", 8},
    {"on-ramp-straight", 4},
    {"rotary", 33},
    {"rotary-left", 34},
    {"rotary-right", 35},
    {"rotary-sharp-left", 36},
    {"rotary-sharp-right", 37},
    {"rotary-slight-left", 38},
    {"rotary-slight-right", 39},
    {"rotary-straight", 40},
    {"roundabout", 33},
    {"roundabout-left", 34},
    {"roundabout-right", 35},
    {"roundabout-sharp-left", 36},
    {"roundabout-sharp-right", 37},
    {"roundabout-slight-left", 38},
    {"roundabout-slight-right", 39},
    {"roundabout-straight", 40},
    {"turn-left", 5},
    {"turn-right", 6},
    {"turn-sharp-left", 27},
    {"turn-sharp-right", 37},
    {"turn-slight-left", 7},
    {"turn-slight-right", 8},
    {"turn-straight", 4},
    {"updown", 41},
    {"uturn", 9},
  }};

  Icon GetIcon(uint8_t index) {
    return {iconFiles[index / maxIconsPerFile], static_cast<int16_t>(-iconSize * (index % maxIconsPerFile))};
  }

  Icon GetIcon(std::string_view icon) {
    for (const auto& iter : iconMap) {
      if (iter.first == icon) {
        return GetIcon(iter.second);
      }
    }
    return GetIcon(flagIndex);
  }

  constexpr lv_color_t colorFar = LV_COLOR_MAKE(0x40, 0xd0, 0xff);
  constexpr lv_color_t colorNear = LV_COLOR_MAKE(0xff, 0xd0, 0x30);
  constexpr lv_color_t colorNow = LV_COLOR_MAKE(0xff, 0x77, 0x00);

  constexpr int32_t nearDistance = 200; // m, one short buzz
  constexpr int32_t nowDistance = 30;   // m, two buzzes

  // "150 m", "1.2 km", "350ft", "0,5 mi" -> number and unit as text, distance in meters (-1 if unknown)
  int32_t ParseDistance(const std::string& text, char* number, size_t numberSize, char* unit, size_t unitSize) {
    size_t n = 0;
    size_t i = 0;
    while (i < text.size() && text[i] == ' ') {
      i++;
    }
    int32_t whole = 0;
    int32_t fraction = 0;
    int32_t fractionScale = 1;
    bool inFraction = false;
    bool any = false;
    for (; i < text.size(); i++) {
      char c = text[i];
      if (c >= '0' && c <= '9') {
        any = true;
        if (inFraction) {
          if (fractionScale < 1000) {
            fraction = fraction * 10 + (c - '0');
            fractionScale *= 10;
          }
        } else {
          whole = whole * 10 + (c - '0');
        }
      } else if ((c == '.' || c == ',') && !inFraction) {
        inFraction = true;
        c = '.';
      } else {
        break;
      }
      if (n + 1 < numberSize) {
        number[n++] = c;
      }
    }
    number[n] = '\0';
    while (i < text.size() && text[i] == ' ') {
      i++;
    }
    size_t u = 0;
    for (; i < text.size() && u + 1 < unitSize; i++) {
      char c = text[i];
      unit[u++] = (c >= 'a' && c <= 'z') ? static_cast<char>(c - 'a' + 'A') : c;
    }
    unit[u] = '\0';
    if (!any) {
      return -1;
    }
    int32_t factor = 1; // meters
    if (unit[0] == 'K') {
      factor = 1000;
    } else if (unit[0] == 'M' && unit[1] == 'I') {
      factor = 1609;
    } else if (unit[0] == 'F') {
      return (whole * 3048 + fraction * 3048 / fractionScale) / 10000;
    }
    return whole * factor + fraction * factor / fractionScale;
  }
}

/**
 * Navigation watchapp: large turn icon and distance, keeps the display on and
 * vibrates before the next turn.
 */
Navigation::Navigation(Pinetime::Controllers::NavigationService& nav,
                       Pinetime::Controllers::MotorController& motorController,
                       Pinetime::System::SystemTask& systemTask)
  : navService(nav), motorController {motorController}, wakeLock(systemTask) {
  wakeLock.Lock();

  const auto& image = GetIcon("flag");
  imgFlag = lv_img_create(lv_scr_act(), nullptr);
  lv_img_set_auto_size(imgFlag, false);
  lv_obj_set_size(imgFlag, iconSize, iconSize);
  lv_img_set_src(imgFlag, image.fileName);
  lv_img_set_offset_x(imgFlag, 0);
  lv_img_set_offset_y(imgFlag, image.offset);
  lv_obj_set_style_local_image_recolor_opa(imgFlag, LV_IMG_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
  lv_obj_set_style_local_image_recolor(imgFlag, LV_IMG_PART_MAIN, LV_STATE_DEFAULT, colorFar);
  lv_obj_align(imgFlag, nullptr, LV_ALIGN_IN_TOP_MID, 0, 4);

  txtManDist = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(txtManDist, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_WHITE);
  lv_obj_set_style_local_text_font(txtManDist, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, &bridge_time);
  lv_label_set_text_static(txtManDist, "--");

  txtUnit = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(txtUnit, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_WHITE);
  lv_obj_set_style_local_text_font(txtUnit, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, &bridge_text);
  lv_label_set_text_static(txtUnit, "");
  AlignDistance();

  // instruction text, usually containing the street name
  txtNarrative = lv_label_create(lv_scr_act(), nullptr);
  lv_label_set_long_mode(txtNarrative, LV_LABEL_LONG_DOT);
  lv_label_set_align(txtNarrative, LV_LABEL_ALIGN_CENTER);
  lv_obj_set_style_local_text_color(txtNarrative, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_WHITE);
  lv_obj_set_style_local_text_line_space(txtNarrative, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, 0);
  lv_obj_set_size(txtNarrative, LV_HOR_RES - 4, 3 * 23);
  lv_obj_set_pos(txtNarrative, 2, 160);
  lv_label_set_text_static(txtNarrative, "");

  // Route Progress
  barProgress = lv_bar_create(lv_scr_act(), nullptr);
  lv_obj_set_size(barProgress, 240, 4);
  lv_obj_align(barProgress, nullptr, LV_ALIGN_IN_BOTTOM_MID, 0, 0);
  lv_obj_set_style_local_radius(barProgress, LV_BAR_PART_BG, LV_STATE_DEFAULT, 0);
  lv_obj_set_style_local_radius(barProgress, LV_BAR_PART_INDIC, LV_STATE_DEFAULT, 0);
  lv_obj_set_style_local_bg_color(barProgress, LV_BAR_PART_BG, LV_STATE_DEFAULT, lv_color_hex(0x222222));
  lv_obj_set_style_local_bg_color(barProgress, LV_BAR_PART_INDIC, LV_STATE_DEFAULT, Colors::orange);
  lv_bar_set_range(barProgress, 0, 100);
  lv_bar_set_value(barProgress, 0, LV_ANIM_OFF);

  taskRefresh = lv_task_create(RefreshTaskCallback, LV_DISP_DEF_REFR_PERIOD, LV_TASK_PRIO_MID, this);
}

Navigation::~Navigation() {
  lv_task_del(taskRefresh);
  lv_obj_clean(lv_scr_act());
}

void Navigation::AlignDistance() {
  // number and unit centered together below the icon
  const lv_coord_t width = lv_obj_get_width(txtManDist) + (unit[0] ? 6 + lv_obj_get_width(txtUnit) : 0);
  lv_obj_set_pos(txtManDist, (LV_HOR_RES - width) / 2, iconSize + 4);
  lv_obj_align(txtUnit, txtManDist, LV_ALIGN_OUT_RIGHT_BOTTOM, 6, -8);
}

void Navigation::Buzz(uint8_t pulses, uint8_t duration) {
  motorController.RunForDuration(duration);
  pendingPulses = pulses - 1;
  pulseDuration = duration;
  nextPulseAt = lv_tick_get() + duration + 200;
}

void Navigation::UpdateColor() {
  lv_color_t color = colorFar;
  if (distance >= 0 && distance <= nowDistance) {
    color = colorNow;
  } else if (distance >= 0 && distance <= nearDistance) {
    color = colorNear;
  }
  lv_obj_set_style_local_image_recolor(imgFlag, LV_IMG_PART_MAIN, LV_STATE_DEFAULT, color);
}

void Navigation::Refresh() {
  if (pendingPulses > 0 && lv_tick_elaps(nextPulseAt) < 0x80000000) {
    motorController.RunForDuration(pulseDuration);
    pendingPulses--;
    nextPulseAt = lv_tick_get() + pulseDuration + 200;
  }

  bool newManeuver = false;
  if (flag != navService.getFlag()) {
    flag = navService.getFlag();
    const auto& image = GetIcon(flag);
    lv_img_set_src(imgFlag, image.fileName);
    lv_img_set_offset_y(imgFlag, image.offset);
    newManeuver = true;
  }

  if (narrative != navService.getNarrative()) {
    narrative = navService.getNarrative();
    lv_label_set_text(txtNarrative, narrative.data());
    newManeuver = true;
  }

  if (newManeuver) {
    alertedNear = false;
    alertedNow = false;
  }

  if (manDist != navService.getManDist()) {
    manDist = navService.getManDist();
    distance = ParseDistance(manDist, number, sizeof(number), unit, sizeof(unit));
    if (distance < 0) {
      lv_label_set_text(txtManDist, manDist.data());
      unit[0] = '\0';
    } else {
      lv_label_set_text(txtManDist, number);
    }
    lv_label_set_text(txtUnit, unit);
    AlignDistance();

    if (distance >= 0 && distance <= nowDistance && !alertedNow) {
      alertedNow = true;
      alertedNear = true;
      if (flag.rfind("arrive", 0) == 0) {
        Buzz(1, 255); // destination reached
      } else {
        Buzz(2, 120);
      }
    } else if (distance >= 0 && distance <= nearDistance && !alertedNear) {
      alertedNear = true;
      Buzz(1, 80);
    }
    UpdateColor();
  } else if (newManeuver) {
    UpdateColor();
  }

  if (progress != navService.getProgress()) {
    progress = navService.getProgress();
    lv_bar_set_value(barProgress, progress, LV_ANIM_OFF);
  }
}

bool Navigation::IsAvailable(Pinetime::Controllers::FS& filesystem) {
  for (const char* file : iconFiles) {
    lfs_file f = {};
    // skip the "F:" drive prefix
    if (filesystem.FileOpen(&f, file + 2, LFS_O_RDONLY) < 0) {
      return false;
    }
    filesystem.FileClose(&f);
  }
  return true;
}
