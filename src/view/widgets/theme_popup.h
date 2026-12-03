#pragma once

#include "app_theme.h"
#include "base_widget.h"

#include <array>
#include <cstddef>

namespace viewmodel {
class BaseViewModel;
}

namespace view::widgets {

class ThemePopup : public BaseWidgets {
public:
    ThemePopup(lv_obj_t* parent, viewmodel::BaseViewModel& view_model);

    void build() override;
    bool visible() const;
    void handle_key(uint32_t key);

private:
    struct Row {
        lv_obj_t* button = nullptr;
        lv_obj_t* current = nullptr;
    };

    void set_visible(bool visible);
    void update_selection();
    void apply(std::size_t index);
    static void row_clicked(lv_event_t* event);

    viewmodel::BaseViewModel& view_model_;
    std::array<Row, model::kThemeOptions.size()> rows_{};
    std::size_t selected_ = 0;
};

} // namespace view::widgets
