#include "displayapp/screens/WatchFaceWordClock.h"

#include <cstring>

using namespace Pinetime::Applications::Screens;

namespace {
  constexpr lv_color_t colorOff = LV_COLOR_MAKE(0x2e, 0x2e, 0x2e);
  constexpr lv_color_t colorOn = LV_COLOR_MAKE(0xff, 0xf3, 0xd6);
  constexpr const char* recolorOn = "#fff3d6 ";

  // 11 letters per row. Ö and Ü are two bytes in UTF-8.
  constexpr const char* rows[WatchFaceWordClock::nbRows] = {
    "ESKISTAFÜNF",
    "ZEHNZWANZIG",
    "DREIVIERTEL",
    "VORNACHHALB",
    "ELFFÜNFEINS",
    "ZWEIPDREIKT",
    "VIERSECHSQU",
    "SIEBENACHTL",
    "NEUNZEHNRAK",
    "ZWÖLFNTBUHR",
  };

  struct Word {
    uint8_t row;
    uint8_t col;
    uint8_t len;
  };

  enum WordId : uint8_t {
    Es,
    Ist,
    MinFuenf,
    MinZehn,
    Zwanzig,
    Viertel,
    Vor,
    Nach,
    Halb,
    Uhr,
    Ein,
    Eins,
    Zwei,
    Drei,
    Vier,
    Fuenf,
    Sechs,
    Sieben,
    Acht,
    Neun,
    Zehn,
    Elf,
    Zwoelf,
  };

  constexpr Word words[] = {
    {0, 0, 2}, // ES
    {0, 3, 3}, // IST
    {0, 7, 4}, // FÜNF (minutes)
    {1, 0, 4}, // ZEHN (minutes)
    {1, 4, 7}, // ZWANZIG
    {2, 4, 7}, // VIERTEL
    {3, 0, 3}, // VOR
    {3, 3, 4}, // NACH
    {3, 7, 4}, // HALB
    {9, 8, 3}, // UHR
    {4, 7, 3}, // EIN
    {4, 7, 4}, // EINS
    {5, 0, 4}, // ZWEI
    {5, 5, 4}, // DREI
    {6, 0, 4}, // VIER
    {4, 3, 4}, // FÜNF
    {6, 4, 5}, // SECHS
    {7, 0, 6}, // SIEBEN
    {7, 6, 4}, // ACHT
    {8, 0, 4}, // NEUN
    {8, 4, 4}, // ZEHN
    {4, 0, 3}, // ELF
    {9, 0, 5}, // ZWÖLF
  };

  // index 0 = twelve o'clock
  constexpr WordId hourWords[12] = {Zwoelf, Eins, Zwei, Drei, Vier, Fuenf, Sechs, Sieben, Acht, Neun, Zehn, Elf};
}

WatchFaceWordClock::WatchFaceWordClock(Controllers::DateTime& dateTimeController) : dateTimeController {dateTimeController} {
  grid = lv_label_create(lv_scr_act(), nullptr);
  lv_label_set_recolor(grid, true);
  lv_label_set_align(grid, LV_LABEL_ALIGN_CENTER);
  lv_obj_set_style_local_text_font(grid, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, &jetbrains_mono_bold_20);
  lv_obj_set_style_local_text_color(grid, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorOff);
  // 12 px glyphs on a 21 px pitch, 22 px per row
  lv_obj_set_style_local_text_letter_space(grid, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, 9);
  lv_obj_set_style_local_text_line_space(grid, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, -1);
  lv_label_set_text_static(grid, "");

  for (uint8_t i = 0; i < 4; i++) {
    minuteDots[i] = lv_obj_create(lv_scr_act(), nullptr);
    lv_obj_set_size(minuteDots[i], 6, 6);
    lv_obj_set_style_local_radius(minuteDots[i], LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_RADIUS_CIRCLE);
    lv_obj_set_style_local_border_width(minuteDots[i], LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 0);
    lv_obj_set_style_local_bg_color(minuteDots[i], LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, colorOff);
    lv_obj_align(minuteDots[i], nullptr, LV_ALIGN_IN_BOTTOM_MID, -27 + i * 18, -6);
  }

  Refresh();
  taskRefresh = lv_task_create(RefreshTaskCallback, LV_DISP_DEF_REFR_PERIOD, LV_TASK_PRIO_MID, this);
}

WatchFaceWordClock::~WatchFaceWordClock() {
  lv_task_del(taskRefresh);
  lv_obj_clean(lv_scr_act());
}

void WatchFaceWordClock::Light(uint8_t word) {
  const Word& w = words[word];
  lit[w.row] |= ((1u << w.len) - 1) << w.col;
}

void WatchFaceWordClock::UpdateText() {
  char* out = text;
  for (uint8_t r = 0; r < nbRows; r++) {
    const char* in = rows[r];
    bool on = false;
    for (uint8_t c = 0; c < nbCols; c++) {
      bool shouldBeOn = (lit[r] >> c) & 1;
      if (shouldBeOn != on) {
        if (shouldBeOn) {
          std::memcpy(out, recolorOn, 8);
          out += 8;
        } else {
          *out++ = '#';
        }
        on = shouldBeOn;
      }
      // copy one (possibly multi-byte) UTF-8 character
      do {
        *out++ = *in++;
      } while ((*in & 0xC0) == 0x80);
    }
    if (on) {
      *out++ = '#';
    }
    if (r < nbRows - 1) {
      *out++ = '\n';
    }
  }
  *out = '\0';
  lv_label_set_text_static(grid, text);
  lv_obj_align(grid, nullptr, LV_ALIGN_IN_TOP_MID, 0, 4);
}

void WatchFaceWordClock::Refresh() {
  currentDateTime = std::chrono::time_point_cast<std::chrono::minutes>(dateTimeController.CurrentDateTime());
  if (!currentDateTime.IsUpdated()) {
    return;
  }

  const uint8_t minute = dateTimeController.Minutes();
  const uint8_t block = minute / 5;
  uint8_t hour = dateTimeController.Hours();
  if (block >= 5) { // from "fünf vor halb" on, the next hour is named
    hour++;
  }
  hour %= 12;

  std::memset(lit, 0, sizeof(lit));
  Light(Es);
  Light(Ist);
  switch (block) {
    case 0:
      Light(Uhr);
      break;
    case 1:
      Light(MinFuenf);
      Light(Nach);
      break;
    case 2:
      Light(MinZehn);
      Light(Nach);
      break;
    case 3:
      Light(Viertel);
      Light(Nach);
      break;
    case 4:
      Light(Zwanzig);
      Light(Nach);
      break;
    case 5:
      Light(MinFuenf);
      Light(Vor);
      Light(Halb);
      break;
    case 6:
      Light(Halb);
      break;
    case 7:
      Light(MinFuenf);
      Light(Nach);
      Light(Halb);
      break;
    case 8:
      Light(Zwanzig);
      Light(Vor);
      break;
    case 9:
      Light(Viertel);
      Light(Vor);
      break;
    case 10:
      Light(MinZehn);
      Light(Vor);
      break;
    default:
      Light(MinFuenf);
      Light(Vor);
      break;
  }
  // "es ist ein Uhr", but "es ist fünf nach eins"
  Light((hour == 1 && block == 0) ? Ein : hourWords[hour]);
  UpdateText();

  for (uint8_t i = 0; i < 4; i++) {
    lv_obj_set_style_local_bg_color(minuteDots[i], LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, i < minute % 5 ? colorOn : colorOff);
  }
}
