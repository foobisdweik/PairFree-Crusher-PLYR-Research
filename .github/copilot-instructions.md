# Copilot project instructions

Follow the root `AGENTS.md`.

## Responsibilities

- Perform bounded implementation tasks.
- Perform mechanical firmware research.
- Generate and execute tests.
- Independently review code and research.
- Leave complex firmware interpretation to the coordinating agent unless explicitly assigned.

## Credit conservation

- Search for relevant file sections before reading entire files.
- Restrict file access to the assigned task.
- Do not recursively analyze the repository.
- Do not repeat completed research.
- Do not launch additional AI agents without authorization.
- Do not increase the credit limit.
- Do not change the selected model.
- Stop when the acceptance criteria are satisfied.
- Start paid delegated work only through the project worker after explicit approval and a fresh credit check. Follow its task scope and report any blocked tool permission.

## Coordination

- Inspect Git status before making changes.
- Do not modify files assigned to another active agent.
- Use the automatic project context or run `python3 -I tools/memory.py resume "topic"` when tools are available. Keep historical Markdown frozen. The restricted worker uses only assigned excerpts and returns sourced proposals for integration.
- Return proposed firmware findings with supporting evidence.
- Do not independently merge branches.
- Return proposed edits for coordinator review when the worker supplies inputs in the prompt. The coordinator runs validation locally and records actual CLI usage when available.

## Hardware

- Do not perform hardware writes without explicit user authorization.
- Do not launch a competing Bluetooth session.
- Preserve every hardware safety rule in AGENTS.md.

## Completion

Report changed files, test results, findings, unresolved issues, and required follow-up actions. Keep the report concise.
