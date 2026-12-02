/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */



#pragma once

#include <cstdint>

namespace view {

// some font constants
constexpr const char* ICON_SIGN_OUT           = "\uE42A";
constexpr const char* ICON_TEXT_BOLD          = "\uE5BE";
constexpr const char* ICON_MOON               = "\uE330";
constexpr const char* ICON_SUN                = "\uE474";
constexpr const char* ICON_SQUARE_ARROW_LEFT  = "\uE074";
constexpr const char* ICON_SQUARE_ARROW_RIGHT = "\uE076";
constexpr const char* ICON_MINUS              = "\uE32A";
constexpr const char* ICON_PLUS               = "\uE3D4";
constexpr const char* ICON_INFO               = "\uE2CE";
constexpr const char* ICON_WIFI_NONE          = "\uE4F0";
constexpr const char* ICON_WIFI_LOW           = "\uE4EC";
constexpr const char* ICON_WIFI_MEDIUM        = "\uE4EE";
constexpr const char* ICON_WIFI_HIGH          = "\uE4EA";
constexpr const char* ICON_ETHERNET           = "\uEDDE";
constexpr const char* ICON_BAT_FULL           = "\uE7C4";
constexpr const char* ICON_BAT_HIGH           = "\uE7C2";
constexpr const char* ICON_BAT_MEDIUM         = "\uE7C0";
constexpr const char* ICON_BAT_LOW            = "\uE7BE";
constexpr const char* ICON_BAT_EMPTY          = "\uE7C6";
constexpr const char* ICON_BAT_CHARGING       = "\uE0BC";

namespace color {

namespace light {
constexpr uint32_t kPrimary      = 0x80500c;
constexpr uint32_t kInfo         = 0x0a665f;
constexpr uint32_t kSuccess      = 0x256842;
constexpr uint32_t kWarning      = 0x80500c;
constexpr uint32_t kError        = 0x9e3737;
constexpr uint32_t kBody         = 0xf4efe7;
constexpr uint32_t kCard         = 0xfffcf7;
constexpr uint32_t kAction       = 0xeae4d8;
constexpr uint32_t kButton       = 0xf7f1e6;
constexpr uint32_t kBorder       = 0xd6cdbd;
constexpr uint32_t kTextPrimary  = 0x253044;
constexpr uint32_t kTextDisabled = 0x586479;
} // namespace light

namespace dark {
constexpr uint32_t kPrimary      = 0xffbc60;
constexpr uint32_t kInfo         = 0x72dcd5;
constexpr uint32_t kSuccess      = 0x78dda0;
constexpr uint32_t kWarning      = 0xffbc60;
constexpr uint32_t kError        = 0xffa19a;
constexpr uint32_t kBody         = 0x0d111a;
constexpr uint32_t kCard         = 0x1b2332;
constexpr uint32_t kAction       = 0x171d2a;
constexpr uint32_t kButton       = 0x252e40;
constexpr uint32_t kBorder       = 0x354057;
constexpr uint32_t kTextPrimary  = 0xf1f4fb;
constexpr uint32_t kTextDisabled = 0xa6b3ca;
} // namespace dark

} // namespace color

} // namespace view
