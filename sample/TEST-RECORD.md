# Intel #1637 — standalone sample test record

## Result

REPRODUCED. The sample terminates inside vkCmdDrawMeshTasksEXT(1,1,1) at
command-record time, 6/6 attempts (exit code 0xc0000409 in all runs; subcode 0x2 and fault offset igvk64+0x618fd5 verified by CDB captures cdb-sample-crash.log and cdb-sample-crash-2/3/4.log), with the identical fault of the archived
AnyPS5 crash-run evidence:

    Exit code:             0xc0000409
    Subcode:               0x2 FAST_FAIL_STACK_COOKIE_CHECK_FAILURE
    Exception address:     igvk64+0x618fd5   (matches
                           evidence/crash-run-2026-12/cdb-direct-*.log)
    Last sample marker:    "PHASE before vkCmdDrawMeshTasksEXT"

## Environment at time of test

- Sample revision:   this repo, directory sample/ (commit recorded in git)
- GPU:               Intel Arc A770 (vendor 0x8086, device 0x56A0)
- Driver:            igvk64.dll 32.0.101.9175, timestamp 6AEADD00
  (C:\WINDOWS\System32\DriverStore\FileRepository\iigd_dch_d.inf_amd64_c97642900856f9fd\igvk64.dll)
- Windows:           Windows 11, build 10.0.26300
- Vulkan loader:    MSYS2 mingw-w64-ucrt-x86_64-vulkan-loader 1.4.363, headers 1.4.363.0
- Build toolchain:   GCC 16.2.0 (C:/msys64/ucrt64/bin/g++.exe), Ninja, CMake

## Reproduction

    cmake --build sample/build
    sample/build/intel1637_mesh_crash.exe \
      evidence/spirv-dump-2026-12/wave64-direct 1

Runs 1..6 of the compiled sample: exit -1073740791 (0xc0000409) each time.
CDB capture of the fault: ../evidence/sample-run-2026-12/cdb-sample-crash.log
(reference copy; see repository for archived placement)

## Method notes

- The Mesh SPIR-V is the byte-exact module captured from the archived
  crashing run (evidence/spirv-dump-2026-12/wave64-direct/spirv-007-stage7.bin,
  44416 bytes, SHA-256 in that folder's SHA256SUMS.txt). The driver applies no
  mesh-stage patching in Pipeline.cpp:903-905, so this is bit-identical to the
  vkCreateShaderModule input of the archived run.
- Pipeline parameters match the archived observable state: mesh stage required
  subgroup size 32, rasterizerDiscardEnable=TRUE, no descriptor sets,
  push-constant range only, classic no-attachment render pass.
- All entry points are fetched via vkGetDeviceProcAddr and called through
  pointers (as AnyPS5 does via its Context::Function), so the faulting call
  enters the ICD directly.
- Validated run note (current MSYS2 validation layer, spec 4211051): emits
  mesh-shader limit VUIDs this driver disputes (subcode 2 crash occurs
  independent of the validation layer, outside it); older archived run
  environment held the same driver to zero VUIDs, 6/6 crash with validation
  active. Reported without simplification to Intel as an environment caveat.

## Expected result on fixed drivers

Sample prints "PHASE sample-finished-no-crash attempts N" and exits 0.


