/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */

#include "navbar.h"

#include "asset_manager.h"
#include "bindings.h"
#include "linux_input.h"
#include "theme.h"
#include "ui_const.h"

namespace view::widgets {
namespace {

struct IconSpec {
    const char* text;
    lv_event_cb_t click_cb;
    lv_event_code_t event = LV_EVENT_CLICKED;
};

// Screen-relative centers of the Cardputer Zero's 4 through 8 keys.
constexpr int kFirstKeyCenter = 49;
constexpr int kKeyPitch = 57;
constexpr int kButtonWidth = 52;
constexpr std::size_t kThemeButton = 2;

const char* theme_icon(model::AppTheme theme) {
    return model::theme_option(theme).dark ? ICON_SUN : ICON_MOON;
}

struct ShortcutSpec {
    const char* key;
    const char* action;
};

constexpr std::array<ShortcutSpec, 3> kButterShortcuts = {{
    {"ESC", "Back"},
    {"Z/Left", "Less"},
    {"C/Right", "More"},
}};

} // namespace

NavBar::NavBar(lv_obj_t* parent, viewmodel::BaseViewModel& view_model, app::AssetManager& assets)
    : BaseWidgets(parent), view_model_(view_model), assets_(assets) {}

NavBar::~NavBar() {
    for (size_t i = 0; i < icon_buttons_.size(); ++i) {
        if (icon_buttons_[i]) {
            platform::unregister_nav_button(i, icon_buttons_[i]->root());
        }
    }

    if (page_observer_) {
        lv_observer_remove(page_observer_);
        page_observer_ = nullptr;
    }
    if (theme_observer_) {
        lv_observer_remove(theme_observer_);
        theme_observer_ = nullptr;
    }
}

void NavBar::build() {
    if (core_obj_) {
        return;
    }

    core_obj_ = lv_obj_create(parent_);
    lv_obj_remove_style_all(core_obj_);
    lv_obj_set_size(core_obj_, kScreenWidth - 2 * kScreenMargin, kNavBarHeight - 4);
    lv_obj_align(core_obj_, LV_ALIGN_BOTTOM_MID, 0, -3);
    lv_obj_clear_flag(core_obj_, LV_OBJ_FLAG_SCROLLABLE);
    reactive::bind_theme(core_obj_, view_model_.theme_subject(), reactive::ThemeRole::Bar);

    create_icon_buttons();
    create_shortcut_hints();
    page_observer_ = reactive::observe_obj(core_obj_, view_model_.current_page_subject(), update_icons_cb, this);
    theme_observer_ = reactive::observe_obj(core_obj_, view_model_.theme_subject(), update_theme_icon_cb, this);
    update_icon_buttons();
}

void NavBar::create_shortcut_hints() {
    shortcut_bar_ = lv_obj_create(core_obj_);
    lv_obj_remove_style_all(shortcut_bar_);
    lv_obj_set_size(shortcut_bar_, LV_PCT(100), LV_PCT(100));
    lv_obj_center(shortcut_bar_);
    lv_obj_set_flex_flow(shortcut_bar_, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(shortcut_bar_, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_hor(shortcut_bar_, 5, 0);
    lv_obj_clear_flag(shortcut_bar_, LV_OBJ_FLAG_SCROLLABLE);

    const lv_font_t* text_font = assets_.load_standard_font(12, app::StandardFontWeight::Regular);
    if (!text_font) {
        text_font = &lv_font_montserrat_12;
    }

    for (size_t index = 0; index < kButterShortcuts.size(); ++index) {
        const auto& shortcut = kButterShortcuts[index];
        auto* item = lv_obj_create(shortcut_bar_);
        lv_obj_remove_style_all(item);
        lv_obj_set_size(item, LV_SIZE_CONTENT, LV_PCT(100));
        lv_obj_set_flex_flow(item, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(item, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_pad_column(item, 5, 0);
        lv_obj_clear_flag(item, LV_OBJ_FLAG_SCROLLABLE);

        auto* key = lv_label_create(item);
        lv_label_set_text(key, shortcut.key);
        lv_obj_set_style_text_font(key, &lv_font_montserrat_10, 0);
        lv_obj_set_style_pad_hor(key, 5, 0);
        lv_obj_set_style_pad_ver(key, 2, 0);
        reactive::bind_theme(key, view_model_.theme_subject(), reactive::ThemeRole::Keycap);

        auto* label = lv_label_create(item);
        lv_label_set_text(label, shortcut.action);
        lv_obj_set_style_text_font(label, text_font, 0);
        reactive::bind_theme(label, view_model_.theme_subject(), reactive::ThemeRole::Text);
    }
}

void NavBar::create_icon_buttons() {
    icon_font_ = assets_.load_font("Phosphor-Fill.ttf", 17);

    for (size_t i = 0; i < icon_buttons_.size(); ++i) {
        icon_buttons_[i] = std::make_unique<IconButton>(core_obj_,
                                                        view_model_,
                                                        kButtonWidth,
                                                        22,
                                                        "",
                                                        icon_font_ ? icon_font_ : &lv_font_montserrat_14,
                                                        nullptr,
                                                        &view_model_);
        icon_buttons_[i]->build();
        const int center = kFirstKeyCenter + static_cast<int>(i) * kKeyPitch;
        lv_obj_align(icon_buttons_[i]->root(), LV_ALIGN_LEFT_MID,
                     center - kScreenMargin - lv_obj_get_style_border_width(core_obj_, LV_PART_MAIN) -
                         kButtonWidth / 2, 0);
        platform::register_nav_button(i, icon_buttons_[i]->root());
    }
}

void NavBar::update_icon_buttons() {
    const bool is_butter_page = view_model_.current_page() == model::AppPage::Butter;
    /* nav bar icons showed on apple screen */
    const std::array<IconSpec, 5> apple_icons = {{
        {ICON_SIGN_OUT, request_quit_cb},
        {ICON_TEXT_BOLD, toggle_bold_text_cb},
        {theme_icon(view_model_.theme()), theme_press_cb, LV_EVENT_ALL},
        {ICON_INFO, show_info_cb},
        {ICON_SQUARE_ARROW_RIGHT, toggle_page_cb},
    }};
    /* Hidden action targets for the shortcut keys shown on the butter screen. */
    const std::array<IconSpec, 5> butter_icons = {{
        {"", nullptr},
        {"", decrement_counter_cb},
        {"", nullptr},
        {"", increment_counter_cb},
        {"", toggle_page_cb},
    }};

    platform::set_nav_shortcut_mode(is_butter_page);
    if (shortcut_bar_) {
        if (is_butter_page) {
            lv_obj_remove_flag(shortcut_bar_, LV_OBJ_FLAG_HIDDEN);
        }
        else {
            lv_obj_add_flag(shortcut_bar_, LV_OBJ_FLAG_HIDDEN);
        }
    }

    const auto& icons = is_butter_page ? butter_icons : apple_icons;
    for (size_t i = 0; i < icon_buttons_.size(); ++i) {
        auto& button = icon_buttons_[i];
        if (!button) {
            continue;
        }

        button->set_text(icons[i].text);
        if (button->root()) {
            if (is_butter_page) {
                lv_obj_add_flag(button->root(), LV_OBJ_FLAG_HIDDEN);
            }
            else {
                lv_obj_remove_flag(button->root(), LV_OBJ_FLAG_HIDDEN);
            }
            lv_obj_remove_event_cb(button->root(), theme_press_cb);
            lv_obj_remove_event_cb(button->root(), toggle_page_cb);
            lv_obj_remove_event_cb(button->root(), toggle_bold_text_cb);
            lv_obj_remove_event_cb(button->root(), increment_counter_cb);
            lv_obj_remove_event_cb(button->root(), decrement_counter_cb);
            lv_obj_remove_event_cb(button->root(), show_info_cb);
            lv_obj_remove_event_cb(button->root(), request_quit_cb);
            if (icons[i].click_cb) {
                lv_obj_add_event_cb(button->root(), icons[i].click_cb, icons[i].event, &view_model_);
                button->set_enabled(true);
            }
            else {
                button->set_enabled(false);
            }
        }
    }
}

void NavBar::theme_press_cb(lv_event_t* event) {
    auto* view_model = static_cast<viewmodel::BaseViewModel*>(lv_event_get_user_data(event));
    if (lv_event_get_code(event) == LV_EVENT_SHORT_CLICKED) {
        view_model->toggle_theme();
    } else if (lv_event_get_code(event) == LV_EVENT_LONG_PRESSED) {
        view_model->set_theme_picker_visible(true);
    }
}

void NavBar::toggle_page_cb(lv_event_t* event) {
    auto* view_model = static_cast<viewmodel::BaseViewModel*>(lv_event_get_user_data(event));
    if (view_model) {
        view_model->toggle_page();
    }
}

void NavBar::toggle_bold_text_cb(lv_event_t* event) {
    auto* view_model = static_cast<viewmodel::BaseViewModel*>(lv_event_get_user_data(event));
    if (view_model) {
        view_model->toggle_bold_text();
    }
}

void NavBar::increment_counter_cb(lv_event_t* event) {
    auto* view_model = static_cast<viewmodel::BaseViewModel*>(lv_event_get_user_data(event));
    if (view_model) {
        view_model->increment_counter();
    }
}

void NavBar::decrement_counter_cb(lv_event_t* event) {
    auto* view_model = static_cast<viewmodel::BaseViewModel*>(lv_event_get_user_data(event));
    if (view_model) {
        view_model->decrement_counter();
    }
}

void NavBar::show_info_cb(lv_event_t* event) {
    auto* view_model = static_cast<viewmodel::BaseViewModel*>(lv_event_get_user_data(event));
    if (view_model) {
        view_model->toggle_info();
    }
}

void NavBar::request_quit_cb(lv_event_t* event) {
    auto* view_model = static_cast<viewmodel::BaseViewModel*>(lv_event_get_user_data(event));
    if (view_model) {
        view_model->request_quit();
    }
}

void NavBar::update_icons_cb(lv_observer_t* observer, lv_subject_t* subject) {
    LV_UNUSED(subject);

    auto* nav_bar = static_cast<NavBar*>(lv_observer_get_user_data(observer));
    if (nav_bar) {
        nav_bar->update_icon_buttons();
    }
}

void NavBar::update_theme_icon_cb(lv_observer_t* observer, lv_subject_t*) {
    auto* nav_bar = static_cast<NavBar*>(lv_observer_get_user_data(observer));
    if (nav_bar->view_model_.current_page() == model::AppPage::Apple) {
        nav_bar->icon_buttons_[kThemeButton]->set_text(theme_icon(nav_bar->view_model_.theme()));
    }
}

} // namespace view::widgets
