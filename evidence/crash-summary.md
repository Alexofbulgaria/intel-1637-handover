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

## Evidence limits

The observed impact was termination of the application process. Root cause, effects beyond that process, and affected driver versions remain undetermined. A crash run from the successful ZIP-started build and a standalone Vulkan sample remain pending.

This copy retains the failure signature, run counts, and environment. Original debugger output, memory addresses, local paths, and command lines remain with the repository owner.
