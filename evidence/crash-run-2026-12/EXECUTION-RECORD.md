# Intel Graphics #1637 — crash run from the archived build (execution record)

Follow-up executed locally on the original machine, completing the archived-runtime
reproduction. The relationship to the separate ZIP-started build remains open.

## Artifact identity

- Binary: the archived instrumented `agc_driver_tessellation_geometry_tests.exe`,
  SHA-256 7563C00ED6695C2F7C4AEA3A5657483F0914D0DE69859932626E763A033E4274
  (matches archived runtime-hashes.csv). All seven archived runtime files
  (exe, libc.prx, libkernel.prx, libSceAgcDriver.prx, libgcc_s_seh-1.dll,
  libstdc++-6.dll, libwinpthread-1.dll) re-verified in place at the recorded
  build path before any run according to the owner. A subsequent independent
  checksum review also confirmed all seven archived runtime hashes.
- libSceAgcDriver.prx SHA-256 D3390A0E88488C6DAAB24488454A047664B0E3A6F7FBDA7E04EA8371E9EB2557.
- Build dir and source tree intact at their recorded paths ("ac1128-b" / "ac1128");
  the separate ZIP build receipt establishes build success. Artifact equivalence
  between that build and this archived runtime remains to be established.
- Evidence bundle ZIP SHA-256: 66E99B4C019BC871FCC28F4B8A9BECDBD11171ECBF2669E314D48FCBC952573C.

## Environment (matches the archived record)

- GPU: Intel Arc A770 (8086:56a0), Intel driver 32.0.101.9175
  (igvk64.dll timestamp 6AEADD00, unchanged since the archived runs).
- OS: Windows build 26300.10075. Host CPU i9-12900HK.
- The owner reports Khronos validation 1.4.363 (manifest-verified) and MSYS2
  UCRT64 GCC 16.2.0 Rev7. The layered runs used a non-elevated console.
  The earlier unlayered attempts were elevated (see finding 3).
- Shared run env: PATH += C:\msys64\ucrt64\bin; ANYPS5_GPU=A770;
  ANYPS5_REQUIRE_VULKAN=1; ANYPS5_NO_SHADER_CACHE=1;
  VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation;
  VK_ADD_LAYER_PATH=C:/msys64/ucrt64/bin; VK_LOADER_DEBUG=layer;
  APS5_NO_PIPELINE_LTO=1; DISABLE_VULKAN_OBS_CAPTURE=1; APS5_NO_GPL unset.
  cmake add_test façade: ANYPS5_NO_SHADER_CACHE=1, APS5_NO_PIPELINE_JOURNAL=1,
  PATH-prepend to core/libs/libs/unpatched and C:/msys64/ucrt64/bin,
  working directory ac1128. ctest -R '^agc_driver_tessellation_geometry$' -j1 -V.

## Verification provenance

The twelve run logs, three debugger logs, and all three dump checksums were
reviewed locally on 7 December 2026. Each debugger log yields module-relative
RVA 0x618fd5 and fast-fail subcode 2. The six layered logs confirm instance
and device layer insertion with zero VUIDs. The restored environment,
pre-run hash checks, console-only phase details, WER setup, and clock check
are recorded from the owner's account.

## Run matrix (owner reports the same hash-verified binary)

- Unlayered runs ("archived-*.log"): 2026-12-06 15:46:35Z-15:46:40Z,
  3x indirect then 3x direct. Each run: exit 0xc0000409 (ctest exit 8),
  before-marker present, after-marker absent, WaitIdle/image compare never
  reached. --- Validation layer requested but never inserted, per loader
  lines; see finding 3.
- Layered runs ("layered-*.log"): 2026-12-07 00:27:22-00:27:28 local
  (= 2026-12-06 16:27Z), 3x indirect then 3x direct, same env plus
  VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation, VK_ADD_LAYER_PATH set,
  run from a non-elevated console. Each run: instance + device layer
  "VK_LAYER_KHRONOS_validation" inserted (loader lines present);
  zero VUID messages; exit 0xc0000409 at the same before-marker.

| Arm                              | Result           | Layer inserted | VUIDs |
|----------------------------------|------------------|----------------|-------|
| Indirect draw (x3, layered)      | 0xc0000409 in-call | yes          | 0     |
| Direct one-group (x3, layered)   | 0xc0000409 in-call | yes          | 0     |
| Indirect draw (x3, unlayered)    | 0xc0000409 in-call | no*          | n/a   |
| Direct one-group (x3, unlayered) | 0xc0000409 in-call | no*         | n/a   |

*requested via VK_INSTANCE_LAYERS but loader reported "was not found" —
root-caused after the first attempt (finding 3). These runs still establish
that the failure occurs with validation active and inactive in the tested configurations.

The owner's console review records this pre-draw pipeline sequence in the
layered runs. Some phase details were visible in the console stream and are
recorded from that review:
vkCreateGraphicsPipelines site=PipelineLibrary.cpp:253 stages=0 flags=0x800
-> :253 stages=3 flags=0x800 -> :253 stages=1 flags=0x800 -> :253 stages=0
flags=0x800 -> :303 stages=0 flags=0x0, each returning result=0, then
vkCmdDrawIndexed at Draw.cpp:2622, then the failing mesh draw. (DrawReference
pipelines at :253 stages=[0,3,1,0] and :303 precede DrawReference; the
failure window is DrawThroughGeometry.)

## CDB captures (archived command replicated:
## cdb -logo <log> -c "sxe 0xc0000409" <exe>, working directory ac1128)

All three captures: exception c0000409, Parameter[0]=2
(FAST_FAIL_STACK_COOKIE_CHECK_FAILURE), fault at igvk64+0x618fd5,
frames igvk64!ctlClose+0x2af215 (int 29h) and
igvk64!vk_icdNegotiateLoaderICDInterfaceVersion+0x216415, partial unwind.
igvk64 version 32.0.101.9175, timestamp 6AEADD00, size 0x1BDF000.
This is an exact match to the archived capture's module, exception, subcode
and RVA.

1. cdb-direct-repeat.log — validation inactive (clean path).
   intel1637-direct.dmp SHA-256 0A87865AC41F0895129EC84CF75B22890666A703856E157090D3C44BDA95C468
2. cdb-direct-obs-cache.log — OBS hook injected + shader cache path active
   (env vars lost in that console session; OBS/no-cache vars unset). Loader
   phases show flags=0x800800 and an extra PipelineLibrary.cpp:333 creation
   (flags=0x400) — same crash. Environment-variant observation.
   intel1637-direct-obs-cache.dmp SHA-256 089181515709AC57B08ED34EA4183AD5597BC829FF0FA9FEB18A75F8F4F9C204
3. cdb-direct-layered.log — validation 1.4.363 instance+device layer active
   (archived-session parity; loader lines show layer insertion, no OBS,
   no shader-cache line; pipeline sequence identical to layered ctest runs).
   intel1637-direct-layered.dmp SHA-256 4AD53FAFDA9123170A4EB11F8AA7ACDBAB28D35BF1FA9621EC5840260C3C2A5F

The three SHA-256 sidecar files are included in this evidence folder.
The validation-active log and matching full dump are available in the private
[Slot A capture release](https://github.com/Alexofbulgaria/intel-1637-handover/releases/tag/capture-20261207-slot-a),
with download hashes independently verified. The owner retains all three
original dumps locally. The two earlier dumps can be requested privately.

## WER observation

WER LocalDumps was pre-configured for this exe (HKLM
...\LocalDumps\agc_driver_tessellation_geometry_tests.exe, DumpType=2),
but the owner observed no WER dump or Event 1000 for the failing process,
while other applications produced WER records. The mechanism behind that
absence remains undetermined. In-driver crash handling is a hypothesis.
CDB produced the captures and dumps listed above.

## Findings

1. Layer-independence: the failure (exit 0xc0000409, igvk64+0x618fd5,
   subcode 2, same before/after-marker pattern) reproduces identically with
   and without the validation layer active.
2. The recorded direct diagnostic variant also crashed at the same RVA and
   fast-fail subcode. It retains the surrounding application configuration.
   The standalone minimal Vulkan sample remains pending.
3. Elevated-shell suppression of loader env vars: the first run attempts
   appeared to show the validation layer missing ("was not found") while all
   the env vars were set. Root cause: the loader ignores VK_LAYER_PATH,
   VK_ADD_LAYER_PATH, and VK_IMPLICIT_LAYER_PATH for elevated processes (VK_LOADER_DEBUG=all,
   "Loader is running with elevated permissions"). Runs must be launched from
   a NON-elevated console to reproduce the archived configuration.
   A non-elevated archived process is consistent with the successful layer
   discovery in the historical record. Its privilege level remains an inference.
4. OBS+cache comparison: a CDB run with OBS's graphics-hook injected and the
   shader-disk-cache path active showed a different pipeline-creation
   sequence (flags=0x800800; extra PipelineLibrary.cpp:333 :0x400
   creation) but the same crash at the same RVA. The phase details are
   recorded from the owner's console review. This comparison covers the
   tested configurations.
5. No WER report for the failing process (see WER observation above);
   the three CDB captures supplied usable dumps for this investigation.

## Timeline (machine local time = China Standard Time, UTC+8, no DST;
## harness footers print UTC; see environment note)

- Unlayered arm: 2026-12-06 15:46:35Z-15:46:40Z (archived-*.log footers).
- Loader-diagnosis probe (VK_LOADER_DEBUG=all, elevated console):
  loader-debug-probe.log, between the arms.
- Layered arm: 2026-12-07 00:27:22-00:27:28 local, = 16:27Z.
- CDB captures, 2026-12-07 local: 00:17:05 (clean), 00:44:57 (OBS+cache),
  00:47:55 (layered = 2026-12-06 16:47Z).
- Windows SDK Debugging Tools installed via winget between the arms;
  CDB 10.0.26100.7705 used for all captures.

Environment note: machine located in China (China Standard Time, UTC+8,
no DST); a VPN runs persistently. Clock verified against Get-TimeZone and an
HTTP Date-header cross-check at time of record (drift -1.0 s; w32tm service
not running - non-domain default - HTTP check used instead). The VPN has no
effect on file timestamps, recorded stamps, hashes, or the crash signature;
noted for provenance only.

## Not addressed by this run

- Root cause within igvk64.dll, the affected driver-range boundary, and any
  impact beyond application-process termination remain undetermined.
- The standalone minimal Vulkan sample remains pending (Intel's request).
