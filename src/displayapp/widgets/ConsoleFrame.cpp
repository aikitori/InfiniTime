#include "displayapp/widgets/ConsoleFrame.h"
#include "displayapp/InfiniTimeTheme.h"

using namespace Pinetime::Applications::Widgets;

namespace {
  lv_obj_t* Rect(lv_coord_t x, lv_coord_t y, lv_coord_t w, lv_coord_t h, lv_color_t color, lv_coord_t radius = 0) {
    lv_obj_t* obj = lv_obj_create(lv_scr_act(), nullptr);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_size(obj, w, h);
    lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, color);
    lv_obj_set_style_local_border_width(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 0);
    lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, radius);
    lv_obj_set_click(obj, false);
    return obj;
  }
}

void ConsoleFrame::Create(lv_coord_t barEnd) {
  constexpr lv_coord_t gap = 3;
  constexpr lv_coord_t elbowEnd = 118;
  constexpr lv_coord_t peachEnd = 176;

  // elbow: rounded outer corner, side bar, top bar, inner corner
  // the black inner corner is larger than the orange outer corner, so it covers all of its rounding
  constexpr lv_coord_t outer = 2 * sideWidth;
  constexpr lv_coord_t inner = 12;
  Rect(0, 0, outer, outer, Colors::panelOrange, sideWidth);
  Rect(0, sideWidth, sideWidth, elbowEnd - sideWidth, Colors::panelOrange);
  Rect(sideWidth, 0, barEnd - sideWidth, barHeight, Colors::panelOrange);
  Rect(sideWidth, barHeight, inner, inner, Colors::panelOrange);
  Rect(sideWidth, barHeight, outer, outer, LV_COLOR_BLACK, inner);

  // further side bar segments
  Rect(0, elbowEnd + gap, sideWidth, peachEnd - elbowEnd - gap, Colors::panelPeach);
  Rect(0, peachEnd + gap, sideWidth, LV_VER_RES - peachEnd - gap, Colors::panelLilac, 10);
  Rect(0, peachEnd + gap, sideWidth, 12, Colors::panelLilac);
}

void ConsoleFrame::PutOnBar(lv_obj_t* label) {
  lv_obj_set_style_local_text_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);
  lv_obj_align(label, nullptr, LV_ALIGN_IN_TOP_LEFT, contentLeft, 1);
}
