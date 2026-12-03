/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */

#include "application_config.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <optional>
#include <vector>

namespace app {
namespace {

std::string trim(std::string value) {
    const auto is_not_space = [](unsigned char character) {
        return !std::isspace(character);
    };

    value.erase(value.begin(), std::find_if(value.begin(), value.end(), is_not_space));
    value.erase(std::find_if(value.rbegin(), value.rend(), is_not_space).base(), value.end());
    return value;
}

std::string lowercase(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    return value;
}

bool parse_bool(const std::string& value, bool& result) {
    const auto normalized = lowercase(trim(value));
    if (normalized == "yes" || normalized == "true" || normalized == "1") {
        result = true;
        return true;
    }
    if (normalized == "no" || normalized == "false" || normalized == "0") {
        result = false;
        return true;
    }
    return false;
}

bool is_section(const std::string& line, const std::string& expected) {
    const auto normalized = trim(line);
    return normalized.size() >= 2 && normalized.front() == '[' && normalized.back() == ']' &&
           lowercase(trim(normalized.substr(1, normalized.size() - 2))) == expected;
}

bool is_key(const std::string& line, const std::string& expected) {
    const auto separator = line.find('=');
    return separator != std::string::npos &&
           lowercase(trim(line.substr(0, separator))) == expected;
}

} // namespace

bool load_application_config(const std::string& path,
                             ApplicationConfig& config,
                             std::string& error) {
    error.clear();
    std::ifstream input(path);
    if (!input) {
        error = "could not open file";
        return false;
    }

    std::string section;
    std::string line;
    auto themes = config.themes;
    auto legacy_theme = themes.active;
    std::optional<model::AppTheme> explicit_theme;
    std::size_t line_number = 0;
    while (std::getline(input, line)) {
        ++line_number;
        line = trim(line);
        if (line.empty() || line.front() == '#' || line.front() == ';') {
            continue;
        }

        if (line.front() == '[' && line.back() == ']') {
            section = lowercase(trim(line.substr(1, line.size() - 2)));
            continue;
        }

        const auto separator = line.find('=');
        if (separator == std::string::npos) {
            continue;
        }

        const auto key = lowercase(trim(line.substr(0, separator)));
        if (section != "application") {
            continue;
        }
        if (key == "theme" || key == "dark_theme" || key == "light_theme") {
            const auto value = lowercase(trim(line.substr(separator + 1)));
            const auto option = std::find_if(model::kThemeOptions.begin(), model::kThemeOptions.end(),
                [&](const auto& theme) { return value == theme.key; });
            if (option == model::kThemeOptions.end() ||
                (key == "dark_theme" && !option->dark) ||
                (key == "light_theme" && option->dark)) {
                error = "invalid " + key + " value at line " + std::to_string(line_number);
                return false;
            }
            if (key == "dark_theme") themes.dark = option->theme;
            else if (key == "light_theme") themes.light = option->theme;
            else explicit_theme = option->theme;
        } else if (key == "dark_mode") {
            bool dark = false;
            if (!parse_bool(line.substr(separator + 1), dark)) {
                error = "invalid dark_mode value at line " + std::to_string(line_number);
                return false;
            }
            legacy_theme = dark ? model::AppTheme::Black : model::AppTheme::Sand;
        }
    }

    themes.select(explicit_theme.value_or(legacy_theme));
    config.themes = themes;
    return true;
}

bool save_application_config(const std::string& path,
                             const ApplicationConfig& config,
                             std::string& error) {
    error.clear();

    const std::filesystem::path config_path(path);
    const auto parent = config_path.parent_path();
    if (!parent.empty()) {
        std::error_code filesystem_error;
        std::filesystem::create_directories(parent, filesystem_error);
        if (filesystem_error) {
            error = "could not create parent directory: " + filesystem_error.message();
            return false;
        }
    }

    std::vector<std::string> lines;
    std::ifstream input(path);
    std::string line;
    while (std::getline(input, line)) {
        lines.push_back(line);
    }

    std::vector<std::string> updated;
    bool in_application_section = false;
    bool found_application_section = false;
    bool wrote_theme = false;
    const std::array<std::string, 3> theme_lines{{
        std::string("theme=") + model::theme_option(config.themes.active).key,
        std::string("dark_theme=") + model::theme_option(config.themes.dark).key,
        std::string("light_theme=") + model::theme_option(config.themes.light).key,
    }};
    const auto write_theme = [&] {
        updated.insert(updated.end(), theme_lines.begin(), theme_lines.end());
        wrote_theme = true;
    };

    for (const auto& current_line : lines) {
        const auto normalized = trim(current_line);
        const bool section_header = normalized.size() >= 2 && normalized.front() == '[' &&
                                    normalized.back() == ']';
        if (section_header) {
            if (in_application_section && !wrote_theme) {
                write_theme();
            }
            in_application_section = is_section(current_line, "application");
            found_application_section = found_application_section || in_application_section;
        }

        if (in_application_section && (is_key(current_line, "theme") ||
                                       is_key(current_line, "dark_mode") ||
                                       is_key(current_line, "dark_theme") ||
                                       is_key(current_line, "light_theme"))) {
            if (!wrote_theme) {
                write_theme();
            }
            continue;
        }
        updated.push_back(current_line);
    }

    if (!wrote_theme) {
        if (!updated.empty() && !updated.back().empty()) {
            updated.emplace_back();
        }
        if (!found_application_section) {
            updated.emplace_back("[application]");
        }
        write_theme();
    }

    std::ofstream output(path, std::ios::trunc);
    if (!output) {
        error = "could not open file for writing";
        return false;
    }
    for (const auto& updated_line : updated) {
        output << updated_line << '\n';
    }
    if (!output) {
        error = "failed while writing file";
        return false;
    }

    return true;
}

} // namespace app
