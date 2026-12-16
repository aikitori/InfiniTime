#include "displayapp/screens/WatchFaceFlip.h"

#include <cstdio>
#include <cstring>
#include "displayapp/screens/BleIcon.h"
#include "displayapp/screens/Symbols.h"
#include "components/battery/BatteryController.h"
#include "components/ble/BleController.h"

using namespace Pinetime::Applications::Screens;

namespace {
  constexpr lv_color_t colorCard = LV_COLOR_MAKE(0x24, 0x24, 0x24);
  constexpr lv_color_t colorCardTop = LV_COLOR_MAKE(0x2c, 0x2c, 0x2c);
  constexpr lv_color_t colorFlap = LV_COLOR_MAKE(0x38, 0x38, 0x38);
  constexpr lv_color_t colorDigits = LV_COLOR_MAKE(0xf0, 0xf0, 0xe8);
  constexpr lv_color_t colorSecondary = LV_COLOR_MAKE(0x9a, 0x9a, 0x9a);

  constexpr lv_coord_t cardWidth = 112;
  constexpr lv_coord_t cardHeight = 136;
  constexpr lv_coord_t halfHeight = cardHeight / 2;
  constexpr lv_coord_t cardTop = 50;
  constexpr lv_coord_t cardGap = 8;
  constexpr lv_coord_t digitsTop = 30; // position of the digit label inside the card
  constexpr uint16_t flipTime = 140;   // ms per half

  constexpr const char* weekdays[] = {"", "Montag", "Dienstag", "Mittwoch", "Donnerstag", "Freitag", "Samstag", "Sonntag"};
  constexpr const char* months[] = {"", "Jan", "Feb", "März", "Apr", "Mai", "Jun", "Jul", "Aug", "Sep", "Okt", "Nov", "Dez"};

  // top flap: anchored at the split, shrinks upwards -> downwards
  void FlapTopAnim(void* var, lv_anim_value_t height) {
    auto* card = static_cast<WatchFaceFlip::Card*>(var);
    lv_obj_t* parentOffset = card->flapTop;
    const lv_coord_t y = cardTop + halfHeight - height;
    lv_obj_set_y(parentOffset, y);
    lv_obj_set_height(parentOffset, height);
    lv_obj_set_y(card->flapTopLabel, digitsTop - (halfHeight - height));
  }

  // bottom flap: grows from the split downwards
  void FlapBottomAnim(void* var, lv_anim_value_t height) {
    auto* card = static_cast<WatchFaceFlip::Card*>(var);
    lv_obj_set_height(card->flapBottom, height);
  }

  void FlapBottomDone(lv_anim_t* anim) {
    auto* card = static_cast<WatchFaceFlip::Card*>(anim->var);
    lv_label_set_text(card->bottomLabel, card->next);
    std::memcpy(card->text, card->next, sizeof(card->text));
    lv_obj_set_hidden(card->flapBottom, true);
  }

  void FlapTopDone(lv_anim_t* anim) {
    auto* card = static_cast<WatchFaceFlip::Card*>(anim->var);
    lv_obj_set_hidden(card->flapTop, true);
    lv_label_set_text(card->flapBottomLabel, card->next);
    lv_obj_set_height(card->flapBottom, 0);
    lv_obj_set_hidden(card->flapBottom, false);

    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, card);
    lv_anim_set_exec_cb(&a, FlapBottomAnim);
    lv_anim_set_values(&a, 0, halfHeight);
    lv_anim_set_time(&a, flipTime);
    lv_anim_set_path(&a, &lv_anim_path_def);
    lv_anim_set_ready_cb(&a, FlapBottomDone);
    lv_anim_start(&a);
  }
}

lv_obj_t* WatchFaceFlip::CreateHalf(lv_coord_t x, lv_coord_t y, lv_color_t color) {
  lv_obj_t* half = lv_obj_create(lv_scr_act(), nullptr);
  lv_obj_set_pos(half, x, y);
  lv_obj_set_size(half, cardWidth, halfHeight);
  lv_obj_set_style_local_bg_color(half, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, color);
  lv_obj_set_style_local_border_width(half, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 0);
  lv_obj_set_style_local_radius(half, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 0);
  lv_obj_set_click(half, false);
  return half;
}

lv_obj_t* WatchFaceFlip::CreateDigits(lv_obj_t* parent, lv_coord_t offsetY) {
  lv_obj_t* label = lv_label_create(parent, nullptr);
  lv_obj_set_style_local_text_font(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, &bridge_time);
  lv_obj_set_style_local_text_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorDigits);
  lv_obj_set_style_local_text_letter_space(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, 4);
  lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);
  lv_label_set_align(label, LV_LABEL_ALIGN_CENTER);
  lv_obj_set_width(label, cardWidth);
  lv_obj_set_pos(label, 0, offsetY);
  lv_label_set_text_static(label, "");
  return label;
}

void WatchFaceFlip::CreateCard(Card& card, lv_coord_t x) {
  // card body with rounded corners, the halves sit on top of it
  lv_obj_t* body = lv_obj_create(lv_scr_act(), nullptr);
  lv_obj_set_pos(body, x, cardTop);
  lv_obj_set_size(body, cardWidth, cardHeight);
  lv_obj_set_style_local_bg_color(body, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, colorCard);
  lv_obj_set_style_local_border_width(body, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 0);
  lv_obj_set_style_local_radius(body, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 10);

  // static halves (transparent containers that clip the digits)
  lv_obj_t* top = CreateHalf(x, cardTop, colorCardTop);
  lv_obj_set_style_local_bg_opa(top, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);
  card.topLabel = CreateDigits(top, digitsTop);
  lv_obj_t* bottom = CreateHalf(x, cardTop + halfHeight, colorCard);
  lv_obj_set_style_local_bg_opa(bottom, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);
  card.bottomLabel = CreateDigits(bottom, digitsTop - halfHeight);

  // moving flaps, hidden while idle
  card.flapTop = CreateHalf(x, cardTop, colorFlap);
  card.flapTopLabel = CreateDigits(card.flapTop, digitsTop);
  lv_obj_set_hidden(card.flapTop, true);
  card.flapBottom = CreateHalf(x, cardTop + halfHeight, colorFlap);
  card.flapBottomLabel = CreateDigits(card.flapBottom, digitsTop - halfHeight);
  lv_obj_set_hidden(card.flapBottom, true);

  // split between the halves, with small hinges on the sides
  lv_obj_t* split = CreateHalf(x, cardTop + halfHeight - 1, LV_COLOR_BLACK);
  lv_obj_set_height(split, 3);
  for (lv_coord_t hx : {x - 2, x + cardWidth - 4}) {
    lv_obj_t* hinge = CreateHalf(hx, cardTop + halfHeight - 6, LV_COLOR_MAKE(0x10, 0x10, 0x10));
    lv_obj_set_size(hinge, 6, 12);
    lv_obj_set_style_local_radius(hinge, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 2);
  }
}

void WatchFaceFlip::Show(Card& card, const char* text, bool animate) {
  if (std::strncmp(card.text, text, sizeof(card.text)) == 0) {
    return;
  }
  std::strncpy(card.next, text, sizeof(card.next) - 1);
  if (!animate) {
    std::memcpy(card.text, card.next, sizeof(card.text));
    lv_label_set_text(card.topLabel, card.text);
    lv_label_set_text(card.bottomLabel, card.text);
    return;
  }

  // old top half becomes the flap, the new top half shows behind it
  lv_label_set_text(card.flapTopLabel, card.text);
  lv_label_set_text(card.topLabel, card.next);
  FlapTopAnim(&card, halfHeight);
  lv_obj_set_hidden(card.flapTop, false);

  lv_anim_t a;
  lv_anim_init(&a);
  lv_anim_set_var(&a, &card);
  lv_anim_set_exec_cb(&a, FlapTopAnim);
  lv_anim_set_values(&a, halfHeight, 0);
  lv_anim_set_time(&a, flipTime);
  lv_anim_set_path(&a, &lv_anim_path_def);
  lv_anim_set_ready_cb(&a, FlapTopDone);
  lv_anim_start(&a);
}

WatchFaceFlip::WatchFaceFlip(Controllers::DateTime& dateTimeController,
                             const Controllers::Battery& batteryController,
                             const Controllers::Ble& bleController,
                             Controllers::Settings& settingsController)
  : dateTimeController {dateTimeController},
    batteryController {batteryController},
    bleController {bleController},
    settingsController {settingsController} {

  labelDate = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(labelDate, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorSecondary);
  lv_label_set_text_static(labelDate, "");
  lv_obj_set_auto_realign(labelDate, true);
  lv_obj_align(labelDate, nullptr, LV_ALIGN_IN_TOP_MID, 0, 16);

  const lv_coord_t left = (LV_HOR_RES - 2 * cardWidth - cardGap) / 2;
  CreateCard(hours, left);
  CreateCard(minutes, left + cardWidth + cardGap);

  labelAmPm = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(labelAmPm, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorSecondary);
  lv_label_set_text_static(labelAmPm, "");
  lv_obj_align(labelAmPm, nullptr, LV_ALIGN_IN_TOP_LEFT, left + 4, cardTop + cardHeight + 10);

  labelStatus = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(labelStatus, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, colorSecondary);
  lv_label_set_text_static(labelStatus, "");
  lv_obj_set_auto_realign(labelStatus, true);
  lv_obj_align(labelStatus, nullptr, LV_ALIGN_IN_BOTTOM_MID, 0, -14);

  Refresh();
  firstUpdate = false;
  taskRefresh = lv_task_create(RefreshTaskCallback, LV_DISP_DEF_REFR_PERIOD, LV_TASK_PRIO_MID, this);
}

WatchFaceFlip::~WatchFaceFlip() {
  lv_task_del(taskRefresh);
  lv_anim_del(&hours, nullptr);
  lv_anim_del(&minutes, nullptr);
  lv_obj_clean(lv_scr_act());
}

void WatchFaceFlip::Refresh() {
  currentDateTime = std::chrono::time_point_cast<std::chrono::minutes>(dateTimeController.CurrentDateTime());
  if (currentDateTime.IsUpdated()) {
    uint8_t hour = dateTimeController.Hours();
    if (settingsController.GetClockType() == Controllers::Settings::ClockType::H12) {
      lv_label_set_text_static(labelAmPm, hour < 12 ? "AM" : "PM");
      hour = hour % 12;
      if (hour == 0) {
        hour = 12;
      }
    } else {
      lv_label_set_text_static(labelAmPm, "");
    }
    char buffer[3];
    snprintf(buffer, sizeof(buffer), "%02d", hour);
    Show(hours, buffer, !firstUpdate);
    snprintf(buffer, sizeof(buffer), "%02d", dateTimeController.Minutes());
    Show(minutes, buffer, !firstUpdate);

    currentDate = std::chrono::time_point_cast<std::chrono::days>(currentDateTime.Get());
    if (currentDate.IsUpdated()) {
      lv_label_set_text_fmt(labelDate,
                            "%s, %d. %s",
                            weekdays[static_cast<uint8_t>(dateTimeController.DayOfWeek())],
                            dateTimeController.Day(),
                            months[static_cast<uint8_t>(dateTimeController.Month())]);
    }
  }

  batteryPercentRemaining = batteryController.PercentRemaining();
  bleConnected = bleController.IsConnected();
  if (batteryPercentRemaining.IsUpdated() || bleConnected.IsUpdated()) {
    lv_label_set_text_fmt(labelStatus,
                          "%d%%%s%s",
                          batteryPercentRemaining.Get(),
                          bleConnected.Get() ? "  " : "",
                          bleConnected.Get() ? Symbols::bluetooth : "");
  }
}
