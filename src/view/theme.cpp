/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */

#include "theme.h"

#include <array>
#include <cstdint>

namespace view {
namespace {

struct PaletteRgb {
    uint32_t background;
    uint32_t surface;
    uint32_t bar;
    uint32_t button;
    uint32_t border;
    uint32_t text;
    uint32_t muted;
    uint32_t accent;
};

constexpr std::array<PaletteRgb, model::kThemeOptions.size()> kPalettes{{
    {0x090a09, 0x151715, 0x101210, 0x1d231f, 0x383f3a, 0xf4f7f4, 0xaab7ae, 0x8ee6ad}, // Black
    {0x222222, 0x303030, 0x292929, 0x383838, 0x535353, 0xf6f4f0, 0xc2bfb9, 0xffc067}, // Gray
    {0x0b1425, 0x172641, 0x111e34, 0x1e3454, 0x39587e, 0xeaf4ff, 0xacbfd9, 0x72dbff}, // Blue
    {0xf1f4fa, 0xffffff, 0xe6ebf4, 0xf7faff, 0xc6d2e5, 0x1c2942, 0x52617a, 0x2350ac}, // Paper
    {0xf4efe7, 0xfffcf7, 0xeae4d8, 0xf8f1e6, 0xd6cbb9, 0x322722, 0x69584e, 0x963f24}, // Sand
}};

} // namespace

ThemePalette palette(model::AppTheme theme) {
    const auto& colors = kPalettes[static_cast<std::size_t>(theme)];
    const bool dark = model::theme_option(theme).dark;
    return {
        lv_color_hex(colors.background),
        lv_color_hex(colors.surface),
        lv_color_hex(colors.bar),
        lv_color_hex(colors.button),
        lv_color_hex(colors.border),
        lv_color_hex(colors.text),
        lv_color_hex(colors.muted),
        lv_color_hex(colors.accent),
        lv_color_hex(dark ? 0x72dcd5 : 0x0a665f),
        lv_color_hex(dark ? 0x78dda0 : 0x256842),
        lv_color_hex(dark ? 0xffbc60 : 0x80500c),
        lv_color_hex(dark ? 0xffa19a : 0x9e3737),
    };
}

void apply_lvgl_theme(lv_display_t* display, model::AppTheme selection, const lv_font_t* font) {
    if (!display) {
        return;
    }

    const auto colors = palette(selection);
    const bool dark = model::theme_option(selection).dark;
    lv_theme_t* theme = lv_theme_default_init(display, colors.primary, colors.info, dark, font);
    lv_display_set_theme(display, theme);
}

} // namespace view
