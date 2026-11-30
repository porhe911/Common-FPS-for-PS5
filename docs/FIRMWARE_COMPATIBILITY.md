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
