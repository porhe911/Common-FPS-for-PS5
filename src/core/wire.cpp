/*
 * Common FPS for PS5
 * Copyright (C) 2026 porhe911
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "common_fps/wire.hpp"
#include "common_fps/constants.hpp"
#include "common_fps/layout.hpp"
#include "common_fps/config.hpp"

#include <algorithm>

namespace common_fps {

static std::uint8_t encode_corner(Corner corner) {
    switch (corner) {
        case Corner::TopLeft: return 0;
        case Corner::TopRight: return 1;
        case Corner::BottomLeft: return 2;
        case Corner::BottomRight: return 3;
    }
    return 2;
}

static Corner decode_corner(std::uint8_t corner) {
    switch (corner) {
        case 0: return Corner::TopLeft;
        case 1: return Corner::TopRight;
        case 3: return Corner::BottomRight;
        case 2:
        default: return Corner::BottomLeft;
    }
}

WirePacket make_wire_packet(
    const OverlayFrame& frame,
    std::uint64_t sequence) {

    WirePacket packet;
    packet.sequence = sequence;
    const bool valid_rate = frame.fps >= 0 && frame.fps <= kMaxDisplayFps;
    packet.fps = valid_rate ? frame.fps : 0;
    packet.loading = frame.loading || !valid_rate ? 1 : 0;
    packet.corner = encode_corner(frame.config.corner);
    packet.font_size = static_cast<std::uint16_t>(
        std::clamp(frame.config.font_size, kMinFontSize, kMaxFontSize));
    packet.margin_x = frame.config.margin_x;
    packet.margin_y = frame.config.margin_y;
    packet.show_label = frame.config.show_label ? 1 : 0;
    packet.overlay_hidden = frame.config.enabled ? 0 : 1;
    packet.label_color = frame.config.label_color & 0xFFFFFF;
    packet.value_color = frame.config.value_color & 0xFFFFFF;
    return packet;
}

WirePacket make_shutdown_wire_packet(std::uint64_t sequence) {
    WirePacket packet{};
    packet.magic = kWireShutdownMagic;
    packet.sequence = sequence;
    packet.loading = 1;
    return packet;
}

bool is_shutdown_wire_packet(const WirePacket& packet) noexcept {
    return packet.magic == kWireShutdownMagic &&
        packet.version == kWireVersion &&
        packet.size == sizeof(WirePacket);
}

std::optional<OverlayFrame>
decode_wire_packet(const WirePacket& packet) {
    if (packet.magic != kWireMagic ||
        packet.version != kWireVersion ||
        packet.size != sizeof(WirePacket) || packet.overlay_hidden > 1) {
        return std::nullopt;
    }

    OverlayFrame frame;
    frame.config.enabled = packet.overlay_hidden == 0;
    frame.visible = frame.config.enabled;
    const bool valid_rate = packet.fps >= 0 && packet.fps <= kMaxDisplayFps;
    frame.loading = packet.loading != 0 || !valid_rate;
    frame.fps = valid_rate ? packet.fps : 0;
    frame.config.corner = decode_corner(packet.corner);
    frame.config.font_size = std::clamp(
        static_cast<int>(packet.font_size),
        kMinFontSize,
        kMaxFontSize);
    frame.config.margin_x = std::max(0.0f, packet.margin_x);
    frame.config.margin_y = std::max(0.0f, packet.margin_y);
    frame.config.show_label = packet.show_label != 0;
    frame.config.label_color = packet.label_color;
    frame.config.value_color = packet.value_color;
    frame.config = sanitize_config(frame.config);
    frame.anchor = compute_anchor(frame.config);
    return frame;
}

} // namespace common_fps
