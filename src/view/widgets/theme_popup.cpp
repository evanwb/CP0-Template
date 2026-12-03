#include "theme_popup.h"

#include "base_viewmodel.h"
#include "bindings.h"
#include "theme.h"

namespace view::widgets {
namespace {

void add_swatch(lv_obj_t* parent, int x, lv_color_t color, lv_color_t outline) {
    auto* swatch = lv_obj_create(parent);
    lv_obj_remove_style_all(swatch);
    lv_obj_set_size(swatch, 14, 12);
    lv_obj_align(swatch, LV_ALIGN_LEFT_MID, x, 0);
    lv_obj_clear_flag(swatch, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(swatch, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_radius(swatch, 3, 0);
    lv_obj_set_style_bg_opa(swatch, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(swatch, color, 0);
    lv_obj_set_style_border_width(swatch, 1, 0);
    lv_obj_set_style_border_color(swatch, outline, 0);
}

} // namespace

ThemePopup::ThemePopup(lv_obj_t* parent, viewmodel::BaseViewModel& view_model)
    : BaseWidgets(parent), view_model_(view_model) {}

void ThemePopup::build() {
    if (core_obj_) return;

    core_obj_ = lv_obj_create(parent_);
    lv_obj_remove_style_all(core_obj_);
    lv_obj_set_size(core_obj_, LV_PCT(100), LV_PCT(100));
    lv_obj_clear_flag(core_obj_, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(core_obj_, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(core_obj_, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_style_bg_color(core_obj_, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(core_obj_, LV_OPA_50, 0);
    lv_obj_add_event_cb(core_obj_, [](lv_event_t* event) {
        auto* popup = static_cast<ThemePopup*>(lv_event_get_user_data(event));
        if (lv_event_get_target(event) == popup->core_obj_) {
            popup->view_model_.set_theme_picker_visible(false);
        }
    }, LV_EVENT_CLICKED, this);

    auto* panel = lv_obj_create(core_obj_);
    lv_obj_remove_style_all(panel);
    lv_obj_set_size(panel, 292, 154);
    lv_obj_center(panel);
    lv_obj_clear_flag(panel, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(panel, LV_OBJ_FLAG_CLICKABLE);
    auto* theme = view_model_.theme_subject();
    reactive::bind_theme(panel, theme, reactive::ThemeRole::Surface);

    const auto label = [&](lv_obj_t* parent, const char* text, const lv_font_t* font,
                           reactive::ThemeRole role) {
        auto* object = lv_label_create(parent);
        lv_label_set_text(object, text);
        lv_obj_set_style_text_font(object, font, 0);
        reactive::bind_theme(object, theme, role);
        return object;
    };
    auto* title = label(panel, "Themes", &lv_font_montserrat_14, reactive::ThemeRole::Text);
    lv_obj_align(title, LV_ALIGN_TOP_LEFT, 10, 6);

    for (std::size_t i = 0; i < rows_.size(); ++i) {
        const auto& option = model::kThemeOptions[i];
        const auto preview = palette(option.theme);
        auto& row = rows_[i];
        row.button = lv_button_create(panel);
        lv_obj_remove_style_all(row.button);
        lv_obj_set_size(row.button, 270, 19);
        lv_obj_align(row.button, LV_ALIGN_TOP_MID, 0, 25 + 21 * static_cast<int>(i));
        lv_obj_clear_flag(row.button, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_style_radius(row.button, kControlRadius, 0);
        lv_obj_set_style_border_width(row.button, 1, 0);
        lv_obj_set_style_bg_opa(row.button, LV_OPA_COVER, 0);
        lv_obj_add_event_cb(row.button, row_clicked, LV_EVENT_CLICKED, this);

        add_swatch(row.button, 7, preview.background, preview.text_disabled);
        add_swatch(row.button, 23, preview.primary, preview.primary);
        auto* name = label(row.button, option.name, &lv_font_montserrat_12,
                           reactive::ThemeRole::Text);
        lv_obj_align(name, LV_ALIGN_LEFT_MID, 44, 0);
        row.current = label(row.button, "Current", &lv_font_montserrat_10,
                            reactive::ThemeRole::AccentText);
        lv_obj_align(row.current, LV_ALIGN_RIGHT_MID, -8, 0);
    }

    auto* keys = label(panel, "F/X or Up/Down   Enter Apply   Esc Close",
                       &lv_font_montserrat_10, reactive::ThemeRole::MutedText);
    lv_obj_align(keys, LV_ALIGN_BOTTOM_LEFT, 10, -7);

    reactive::observe_obj(core_obj_, theme, [](lv_observer_t* observer, lv_subject_t*) {
        static_cast<ThemePopup*>(lv_observer_get_user_data(observer))->update_selection();
    }, this);
    reactive::observe_obj(core_obj_, view_model_.theme_picker_subject(),
        [](lv_observer_t* observer, lv_subject_t* subject) {
            static_cast<ThemePopup*>(lv_observer_get_user_data(observer))
                ->set_visible(lv_subject_get_int(subject) != 0);
        }, this);
}

bool ThemePopup::visible() const {
    return core_obj_ && !lv_obj_has_flag(core_obj_, LV_OBJ_FLAG_HIDDEN);
}

void ThemePopup::set_visible(bool visible) {
    if (visible) {
        selected_ = static_cast<std::size_t>(view_model_.theme());
        update_selection();
        lv_obj_move_foreground(core_obj_);
        lv_obj_remove_flag(core_obj_, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_add_flag(core_obj_, LV_OBJ_FLAG_HIDDEN);
    }
}

void ThemePopup::handle_key(uint32_t key) {
    if (key == LV_KEY_ESC) {
        view_model_.set_theme_picker_visible(false);
    } else if (key == LV_KEY_ENTER) {
        apply(selected_);
    } else if ((key == LV_KEY_UP || key == 'f' || key == 'F') && selected_ > 0) {
        --selected_;
        update_selection();
    } else if ((key == LV_KEY_DOWN || key == 'x' || key == 'X') && selected_ + 1 < rows_.size()) {
        ++selected_;
        update_selection();
    }
}

void ThemePopup::update_selection() {
    const auto colors = palette(view_model_.theme());
    for (std::size_t i = 0; i < rows_.size(); ++i) {
        const auto& row = rows_[i];
        lv_obj_set_style_border_color(row.button, i == selected_ ? colors.primary : colors.border, 0);
        lv_obj_set_style_bg_color(row.button, i == selected_ ? colors.button : colors.surface, 0);
        if (model::kThemeOptions[i].theme == view_model_.theme()) {
            lv_obj_remove_flag(row.current, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_add_flag(row.current, LV_OBJ_FLAG_HIDDEN);
        }
    }
}

void ThemePopup::apply(std::size_t index) {
    view_model_.set_theme(model::kThemeOptions[index].theme);
    view_model_.set_theme_picker_visible(false);
}

void ThemePopup::row_clicked(lv_event_t* event) {
    auto* popup = static_cast<ThemePopup*>(lv_event_get_user_data(event));
    for (std::size_t i = 0; i < popup->rows_.size(); ++i) {
        if (lv_event_get_target(event) == popup->rows_[i].button) {
            popup->apply(i);
            return;
        }
    }
}

} // namespace view::widgets
