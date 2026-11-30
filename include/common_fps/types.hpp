/*
 * Common FPS for PS5
 * Copyright (C) 2026 porhe911
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include "common_fps/constants.hpp"
#include <cstdint>
#include <string>

namespace common_fps {

using ProcessId = int;

enum class Corner {
    TopLeft,
    TopRight,
    BottomLeft,
    BottomRight,
};

struct Vec2 {
    float x{};
    float y{};
};

struct OverlayConfig {
    Corner corner = Corner::BottomLeft;
    int font_size = kDefaultFontSize;
    float margin_x = kDefaultMarginX;
    float margin_y = kDefaultMarginY;
    bool show_label = true;
    std::uint32_t label_color = 0xB366FF;
    std::uint32_t value_color = 0xFFFFFF;
    bool enabled = true; // Old config files remain enabled.
};

struct OverlayFrame {
    bool visible = false;
    bool loading = true;
    int fps = 0;
    OverlayConfig config{};
    Vec2 anchor{};
};

} // namespace common_fps
