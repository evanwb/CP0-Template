/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */

#include "butter_screen.h"

#include "asset_manager.h"
#include "bindings.h"

namespace screen {

ButterScreen::ButterScreen(viewmodel::BaseViewModel& view_model, app::AssetManager& assets)
    : BaseScreen(view_model, assets) {
    init();
}

void ButterScreen::build_content(lv_obj_t* content) {
    auto* card = make_card(content);
    auto* dark_mode = view_model().dark_mode_subject();

    auto* title = lv_label_create(card);
    lv_label_set_text(title, "Counter");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_14, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 11);
    reactive::bind_theme(title, dark_mode, reactive::ThemeRole::AccentText);

    auto* value = lv_label_create(card);
    lv_label_bind_text(value, view_model().counter_subject(), "%d");
    const auto* font = assets().load_standard_font(28);
    lv_obj_set_style_text_font(value, font ? font : &lv_font_montserrat_28, 0);
    lv_obj_align(value, LV_ALIGN_CENTER, 0, 13);
    reactive::bind_theme(value, dark_mode, reactive::ThemeRole::Text);
}

} // namespace screen
