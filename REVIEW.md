# Review notes

Scope: the app as of upstream `1992af4`, plus this fork. Severity: P1 crash, P2 wrong or unsafe, P3 cleanup.

| Severity | Site | Finding | Status |
| --- | --- | --- | --- |
| P1 | `uhf_module.c` `_m100_info_helper` | `malloc(0)` and unchecked length, crash on floating RX | fixed, host test |
| P1 | `uhf_module.c` `_m100_info_helper` | reused buffer not resized; `strlen` on unterminated memory | fixed |
| P1 | `uhf_module.c` `m100_module_info_alloc` | info pointers uninitialized, `free()` on garbage | fixed |
| P2 | `uhf_module.c` `setup_and_send_rx` | length 1 or 2 underflows `length - 3` | fixed by parser |
| P2 | `uhf_buffer.c` `uhf_buffer_alloc` | `closed` uninitialized | fixed |
| P2 | `uhf_app.c` `convertToHexString` | no NUL, and a literal returned to `free()` | fixed |
| P2 | `uhf_module.c` `m100_set_transmitting_power` | sent dBm where the wire wants hundredths | fixed |
| P2 | `uhf_module.h` defaults | region US, power 20 dBm | fixed to CN1, 12 dBm |
| P1 | `uhf_worker.c` `verify_module_connected` | no baud sweep; a module left at 9600 or 19200 showed the no-module screen | fixed, probes 115200/19200/9600 |
| P3 | `scenes/uhf_scene_module_info.c` | failure screen pointed at git only | now points at About |
| P3 | `uhf_worker.c` `read_bank_till_max_length` | no retry budget on repeated empty replies | left, tag is selected before the loop |
| P3 | `uhf_module.c` | checksum is validated, CRC of the info frame is not | left, info frames have no CRC |

## Device checks

2026-12-07, commit f15af75:

- Installed to `/ext/apps/UHF/uhf_rfid.fap`; `loader info` 8 s later: `Application "[YRM100] UHF RFID" is running`.
- Card copy md5 `53c4eb6b3c7c536105ee97b59de769e1`, size 48280, identical to the host build.
- Pending operator confirmation: floating-RX startup shows `No UHF Module found` without a reset, Retry with the harness reconnected shows Module Info, Settings reads 115200 / 12dBm / CN1, About shows the diagram and Details page.
- Tag read pending, no UHF tag on hand.
