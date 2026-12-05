# Intel #1637 triage handover

This private handover records an Intel Arc A770 driver crash observed during AnyPS5 QA. An Intel security assessment and an independent run from the archived build remain open.

## Recorded observation

| Field | Reported value |
| --- | --- |
| GPU | Intel Arc A770 (PCI ID 8086:56a0) |
| CPU | Intel Core i9-12900HK |
| Graphics driver | 32.0.101.9175 |
| OS | Windows build 26300.10075 |
| Application | AnyPS5 synthetic graphics fixture, revision `69d574e9a2ccefb0472df87d61f1631f94039306` |
| Failure | Process termination in `igvk64.dll` with `0xc0000409`, fast-fail subcode 2 (`FAST_FAIL_STACK_COOKIE_CHECK_FAILURE`) |

The original report records five failures in five runs of the affected fixture and five passes in five runs of the ordinary tessellation comparison. A separate paired diagnostic comparison recorded six application process terminations on the Arc A770, three in each variant. Khronos validation 1.4.363 logged zero Vulkan validation rule identifiers (VUIDs) in those six runs. Independent validation of the exact Arc shader module is still pending. The root cause, impact, and behavior on retail Windows or other driver versions remain unverified. [Intel tracker #1637](https://github.com/IGCIT/Intel-GPU-Community-Issue-Tracker-IGCIT/issues/1637)

## Graphics controls

- Ten other mesh tests and ordinary tessellation passed on the Arc A770 in the AnyPS5 comparison. [AnyPS5 A770 results](https://github.com/boykopovar/AnyPS5/issues/15371#issuecomment-7412150796)
- A basic Vulkan triangle rendered successfully on 5 December 2026 at 00:15 UTC on the same Arc A770, driver 32.0.101.9175, and Windows build 26300.10075. All five pixel checks passed with zero validation errors and zero warnings. This control covers basic Vulkan rendering.
- A read-only desktop check on 6 December confirmed the same GPU, driver, and Windows build.

## Evidence status

| Item | Status |
| --- | --- |
| Original AnyPS5 observations | Recorded in the tracker and retained in the local QA evidence |
| Evidence ZIP | Uses the synthetic AnyPS5 fixture. The archive remains in local custody |
| Build from the ZIP | Completed successfully on 4 December 2026 at 13:57 UTC |
| Crash run from that build | Pending |
| Standalone Vulkan sample | Pending |
| Intel PSIRT submission | Intigriti draft remains unsubmitted |

## Triage request

Can the driver team investigate the recorded module, exception, and fast-fail subcode with Intel’s driver symbols? Please advise which crash metadata, supported driver versions, and Windows builds would be most useful, and how to provide those diagnostics privately. Intel’s request for sample code and reproduction details remains open. [Intel’s reply on #1637](https://github.com/IGCIT/Intel-GPU-Community-Issue-Tracker-IGCIT/issues/1637#issuecomment-7393265853)
