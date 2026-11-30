// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include <cstdint>

#include "ui/color_provider.h"

namespace settings {

// Settings' own colours, after the toolkit's; colors.cpp gives them for
// each theme. Retune the look there rather than at the use sites.
enum class SettingsColor : uint16_t {
    SidebarBackground = uint16_t(nord::ui::ColorId::ApplicationFirst),
    SidebarItemCurrent,

    RowHighlight,
    RowComboBoxHovered,
    RowComboBoxOpen,
    StandardButtonBackground,
    KeyCap,
    PreferredLanguageTag,
    WallpaperPlaceholder,

    TimeZoneMapPill,

    BatteryChipBackground,
    BatteryChipBorder,
    GraphGrid,
    GraphBaseline,
    GraphProbe,
};

void addSettingsColors(nord::ui::ColorMixer& mixer, const nord::ui::Theme& theme);

// Added before main by every program that names one of the colours.
[[maybe_unused]] inline const bool settingsColorsAdded =
    (nord::ui::ColorProvider::addMixer(addSettingsColors), true);

} // namespace settings
