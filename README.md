# Intel #1637 triage handover

This private handover records an Intel Arc A770 driver crash observed during AnyPS5 QA. The evidence inventory includes the original investigation and the owner's validation-active follow-up reported on 7 December 2026.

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

## Graphics controls

- Ten other mesh tests and ordinary tessellation passed on the Arc A770 in the AnyPS5 comparison. [AnyPS5 A770 results](https://github.com/boykopovar/AnyPS5/issues/15371#issuecomment-7412150796)
- A basic Vulkan triangle rendered successfully on 5 December 2026 at 00:15 UTC on the same Arc A770, driver 32.0.101.9175, and Windows build 26300.10075. All five pixel checks passed with zero validation errors and zero warnings. This control covers basic Vulkan rendering.
- A read-only desktop check on 6 December confirmed the same GPU, driver, and Windows build.

## Evidence inventory

| Evidence | What it establishes | Where it is held |
| --- | --- | --- |
| Historical crash observations and paired QA results | Six diagnostic process terminations on the Arc A770. The archived debugger recorded the module, exception, and fast-fail subcode above. | [Redacted crash summary](evidence/crash-summary.md). The repository owner retains the original observations and paired results. |
| A770 comparison and basic Vulkan triangle control | Other mesh tests and ordinary tessellation passed. A separate triangle on the same GPU, driver, and Windows build passed all five pixel checks. | [Passing control results](evidence/passing-controls.json). The repository owner retains the original records. |
| AnyPS5 fixture ZIP and build completion receipt | The ZIP uses the AnyPS5 synthetic fixture. Its build completed successfully on 4 December 2026 at 13:57 UTC. | [ZIP](evidence/Intel-1637-project-fixture-evidence.zip), [SHA-256](evidence/Intel-1637-project-fixture-evidence.zip.sha256), and [build receipt](evidence/anyps5-zip-build-receipt.json). The owner retains the local originals. |
| Intel's request for sample code and reproduction details | The request is open in the Graphics support case. | [Intel Graphics #1637](https://github.com/IGCIT/Intel-GPU-Community-Issue-Tracker-IGCIT/issues/1637#issuecomment-7393265853) |

## Private access for the engineer

- Contact the repository owner, `Alexofbulgaria`, with your GitHub username and the evidence you need. The owner can invite the approved GitHub account to this private repository for ongoing collaboration. Collaborator access on a personal GitHub repository includes write access. For a review that only requires reading, the owner can share a copy of the evidence brief over an approved private channel. [GitHub repository permissions](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/repository-access-and-collaboration/permission-levels-for-a-personal-account-repository)
- The evidence inventory links the redacted records available here. Ask the owner which additional diagnostics can be provided privately if the engineer needs more detail.
- If Intel asks for additional diagnostics, use the private transfer channel agreed with Intel and reference the existing #1637 case. The Intigriti report remains a draft.

## Outstanding verification

- The owner reports six validation-active follow-up crashes, documented above. Attach the raw rerun logs and establish their exact build identity and relationship to the ZIP-started build. The ZIP receipt records a successful build.
- Intel's requested standalone Vulkan sample and verified reproduction steps are pending. A completed vendor handover would include an execution record tied to the exact sample revision, with the GPU, driver, Windows build, validation-layer version, attempt count, and observed result.
- Access to a matching Arc A770 test environment for the engineer still needs to be arranged. Record any differences from the historical configuration.
- The underlying cause, the affected driver range, and any impact beyond application-process termination remain undetermined.

## Triage request

Can the driver team investigate the recorded module, exception, and fast-fail subcode with Intel’s driver symbols? Please advise which crash metadata, supported driver versions, and Windows builds would be most useful, and how to provide those diagnostics privately. Intel’s request for sample code and reproduction details remains open. [Intel’s reply on #1637](https://github.com/IGCIT/Intel-GPU-Community-Issue-Tracker-IGCIT/issues/1637#issuecomment-7393265853)

## Download and verify the AnyPS5 fixture ZIP

- [AnyPS5 fixture ZIP](evidence/Intel-1637-project-fixture-evidence.zip). Open its GitHub file page and use **Download raw file**.
- [SHA-256 checksum](evidence/Intel-1637-project-fixture-evidence.zip.sha256).

The archive is 82,019 bytes. Its SHA-256 is given below.

~~~text
66E99B4C019BC871FCC28F4B8A9BECDBD11171ECBF2669E314D48FCBC952573C
~~~

Run the following in the download folder and compare the resulting hash.

~~~powershell
Get-FileHash -LiteralPath '.\Intel-1637-project-fixture-evidence.zip' -Algorithm SHA256
~~~

The AnyPS5 ZIP built successfully. The owner reports six validation-active follow-up crashes. Their exact linkage to this ZIP-started build remains to be recorded. The standalone Vulkan sample remains pending.
