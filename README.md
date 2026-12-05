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

## Evidence inventory

| Evidence | What it establishes | Where it is held |
| --- | --- | --- |
| Historical crash observations and paired QA results | Six diagnostic process terminations on the Arc A770. The archived debugger recorded the module, exception, and fast-fail subcode above. | This README summarizes the records. The original observations and paired results are held locally by the repository owner. |
| A770 comparison and basic Vulkan triangle control | Other mesh tests and ordinary tessellation passed. A separate triangle on the same GPU, driver, and Windows build passed all five pixel checks. | This README links the public comparison. The original triangle result is held locally. |
| AnyPS5 fixture ZIP and build completion receipt | The ZIP uses the AnyPS5 synthetic fixture. Its build completed successfully on 4 December 2026 at 13:57 UTC. | The original ZIP and receipt are held locally. |
| Intel's request for sample code and reproduction details | The request is open in the Graphics support case. | [Intel Graphics #1637](https://github.com/IGCIT/Intel-GPU-Community-Issue-Tracker-IGCIT/issues/1637#issuecomment-7393265853) |

## Private access for the engineer

- Contact the repository owner, `Alexofbulgaria`, with your GitHub username and the evidence you need. The owner can invite the approved GitHub account to this private repository for ongoing collaboration. Collaborator access on a personal GitHub repository includes write access. For a review that only requires reading, the owner can share a copy of the evidence brief over an approved private channel. [GitHub repository permissions](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/repository-access-and-collaboration/permission-levels-for-a-personal-account-repository)
- Ask the owner for the individual diagnostic records needed for the review. The first set to request is the redacted crash signature and environment record, the paired result summary, the triangle result, and the build completion receipt. The owner retains the original evidence.
- If Intel asks for additional diagnostics, use the private transfer channel agreed with Intel and reference the existing #1637 case. The Intigriti report remains a draft.

## Outstanding verification

- A crash run from the ZIP-started build is pending. Its receipt records a successful build.
- Intel's requested standalone Vulkan sample and verified reproduction steps are pending. A completed vendor handover would include an execution record tied to the exact sample revision, with the GPU, driver, Windows build, validation-layer version, attempt count, and observed result.
- Access to a matching Arc A770 test environment for the engineer still needs to be arranged. Record any differences from the historical configuration.
- The underlying cause, the affected driver range, and any impact beyond application-process termination remain undetermined.

## Triage request

Can the driver team investigate the recorded module, exception, and fast-fail subcode with Intel’s driver symbols? Please advise which crash metadata, supported driver versions, and Windows builds would be most useful, and how to provide those diagnostics privately. Intel’s request for sample code and reproduction details remains open. [Intel’s reply on #1637](https://github.com/IGCIT/Intel-GPU-Community-Issue-Tracker-IGCIT/issues/1637#issuecomment-7393265853)
