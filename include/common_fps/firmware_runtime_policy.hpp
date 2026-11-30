/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <cstdint>
namespace common_fps {

// Label the hardware-test path; this is not a renderer/sampler suppression gate.
inline constexpr bool firmware_is_fw1160(std::uint32_t sdk) noexcept {
    return (sdk & 0xffff0000U) == 0x11600000U;
}

// FW 13.00: exact observed SDK family; runtime route retained after v1.2.6 hardware PASS.
// This classifies SDKs; it does not assert that every 13.xx release is supported.
inline constexpr bool firmware_is_fw1300(std::uint32_t sdk) noexcept {
    return (sdk & 0xffff0000U) == 0x13000000U;
}

inline constexpr bool firmware_uses_protected_ptrace_guard(std::uint32_t sdk) noexcept {
    return firmware_is_fw1160(sdk) || firmware_is_fw1300(sdk);
}

// The submitted FW 9.x log reports SDK 0x09050005.
// Keep both explicitly observed 9.00 SDK families; do not broaden this match
// without a route test and hardware evidence.
inline constexpr bool firmware_uses_fw900_mdbg_guard(std::uint32_t sdk) noexcept {
    const std::uint32_t family = sdk & 0xffff0000U;
    return family == 0x09000000U || family == 0x09050000U;
}
} // namespace common_fps
