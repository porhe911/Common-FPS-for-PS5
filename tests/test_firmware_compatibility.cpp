/*
 * Common FPS firmware compatibility lock.
 * These expectations are release-blocking: do not change a previously
 * supported SDK route without an explicit compatibility decision and
 * hardware evidence. This test verifies routing, not physical-console PASS.
 */
#include "common_fps/shellui_hook_protocol.hpp"

#include <cassert>
#include <cstdint>
#include <iostream>

using common_fps::ShellUiHookBackend;
using common_fps::shellui_hook_backend;
using common_fps::shellui_hook_probe_backend;
using common_fps::shellui_main_thread_guard_backend;

static void expect_route(
    std::uint32_t sdk,
    ShellUiHookBackend guard,
    ShellUiHookBackend probe,
    ShellUiHookBackend patch,
    ShellUiHookBackend eta_patch) {
    assert(shellui_main_thread_guard_backend(sdk) == guard);
    assert(shellui_hook_probe_backend(sdk) == probe);
    assert(shellui_hook_backend(sdk, false) == patch);
    assert(shellui_hook_backend(sdk, true) == eta_patch);
}

int main() {
    constexpr auto U = ShellUiHookBackend::Unsupported;
    constexpr auto M = ShellUiHookBackend::Mdbg;
    constexpr auto P = ShellUiHookBackend::PtraceIo;

    // Previously supported low/mid firmware routes must never regress.
    expect_route(0x04510000U, M, M, M, M); // FW 4.51
    expect_route(0x07600000U, M, M, M, M); // FW 7.60
    expect_route(0x08200000U, M, M, M, M); // FW 8.20

    // Ptrace transition and the two observed FW 9.00 SDK families.
    expect_route(0x08300000U, P, P, U, U); // FW 8.30
    expect_route(0x08990000U, P, P, U, U); // FW 8.99
    expect_route(0x09000000U, M, M, U, U); // FW 9.00 family
    expect_route(0x09050005U, M, M, U, U); // User-observed FW 9.0 SDK
    expect_route(0x09030000U, P, P, U, U); // FW 9.03 family
    expect_route(0x09590000U, P, P, U, U); // FW 9.59

    // FW 9.60 retains its distinct, hardware-proven eta update-chain route.
    expect_route(0x09600005U, U, P, U, P);
    expect_route(0x09700000U, P, P, U, U); // FW 9.70
    expect_route(0x10000000U, P, P, U, U); // FW 10.00
    expect_route(0x10ff0000U, P, P, U, U); // upper admitted 10.xx SDK family

    // Explicitly admitted protected-transaction firmware families.
    expect_route(0x11600005U, P, P, U, U); // FW 11.60
    expect_route(0x13000040U, P, P, U, U); // FW 13.00

    // Deliberate fail-closed gaps: never silently claim these as supported.
    expect_route(0x11000000U, U, U, U, U); // FW 11.00
    expect_route(0x11500000U, U, U, U, U); // FW 11.50
    expect_route(0x12000000U, U, U, U, U); // FW 12.00
    expect_route(0x12500000U, U, U, U, U); // FW 12.50
    expect_route(0x13020040U, U, U, U, U); // FW 13.02 family
    expect_route(0x13200040U, U, U, U, U); // FW 13.20 family
    expect_route(0x14000040U, U, U, U, U); // FW 14.00 family

    // Protect the exact firmware classification helpers as well.
    assert(common_fps::firmware_uses_fw900_mdbg_guard(0x09000000U));
    assert(common_fps::firmware_uses_fw900_mdbg_guard(0x09050005U));
    assert(!common_fps::firmware_uses_fw900_mdbg_guard(0x09030000U));
    assert(common_fps::firmware_uses_protected_ptrace_guard(0x11600005U));
    assert(common_fps::firmware_uses_protected_ptrace_guard(0x13000040U));
    assert(!common_fps::firmware_uses_protected_ptrace_guard(0x12000000U));
    assert(!common_fps::firmware_uses_protected_ptrace_guard(0x13200040U));

    std::cout << "Firmware compatibility lock: PASS (supported routes retained; gaps fail closed)\n";
    return 0;
}
