/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */

#include "apple_screen.h"

#include "asset_manager.h"
#include "bindings.h"

namespace screen {
namespace {

struct AppleTextFontBinding {
    lv_font_t* regular;
    lv_font_t* bold;
};

void cleanup_font_binding(lv_event_t* event) {
    delete static_cast<AppleTextFontBinding*>(lv_event_get_user_data(event));
}

void apple_text_font_observer(lv_observer_t* observer, lv_subject_t* subject) {
    auto* label = lv_observer_get_target_obj(observer);
    auto* fonts = static_cast<AppleTextFontBinding*>(lv_observer_get_user_data(observer));
    if (!label || !fonts) {
        return;
    }

    auto* font = lv_subject_get_int(subject) ? fonts->bold : fonts->regular;
    lv_obj_set_style_text_font(label, font ? font : &lv_font_montserrat_24, 0);
}

void info_visible_observer(lv_observer_t* observer, lv_subject_t* subject) {
    auto* label = lv_observer_get_target_obj(observer);
    if (!label) {
        return;
    }

    if (lv_subject_get_int(subject)) {
        lv_obj_remove_flag(label, LV_OBJ_FLAG_HIDDEN);
    }
    else {
        lv_obj_add_flag(label, LV_OBJ_FLAG_HIDDEN);
    }
}

} // namespace

AppleScreen::AppleScreen(viewmodel::BaseViewModel& view_model, app::AssetManager& assets)
    : BaseScreen(view_model, assets) {
    init();
}

void AppleScreen::build_content(lv_obj_t* content) {
    auto* card = make_card(content);
    auto* dark_mode = view_model().dark_mode_subject();

    auto* hello = lv_label_create(card);
    lv_label_bind_text(hello, view_model().greeting_subject(), nullptr);
    lv_obj_set_size(hello, 173, 32);
    lv_label_set_long_mode(hello, LV_LABEL_LONG_DOT);
    lv_obj_set_pos(hello, 13, 11);
    auto* fonts = new AppleTextFontBinding{
        assets().load_standard_font(24, app::StandardFontWeight::Regular),
        assets().load_standard_font(24),
    };
    lv_obj_add_event_cb(hello, cleanup_font_binding, LV_EVENT_DELETE, fonts);
    lv_subject_add_observer_obj(view_model().bold_text_subject(), apple_text_font_observer, hello, fonts);
    reactive::bind_theme(hello, dark_mode, reactive::ThemeRole::Text);

    auto* weight = lv_label_create(card);
    lv_obj_set_pos(weight, 14, 47);
    lv_obj_set_style_text_font(weight, &lv_font_montserrat_12, 0);
    reactive::bind_bool_text(weight, view_model().bold_text_subject(), "Regular weight", "Bold weight");
    reactive::bind_theme(weight, dark_mode, reactive::ThemeRole::AccentText);

    auto* info = lv_label_create(card);
    lv_label_set_text_fmt(info, "LVGL %d.%d.%d", LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH);
    lv_obj_set_pos(info, 14, 64);
    lv_obj_set_style_text_font(info, &lv_font_montserrat_12, 0);
    lv_subject_add_observer_obj(view_model().info_visible_subject(), info_visible_observer, info, nullptr);
    reactive::bind_theme(info, dark_mode, reactive::ThemeRole::MutedText);

    const auto add_hint = [&](int y, const char* shortcut, const char* action) {
        auto* key = lv_label_create(card);
        lv_label_set_text(key, shortcut);
        lv_obj_set_size(key, 39, 18);
        lv_obj_set_pos(key, 184, y);
        lv_obj_set_style_text_font(key, &lv_font_montserrat_10, 0);
        lv_obj_set_style_text_align(key, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_top(key, 2, 0);
        reactive::bind_theme(key, dark_mode, reactive::ThemeRole::Keycap);

        auto* caption = lv_label_create(card);
        lv_label_set_text(caption, action);
        lv_obj_set_pos(caption, 229, y + 3);
        lv_obj_set_style_text_font(caption, &lv_font_montserrat_10, 0);
        reactive::bind_theme(caption, dark_mode, reactive::ThemeRole::MutedText);
    };

    add_hint(23, "Fn+H", "Help");
    add_hint(48, "Fn+J", "Screenshot");
}

} // namespace screen
