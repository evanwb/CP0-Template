/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include "app_theme.h"

namespace model {

enum class AppPage {
    Apple  = 0,
    Butter = 1,
};

class BaseModel {
public:
    const char* app_title() const;
    const char* greeting() const;

    AppTheme theme() const;
    const ThemeSelection& themes() const { return themes_; }
    void set_theme(AppTheme theme);
    void set_themes(ThemeSelection themes) { themes_ = themes; }

    AppPage current_page() const;
    void set_current_page(AppPage page);
    void toggle_page();

private:
    ThemeSelection themes_;
    AppPage current_page_ = AppPage::Apple;
};

} // namespace model
