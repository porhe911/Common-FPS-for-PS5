# Common FPS for PS5 v1.2.7

Real-time integer FPS overlay for PS4 and PS5 games on a modified PlayStation 5.
Distributed as a standalone ELF. Starting with v1.2.7, etaHEN plugin packaging is discontinued; previous release assets remain available.

## Download and installation

Download the standalone ELF from the [latest stable release](https://github.com/porhe911/Common-FPS-for-PS5/releases/latest) or install it via PS5 Payload Manager. v1.2.7 is a test candidate until hardware validation and publication.

Disable any old plugin autoload and reboot before replacing an older version, then start one ELF and launch a game. The overlay appears after the game and ShellUI readiness checks.
**Do not run the ELF and plugin together.**

## PS5 Payload Manager

Add the following custom source in **Settings → Manage Sources → Add Source**
(enable **Multiple Payload Sources** first if your manager requires it):

```text
https://raw.githubusercontent.com/porhe911/Common-FPS-for-PS5/main/repo.json
```

The catalog lists the latest stable standalone ELF with its SHA-256 checksum.
It keeps the same payload ID across releases so the manager can detect updates.
Reboot before launching an updated payload; disable any legacy plugin autoload first.
Catalog updates are checked hourly by GitHub Actions (or manually on demand).
Console-side catalog installation/update has not yet been hardware-tested.

## Features and settings

- FPS display for supported PS4 and PS5 games using DCE flip counters or HEN-shared FPS samples. Game-process memory scanning remains disabled on all firmwares.
- Compact bottom-left overlay by default: 22-unit font, purple label, white digits.
- Startup settling and filtering of brief FPS spikes; displayed readings are capped at 120 FPS. A DCE/video-output reading is **not a measurement of uncapped game-engine rendering FPS**.
- Automatic game-process and ShellUI recovery on supported firmware.
- Offline **Media → Common FPS** settings shortcut, checked on activation and
  installed when missing (firmware below 12).
- Persistent FPS overlay on/off switch in the settings page (v1.2.7 candidate).
- Four corners, font size 14–64, adjustable edge margins, digits-only mode and
  separate colors for the label and numbers.
- Eight named colors in each palette, plus custom HEX colors.
- D-pad navigation, **✕** activation and **OPTIONS** to save.

Choose your settings, select **Save** and press **✕**, or press **OPTIONS**.
Saved changes apply on the next one-second update and persist across restarts
in `/data/CommonFPS/config.ini`.

The settings page is embedded and works offline while the counter is running.
Position and size use the PS5 interface's logical 1920×1080 canvas. Adjust font
size for viewing distance and margins for TV overscan; physical screen diagonal
is not queried. Other PUI canvas sizes still need hardware testing.

## Firmware compatibility

Every release must preserve the SDK routes for every firmware family already
admitted by the compatibility lock. The executable regression matrix is
[tests/test_firmware_compatibility.cpp](tests/test_firmware_compatibility.cpp);
it is part of CTest and runs before every source build. A new route is added
only with an explicit SDK-family entry and the relevant backend tests. Unknown
or unverified SDK families fail closed; passing this matrix proves source
routing only, not hardware operation on every PS5.

| Firmware / SDK family | Runtime route in v1.2.7 candidate | Hardware evidence |
|---|---|---|
| 4.51 | MDBG | Historical hardware confirmation; v1.2.7 retest pending |
| 7.60 | MDBG | Backend path previously exercised; fresh v1.2.7 hardware retest pending |
| 8.20 | MDBG | Route covered by automated test; hardware test pending |
| 8.30–8.99 | Ptrace I/O | Route covered by automated test; hardware test pending |
| 9.00 / SDK 0x09050005 | MDBG | v1.2.5 tested; v1.2.7 retest pending |
| 9.03–9.59 | Ptrace I/O | Route covered by automated test; hardware test pending |
| 9.60 | Dedicated eta update-chain / Ptrace probe | Historical hardware confirmation; v1.2.7 retest pending |
| 9.70–10.99 | Ptrace I/O | Route covered by automated test; hardware test pending |
| 11.00–11.59 | Not admitted | Unsupported by current policy |
| 11.60 | Protected Ptrace transaction + checked MDBG read fallback | v1.2.3 tested; v1.2.7 retest pending |
| 12.xx | Not admitted | Unsupported by current policy |
| 13.00 / SDK 0x13000040 | Protected Ptrace transaction + checked MDBG read fallback | v1.2.6 tested; v1.2.7 retest pending |
| 13.02+, 13.20+, 14.xx | Not admitted | Unsupported by current policy |

The matrix distinguishes firmware routes from physical-console validation.
Do not advertise unsupported families as compatible merely because a nearby
version works. Firmware 12+ Media shortcut installation is a separate,
currently unavailable feature and is not implied by FPS runtime compatibility.


| System software | Hardware validation |
|---|---|
| **13.0** | **v1.2.6 tested on 2026-11-25:** FPS overlay working, ShellUI initialized, 60 FPS DCE samples and recovery after game PID change confirmed |
| **11.60** | v1.2.3 tested by the user on 2026-10-16; v1.2.6 **not yet tested** |
| **4.51** | Previously confirmed PS4/PS5 FPS, game switching and Rest Mode recovery; v1.2.6 **not yet tested** |
| **9.0** | v1.2.5 tested with GTA IV's 120 FPS game option on a 60 Hz TV; v1.2.6 regression test pending |
| **9.60** | Previously confirmed FPS/lifecycle baseline; v1.2.6 **not yet tested** |
| **7.60** | Fresh hardware test pending |
| **10.xx** | Experimental; hardware validation pending |
| **12.xx / other 13.xx** | v1.2.6 hardware validation pending |

**Scope of v1.2.6 confirmation:** FPS display on firmware **13.0** is now
confirmed, including successful renderer initialization and FPS sampling
after a change of game process. Actual 120 Hz output, Rest Mode, etaHEN
autoload and regression tests on older firmware remain unverified with this
version. The 9.0 GTA IV result belongs to v1.2.5. The Media shortcut installer
remains unavailable on firmware 12 and above. See the
[v1.2.6 release notes](release/RELEASE_NOTES_v1.2.6.md).

## Logs

- Controller: `/data/CommonFPS/CommonFPS.log`
- Renderer: `/data/CommonFPS/CommonFPS_shellui.log`

The old v1.2.3 root-level logs may remain; they are not automatically deleted.

Both logs are overwritten on each activation and limited to **64 KiB each**.
Saved settings are kept separately.

## Source and license

See [BUILDING.md](BUILDING.md) for source builds and tests.
Common FPS-owned source is licensed under **GPL-3.0-or-later**;
see [LICENSE](LICENSE) and [third-party notices](THIRD_PARTY_NOTICES.md).
