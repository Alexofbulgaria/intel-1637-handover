# Intel #1637 - standalone mesh-shader crash repro

Target: Intel Arc A770 (vendor 0x8086, device 0x56A0), driver igvk64.dll
(exact build hash in ../evidence/crash-run-2026-12/intel-1637-zip-hash.txt).

## Build (MSYS2 UCRT64)

    pacman -S --needed mingw-w64-ucrt-x86_64-vulkan-headers mingw-w64-ucrt-x86_64-vulkan-loader
    cmake -S sample -B sample/build -G Ninja -DCMAKE_BUILD_TYPE=Release
      -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe
      -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe
    cmake --build sample/build

## Run (from the repo root)

    sample/build/intel1637_mesh_crash.exe evidence/spirv-dump-2026-12/wave64-direct 20

Optional modes:
- 3rd argument `meshfrag`: also attach the captured Fragment stage.
- Env `VALIDATE=1`: enable the Khronos validation layer (archived AnyPS5 run
  crashed 6/6 with validation active and zero VUID errors).

## What it does

Loads the byte-exact Mesh SPIR-V module captured at the archived crash
(spirv-007-stage7.bin). The module is the input vkCreateShaderModule received
(byte-identical; verified: driver's Pipeline.cpp applies no mesh patching).
Creates a graphics pipeline with rasterizerDiscardEnable=TRUE and required mesh
subgroup size 32 (matches the crashing pipeline: stages=4, discard=1,
subgroup=32), then issues vkCmdDrawMeshTasksEXT(1, 1, 1) per attempt.

## Expected result on affected driver

Process terminates with 0xC0000409, fault in igvk64.dll at igvk64+0x618fd5,
subcode 2 - matching ../evidence/crash-run-2026-12/.
On fixed drivers: prints "PHASE sample-finished-no-crash" and exits 0.
