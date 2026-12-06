# Intel #1637 source extract inventory

Five AnyPS5 source extracts are available locally for the driver engineer. The extract numbers match the owner's local inventory. The line counts and SHA-256 checksums were verified from the saved files on 7 December 2026.

| Extract | Scope | Measured lines | Bytes | SHA-256 |
| --- | --- | ---: | ---: | --- |
| 1 | Diagnostic source diff showing which parts of AnyPS5 were instrumented during the archived investigation | 278 | 21,598 | `97547F6AE4AF0956EF9EF0D124C763BECD08B07B2068E8613F522013B3E19146` |
| 2 | Graphics pipeline source context | 90 | 6,789 | `A52CDD8E0E7FC2156CAB730E59CC197D216641358394484B61D350313B4D63BF` |
| 3 | Pipeline-library source context | 140 | 9,351 | `4F58F66940010EA83E5A7FD3AFD150DA46D601E622E89974F50935F24459348B` |
| 4 | Graphics draw source context | 89 | 6,579 | `664D6DA0FCB6068E9AAAFA887252FD71D1A7D204BFAB26634960156909AA351E` |
| 5 | Tessellation and geometry fixture source | 451 | 27,719 | `44835B35619A79BFA5FC4FF9BC5A5FCAEC49A31CB1254C3CDEA4AFCD4A383689` |

The repository owner retains the original extracts locally. This inventory provides their scope and checksums for private review.

The extracts provide application-side context for the archived-runtime investigation. The execution record contains the crash evidence. The separate ZIP-started build succeeded and its crash status remains unverified. [Execution record](execution-record-20261207.md) · [ZIP build receipt](anyps5-zip-build-receipt.json)
