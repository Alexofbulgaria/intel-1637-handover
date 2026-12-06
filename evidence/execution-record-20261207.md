# Intel #1637 execution record — 7 December 2026

## Outcomes

| Arm | Runs | Validation | Result |
| --- | --- | --- | --- |
| Layered indirect diagnostic | 3/3 | Instance and device validation active, zero VUIDs. Owner reports version 1.4.363. | `0xc0000409` before the mesh draw returned |
| Layered direct diagnostic | 3/3 | Instance and device validation active, zero VUIDs. Owner reports version 1.4.363. | `0xc0000409` before the mesh draw returned |
| Earlier unlayered diagnostic | 6/6 | Khronos layer missing in these elevated attempts | Same process termination, `0xc0000409` |
| Earlier CDB capture | 1 | Owner reports validation inactive | `igvk64.dll+0x618fd5`, fast-fail subcode 2 |
| Validation-active CDB capture | 1 | Instance and device validation active, zero VUIDs | Archived RVA, subcode and frames match. Slot A complete. |
| Archived runtime identity | 7 files checked | SHA-256 comparison with archived runtime manifest | All seven hashes match |
| Full dump | 443,458,591 bytes | Checksum verified, original held locally | `intel1637-direct.dmp` |

The failure occurs with Khronos validation active and inactive in these tested configurations. The six layered logs contain both instance-layer and device-layer insertion messages, zero `VUID-` lines, a before-mesh-draw marker, and the `0xc0000409` exit. A targeted check found zero after-mesh-draw markers.

The debugger capture records the same module-relative address as the archived investigation. The module load base and exception address yield RVA `0x618fd5`. The debugger explicitly records `FAST_FAIL_STACK_COOKIE_CHECK_FAILURE`, subcode `0x2`.

## Validation-active debugger capture — Slot A complete

The owner marked Slot A complete on 7 December 2026 after the archived debugger configuration was reproduced with Khronos validation active. The locally saved `cdb-direct-layered.log` confirms the following signature and layer checks.

| Check | Result |
| --- | --- |
| Instance and device layers | `VK_LAYER_KHRONOS_validation` inserted at both levels |
| Validation DLL | Loaded from the MSYS2 installation |
| VUID messages | Zero |
| OBS lines | Zero |
| Shader disk cache lines | Zero |
| Exception | `c0000409`, fast-fail subcode 2 |
| Module-relative exception address | `igvk64.dll+0x618fd5`, matching the archived RVA |
| Export-symbol frames | `ctlClose+0x2af215` and `vk_icdNegotiateLoaderICDInterfaceVersion+0x216415` |
| Driver version and timestamp | `32.0.101.9175`, timestamp `6AEADD00` |
| Full dump | `intel1637-direct-layered.dmp`, 485,351,395 bytes |

The saved log and dump checksum were independently checked during this update. The owner additionally reports the console's four environment variables were present, validation version 1.4.363, matching archived debugger command and binary, and phase markers with flags `0x800` at sites 253/303 only. Those console phase markers and the environment echo are preserved here as the owner's stream review. The saved log's scan returned zero `PipelineLibrary.cpp:333` lines.

The full dump is available in the private capture release. The owner also retains the local original. Its SHA-256 is given below.

```text
4AD53FAFDA9123170A4EB11F8AA7ACDBAB28D35BF1FA9621EC5840260C3C2A5F
```

The saved debugger log SHA-256 is given below.

```text
752A2AA45D80A89639388938BB04D3AEB6B2E474CACD3DBDE0C594632F911472
```

This completes Slot A's archived-runtime debugger reproduction with validation active. The separate ZIP-started build's execution provenance and the standalone Vulkan sample remain open.

## Download the validation-active capture

| File | Size in bytes | Private download |
| --- | --- | --- |
| `cdb-direct-layered.log` | 21,343 | [Download log](https://github.com/Alexofbulgaria/intel-1637-handover/releases/download/capture-20261207-slot-a/cdb-direct-layered.log) |
| `intel1637-direct-layered.dmp` | 485,351,395 | [Download full dump](https://github.com/Alexofbulgaria/intel-1637-handover/releases/download/capture-20261207-slot-a/intel1637-direct-layered.dmp) |
| `SHA256SUMS.txt` | SHA-256 entries for both files | [Download checksums](https://github.com/Alexofbulgaria/intel-1637-handover/releases/download/capture-20261207-slot-a/SHA256SUMS.txt) |

The files are attached to the private repository's [Slot A capture release](https://github.com/Alexofbulgaria/intel-1637-handover/releases/tag/capture-20261207-slot-a). Access follows the repository's permissions. The log and dump preserve the uploaded originals. Their SHA-256 values match the values recorded in the Slot A section.

## Environment and provenance

The owner reports restoration of the original machine, Intel Arc A770, driver `32.0.101.9175`, Windows build `26300.10075`, GCC 16.2.0 Rev7 toolchain, and Khronos validation 1.4.363. The historical fixture source revision is `69d574e9a2ccefb0472df87d61f1631f94039306`.

On 7 December, the assistant independently checked the twelve local run logs, loader probe, selected debugger signature fields, current runtime hashes, and dump checksum. Validation-layer version and the pre-run identity check are recorded from the owner's account. The runtime hashes were also verified at this review.

The layered run logs are dated 7 December 2026 around 00:27 China Standard Time. The provenance check on 7 December traced the executable path in each follow-up CTest log. All 12 paths identify the archived runtime, including six validation-active runs and six earlier runs. The separate AnyPS5 ZIP-started build has a successful completion receipt dated 4 December. Review of that build's records found no CTest execution record or crash outcome for its executable. [ZIP build receipt](anyps5-zip-build-receipt.json)

## Elevation and layer discovery

The loader probe explicitly reports elevated permissions, ignored layer-path environment variables, and failure to find `VK_LAYER_KHRONOS_validation`. Elevation explains the missing layer in those earlier attempts.

For layer discovery through environment paths, the console must run without elevation. This is the loader's documented security behavior. The historical runs having used a non-elevated process is consistent with successful environment-path discovery. Their process privilege level is an inference. [Khronos loader documentation](https://github.com/KhronosGroup/Vulkan-Loader/blob/main/docs/LoaderLayerInterface.md#exception-for-elevated-privileges)

The earlier PowerShell pattern-array paste error affected the verification search. The local logs retain the run results.

## Archived runtime identity

| File | SHA-256 |
| --- | --- |
| `agc_driver_tessellation_geometry_tests.exe` | `7563C00ED6695C2F7C4AEA3A5657483F0914D0DE69859932626E763A033E4274` |
| `libc.prx` | `8B4FBF5F0178B25D5796CC17067A3066FEC34E9DE031F52EC274707348832A0B` |
| `libgcc_s_seh-1.dll` | `44F6318F96EB2AAF6E90400BB1178AB6D55B01AE2CF24846D6B30D96E87E89DD` |
| `libkernel.prx` | `22627EBC6EF740D0A3F9DB4A867B6941827957A74460DA550BEE18B5491DC385` |
| `libSceAgcDriver.prx` | `D3390A0E88488C6DAAB24488454A047664B0E3A6F7FBDA7E04EA8371E9EB2557` |
| `libstdc++-6.dll` | `098E4964E3C8179847F7A1C313D2E8020CA12DF3F1D18878A417A8F54D41505A` |
| `libwinpthread-1.dll` | `94A9A4E2FE27B4BC827A4B209E9DEB4CC3DC34BC025DF06B849144F9D4C588F8` |

## Full dump custody

The owner retains `intel1637-direct.dmp` locally under `E:\qa-anyps5\dumps`. Its SHA-256 is given below.

```text
0A87865AC41F0895129EC84CF75B22890666A703856E157090D3C44BDA95C468
```

## Layered run log checksums

The original logs remain with the owner under `E:\qa-anyps5\runs`.

| Log | SHA-256 |
| --- | --- |
| `layered-direct-1.log` | `7B2ACE6F3BE8A7EC9A375C4CFA8D947A019C3A0F814293BAB7E114810AC32E2F` |
| `layered-direct-2.log` | `081771897128ECAAA5E08275917BEFA41DB81865DCE2F8289406E00744634BD2` |
| `layered-direct-3.log` | `8FBA720DD78039777D39F157C434C85393969A67458ADE2C364B0FB04BB05FD7` |
| `layered-indirect-1.log` | `2A9893D91BF6B958175A87BCA66B2E05BC6CFECD312ACF97C370EE98CDCEE872` |
| `layered-indirect-2.log` | `BA0517E77FA62092279B96B1BEF77912FE5710588D9BBE69BE4395218B442EBC` |
| `layered-indirect-3.log` | `1B46B4E99AA0828FE2E3F2BD8E52401051E65BB5CC72F780BFA5B1DF7B6FBD64` |

## Remaining work

The standalone Vulkan sample, independent validation of the exact Arc shader module, root-cause attribution, and effects beyond application-process termination remain open. The separate AnyPS5 ZIP build receipt continues to record build success. The Intigriti submission remains a draft.
