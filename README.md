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

The original report records five failures in five runs of the affected fixture and five passes in five runs of the ordinary tessellation comparison. The diagnostic comparison recorded no Vulkan validation messages. The root cause, impact, and behavior on retail Windows or other driver versions remain unverified. [Intel tracker #1637](https://github.com/IGCIT/Intel-GPU-Community-Issue-Tracker-IGCIT/issues/1637)

## Evidence status

| Item | Status |
| --- | --- |
| Original AnyPS5 observations | Recorded in the tracker and retained in the local QA evidence |
| Evidence ZIP | Uses the synthetic AnyPS5 fixture. The archive remains in local custody |
| Build from the ZIP | Completed on 4 December 2026 at 13:57 UTC |
| Crash run from that build | No verified execution receipt |
| Standalone Vulkan sample | Pending |
| Intel PSIRT submission | No Intigriti case ID recorded in this handover |

## Triage request

Please assess the stack-cookie fast fail and advise which supported driver versions, Windows builds, and sanitized diagnostic artifacts are most useful for your investigation. Intel directs vulnerability reports to Intigriti. [Intel vulnerability handling guidelines](https://www.intel.com/content/www/us/en/security-center/vulnerability-handling-guidelines.html)
