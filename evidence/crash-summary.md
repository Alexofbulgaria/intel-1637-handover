# Intel #1637 — redacted crash summary

## Observed failure

The AnyPS5 application process terminated inside Intel's Windows Vulkan driver module `igvk64.dll`. The archived debugger recorded exception `0xc0000409` with fast-fail subcode 2 (`FAST_FAIL_STACK_COOKIE_CHECK_FAILURE`).

The original stock fixture crashed in five of five runs. A separate diagnostic comparison recorded six crashes across two variants, with three in each. Khronos validation 1.4.363 was active in those six diagnostic runs and logged zero Vulkan validation rule identifiers (VUIDs). Independent validation of the exact Arc shader module remains pending. [Intel Graphics #1637](https://github.com/IGCIT/Intel-GPU-Community-Issue-Tracker-IGCIT/issues/1637)

## Historical environment

| Field | Value |
| --- | --- |
| GPU | Intel Arc A770 (PCI ID 8086:56a0) |
| CPU | Intel Core i9-12900HK |
| Graphics driver | 32.0.101.9175 |
| Windows build | 26300.10075 |
| AnyPS5 source revision | `69d574e9a2ccefb0472df87d61f1631f94039306` |

## Validation-active follow-up reported on 7 December 2026

The repository owner reports six follow-up crashes on the Arc A770 with Intel graphics driver `32.0.101.9175`. All six runs had Khronos validation active and zero `VUID-` messages.

| Check | Reported result |
| --- | --- |
| Run count | 6/6 crashes, comprising three indirect and three direct diagnostic runs |
| Instance validation | Loader output confirmed insertion of `VK_LAYER_KHRONOS_validation` |
| Device validation | Loader output confirmed insertion of `VK_LAYER_KHRONOS_validation` on the device call stack |
| Validation diagnostics | Zero `VUID-` messages across all six logs |
| Termination | Each run exited with `0xc0000409` after the before-call marker. The corresponding after-call marker was absent. |
| Driver | `igvk64.dll` on the Arc A770, driver `32.0.101.9175` |

### Earlier missing-layer explanation

The earlier loader output explicitly reported elevated permissions, ignored layer search-path environment variables, and failure to find `VK_LAYER_KHRONOS_validation`. This explains the missing layer in those elevated attempts. Khronos documents that the Vulkan loader ignores user-defined layer search paths for elevated applications. [Khronos loader documentation](https://github.com/KhronosGroup/Vulkan-Loader/blob/main/docs/LoaderLayerInterface.md#exception-for-elevated-privileges)

The six follow-up logs confirmed layer insertion at both levels and the continuing process termination. The reported PowerShell pattern-array paste error affected the verification search.

### Record provenance

This follow-up records the owner's log review supplied on 7 December 2026. Raw rerun logs, the exact tested build identity, its relationship to the ZIP-started build, the rerun Windows build, and the validation-layer version remain to be attached or recorded. The historical environment above belongs to the original investigation.

The driver crash's underlying cause and the exact Arc shader module's independent validity remain open.

## Evidence limits

The observed impact was termination of the application process. Root cause, effects beyond that process, and affected driver versions remain undetermined. The owner reports six validation-active follow-up crashes as documented above. Their exact linkage to the ZIP-started build remains to be recorded. A standalone Vulkan sample remains pending.

This copy retains the failure signature, run counts, and environment. Original debugger output, memory addresses, local paths, and command lines remain with the repository owner.
