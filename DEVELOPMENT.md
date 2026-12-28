# PLYR 720 workbench development

## Verified workstation

The main Git checkout and integration worktree is `~/Developer/PairFree-Crusher-PLYR-Research-worktrees/codex`, on `agents/codex`. Claude and Copilot remain linked siblings and share the Codex checkout’s Git directory. The previous integration files and pre-move Git index are preserved under `.coordination/integration-move-m7ozq1un/` beside the worktrees. The original checkout pathname is retired. Worktrees share Git history. Uncommitted files remain local to each checkout.

| Dependency | Observed version or location |
| --- | --- |
| Host | Apple Silicon arm64, macOS 27.3 build 26C5056a |
| Xcode | 27.2 build 27B5038j, `/Applications/Xcode-beta.app/Contents/Developer` |
| SDK and compiler | macOS SDK 27.2, Swift 6.4.2 |
| Git and Python | 2.56.1 and 3.15.2 |
| Homebrew and Ghidra | 7.0.19 and 12.2 |
| Claude Code, Codex CLI and Copilot CLI | 2.1.334, 0.173.0 and 1.0.120-2 |
| tmux, ripgrep, jq, gh | 3.8, 15.2.0, 1.7.1-apple, 2.106.0 |
| Graphviz | `/opt/local/bin/dot`, used by the existing map generator, and Graphviz 12.2.1 on PATH |

`security find-identity -v -p codesigning` returned one Apple Development identity. The legacy `local.plyr.crusherble` bundle already has its own macOS privacy workflow. The workbench uses distinct signing identifiers and must obtain its own Bluetooth permission when macOS requests it. Verify signing in Keychain Access if the signing command reports a missing or inaccessible identity. Preserve the legacy identity and grants.

From the integration root:

```sh
./scripts/setup-workspace.sh
./scripts/setup-workspace.sh --create --baseline 88b2ce416f5a8cc99d218e6ee0dabb24e763ab99
./scripts/launch-workspace.sh --check
./scripts/launch-workspace.sh
```

The first command checks prerequisites, shared assets and worktree status. The explicit creation command reuses compatible worktrees and initializes the shared coordination directory. Creation of missing worktrees requires a reviewed, clean integration baseline. The launcher opens ordinary shells in three tmux windows, reuses them on repeat runs, and supports `--detach` for non-interactive setup.

| Window | Manual launch directory and command |
| --- | --- |
| Claude | `cd ../claude && claude` |
| Codex | `codex` |
| Copilot | `cd ../copilot && copilot` |

Run those commands from the integration root. Follow the agent's interactive sign-in prompts if needed. For Copilot use `copilot login` if it requests authentication, then inspect `/model` without submitting an AI prompt. The worker uses a separate local config directory to avoid inheriting saved permissions. If stored login is unavailable there, supply a supported `COPILOT_GITHUB_TOKEN` through your shell's secret management. Keep tokens out of task files, commands recorded in shell history, and logs. The versioned Claude Stop hook works in all worktrees. An existing integration-local copy of that hook may run alongside it.

## Handoff and integration

1. Assign an ID from `coordination/tasks/` and record the owner, reviewed commit, paths, exclusions, expected outputs, tests, and hardware permissions.
2. Check `git status --short --branch` in the assigned checkout. On a clean branch, use `git merge --ff-only REVIEWED_COMMIT` after reviewing the baseline. If the branch has diverged, inspect its commits before deciding how to integrate.
3. Review the worker's diff, evidence, and tests. Record the reviewed commit IDs and disposition in `coordination/results/`. Integrate reviewed edits explicitly. Never merge a worker branch automatically.
4. App and tooling changes can be reviewed independently of pending research. For research, assign one integrator. Re-read the full records, accept new evidence into STREAM first, reconcile line references, update the map and sync marker, then run:

```sh
python3 -I tools/firmware_map.py
python3 -I tools/firmware_map_graph.py
```

At bootstrap these produced 121 elements and 124 links, with zero unmapped endpoints. The generated view's bytes matched the existing files.

Tracked captures and source follow Git. Uncommitted captures and ignored firmware images and Ghidra repositories remain in the integration checkout. Use their actual integration paths for approved read-only inputs. The Master/Slave images are under `docs/research/crusher-plyr-720/bluetooth-query/current-firmware/`, the dongle image under `firmware/dongle/` relative to the same research root, and the Crusher project under `audio-route/crusher-dial/ghidra/`. Protect shared Ghidra projects with one writer, assigned in the task. Use a tracked fixture or a private exported result when a task needs concurrent analysis. Never move the originals or rely on a symlink to share a mutable project.

## Local state and hardware ownership

Shared state lives at `~/Developer/PairFree-Crusher-PLYR-Research-worktrees/.coordination` (mode 0700). It contains private Copilot configuration, run logs, the credit ledger, and lock files. The worker holds an exclusive kernel lock for the entire invocation. A lock releases when its owners exit. Keep lock files in place so all processes use the same inode. After an interruption inspect the run logs and check for a live owner before reconciling the ledger. If usage is known, record the actual total in that row while holding the budget lock. For example, from the integration root:

```sh
python3 -I scripts/workspace.py copilot-reconcile TASK-ID ACTUAL_CREDITS
```

Keep unknown costs reserved until reconciled, including interrupted calls. Raw logs and device backups stay local. A local lease is advisory. Manually coordinate the legacy agents, the installed `aux_guard`, and external tools, which may not share it. Inspect the legacy service with `tools/crusherble/aux_guard_agent.sh status`. For a separately authorized foreground hardware operation, hold the shared lease with `python3 -I scripts/workspace.py hardware-lease -- COMMAND ARGUMENTS` for its lifetime. A GUI launcher that exits immediately cannot hold a lease for a daemon. Use the workbench's helper lifecycle procedure for daemon ownership. Bootstrap needs no device connection or guard change.

## Copilot Pro budget

The 1,500-credit monthly allowance is shared across Copilot surfaces. Use the provisional 450 implementation, 300 review, 300 mechanical/tests, 150 debugging, and 300 reserve allocations. Confirm remaining credits and configure GitHub billing to stop additional paid usage before the first approved run. The worker cannot see external sessions or enforce an account-wide cap. Extended caps and reserve use need explicit approval. The installed CLI reports a minimum of 30 credits and a soft cap. A response and associated processing can exceed it.

MAI Code 2 Flash has published input/cached input/output rates of $0.05/$0.005/$0.25 per million tokens through May 17, 2027. GPT-6 Luna's default-tier rates are $0.10/$0.01/$0.50. The installed account's model catalog still has to confirm an eligible model and its exact CLI identifier. Record that check in the private `copilot-model.json` using keys `model`, `cliVersion` (the exact first line of `copilot --version`), `verifiedAt` (local YYYY-MM-DD), and `pricingURL`. Choose Flash if available and suitable, or explicitly approve another economical model. The worker rejects Auto and does not choose a substitute.

Use the JSON assignment template with exact tracked input ranges, a reviewed baseline and any permitted output paths. The worker supplies those excerpts as prompt text and requests a proposed patch or report. The coordinator applies reviewed edits and runs the task's listed validation commands. The delegate has no filesystem, shell, network tool, or hardware grants. Use:

```sh
./scripts/copilot-worker.sh TASK-ID --check
./scripts/copilot-worker.sh TASK-ID --approve --remaining 250 --period YYYY-MM-DD --billing-confirmed
```

Use real remaining credits and the current billing cycle start. Approve each invocation separately. Add `--cap N --approve-exception` only for an approved exception. Logs are private and each task ID is single-use. Unknown CLI usage remains reserved. No paid worker ran during bootstrap.

Sources: [CLI session limits](https://docs.github.com/en/copilot/how-tos/copilot-cli/use-copilot-cli/set-session-limit), [CLI command reference](https://docs.github.com/en/copilot/reference/copilot-cli-reference/cli-command-reference), [project instructions](https://docs.github.com/en/copilot/how-tos/copilot-cli/customize-copilot/add-custom-instructions), [model rates](https://docs.github.com/en/copilot/reference/copilot-billing/models-and-pricing), [availability](https://docs.github.com/en/copilot/reference/ai-models/supported-models).

## Context and evidence budgets

Use the [short handoff](coordination/tasks/HANDOFF.md) to start a fresh thread when switching between device research, the workbench, and workspace tooling. Keep the full intake prompt available by path. For a bounded task, start with the assigned files and exact evidence ranges. Read broadly when the assignment requires cross-subsystem integration or when the narrow evidence leaves a material gap.

Save verbose builds, verifier output, and capture processing locally. Run `scripts/report-command.sh -- COMMAND ARGUMENTS` to save the complete output privately and show at most 6,000 output bytes plus the log path and exit status. For Bluetooth analysis, filter by the test time and event type before returning a short excerpt. Preserve raw captures according to the research workflow.

Trusted local Codex sessions use medium reasoning by default. Override it for tasks that need deeper tracing or hardware safety review. Project hooks give a short reminder on startup and compaction and flag large shell or REA responses. These are advisory. They do not censor tool results, award usage credits, or cover every client and tool path. Review and trust the hook in the client if prompted.

Copilot assignments default to 80 lines per excerpt and 16 KiB for the complete prompt. An approved task that needs more context can use `--extended-input` with an `extendedInputReason` in its assignment, up to 400 lines per excerpt and 96,000 bytes total. Existing spending approval and credit safeguards still apply. Rejecting an oversized assignment happens before invoking Copilot.

Keep STREAM as the evidence ledger. Write one concise record for an accepted finding, correction, or meaningful negative result and link the capture and exact range. Keep repeated polls, retries, and routine setup in their local logs. Combine related observations from one test when they share evidence. Read the relevant entries for bounded work and use the complete record when the assignment calls for full research integration. Byte budgets limit payload size. They do not measure billed tokens.

## Private capture cleanup

The Codex worktree's December 3 cleanup archived the top-level Bluetooth logs, untracked mic-plug system logs, and old disassembly scratch files in the sibling worktree directory at `.coordination/codex-cleanup-lpgqk37_/`. The private manifest records original repository-relative paths and SHA-256 digests. To recover a file, verify its digest against the manifest and copy it to a private location. Short capture excerpts and structured firmware observations remain alongside the research. Review existing tracked capture history separately before publishing or sharing it.
