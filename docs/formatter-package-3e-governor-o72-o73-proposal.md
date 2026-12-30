# Governor O72/O73 typed UTF-8 proposal migration

## Scope and baseline
- Repository: \`knightofflamingsword-beep/pirates-archlinux\`
- Base: \`41448b947a73401f153f416a69742d715a08d491\`
- Branch: \`feat/governor-o72-o73-proposal-utf8\`
- Scope: O72 proposal prompt and O73 accepted-proposal reply only.

No translation catalogue, gameplay rules, resource/save data, global formatter APIs, or unrelated Governor dialogue are changed.

## Production behavior
O72 and O73 have separate source literals, separate UTF-8 chain instances, separate typed argument lookup, and separate publication. Both retain the original argument order (\`RANK\`, then \`PCNAME\`) and \`WordWrap(48, 0)\`.

The typed path is limited to Modern Russian outside Pirate Day. Other locales, Pirate Day, and builds without \`PIRATES_MODERN\` retain synchronous legacy \`SetText\` followed by \`WordWrap\`.

O72 retains the original no-timeout choice box. Only ASK enters O73; decline follows the existing declined-marriage path and never formats O73. O73 retains the original wedding timeout. The existing O74 pronouncement, wedding scene, music, and marriage-state sequence remains after O73 and is outside both fallback callbacks.

## Failure isolation
The O72 and O73 fault-injection points are independent. Each UTF-8 chain's callback contains only its own original \`SetText\`; the chain's wrap fallback replays the corresponding width-48 wrap once. No callback invokes choice selection, animation, message-box display, audio cleanup, wedding scene, or marriage-state changes.

## Production-linked coverage
CTest exercises the real \`SpeakToLeader()\` proposal branch:
- Russian Modern ASK: O72 and O73 each publish once.
- Russian Modern decline: O72 runs; O73 does not run.
- Non-Russian legacy and Pirate Day legacy.
- O72-only injected UTF-8 failure.
- O73-only injected UTF-8 failure.

Fallback tests compare captured scene-event and animation traces, message-box counts, audio-release counts, and marriage/romance state with the successful baseline. The Python source contract checks independent chains, typed arguments, callback boundaries, branch order, and preservation of the wedding sequence.

## Validation
The focused CTest cases and Python source contract are wired into the normal Linux CI workflow. Local execution is unavailable in this environment; CI must pass before the change is considered validated.
