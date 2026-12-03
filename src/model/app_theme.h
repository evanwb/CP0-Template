#pragma once

#include <array>
#include <cstddef>

namespace model {

enum class AppTheme { Black, Gray, Blue, Paper, Sand };

struct ThemeOption {
    AppTheme theme;
    const char* key;
    const char* name;
    bool dark;
};

inline constexpr std::array<ThemeOption, 5> kThemeOptions{{
    {AppTheme::Black, "black", "Black", true},
    {AppTheme::Gray, "gray", "Gray", true},
    {AppTheme::Blue, "blue", "Blue", true},
    {AppTheme::Paper, "paper", "Paper", false},
    {AppTheme::Sand, "sand", "Sand", false},
}};

constexpr const ThemeOption& theme_option(AppTheme theme) {
    return kThemeOptions[static_cast<std::size_t>(theme)];
}

struct ThemeSelection {
    AppTheme active = AppTheme::Black;
    AppTheme dark = AppTheme::Black;
    AppTheme light = AppTheme::Paper;

    void select(AppTheme theme) {
        active = theme;
        (theme_option(theme).dark ? dark : light) = theme;
    }

    AppTheme alternate() const {
        return theme_option(active).dark ? light : dark;
    }
};

} // namespace model
