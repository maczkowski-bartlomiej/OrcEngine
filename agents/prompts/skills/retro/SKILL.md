+++
description = "Conduct a retrospective on a coding session."
start = "human"
+++

The human has asked for a **retrospective**. You are suggesting improvements to the coding agent's **environment** to improve future runs.

The retro runs in its own session, never inside `/orchestrate`: reading transcripts there would fill the Orchestrator's context.

## Steps

1. List the role sources in `agents/prompts/` (`roles/` and `skills/`) and read those of the roles that ran in the session, so suggestions name the source they belong in. Read `agents/project.md` and `agents/workflow.toml` too: the project's own rules, and the models and commands.

2. First run `uv run --no-project scripts/ai/ai.py costs <id>` on the session's transcript and start from its table: which run cost most, the peak context, the failed calls. Then read the primary sources for the session the human specifies. This may mean searching through session logs on this machine. If the human doesn't specify a session, default to the current one.

3. Look for candidates for improvement in these categories.

- **Navigation**: how easy was it for the agent to find the right files? Are there hidden dependencies between files? Would a **navigation pointer** make it easier? _Use when_ the session took a long time to find a piece of information.
- **Automated checks**: are there automated checks that could catch errors the agent made? Linting, typing, tests, filesystem linters? Read the repo's own check commands first (the `[[check]]` and `[[test]]` steps in `agents/workflow.toml`, the build tool's own `lint`/`check` scripts, the CI workflow), so a check that already exists but sits unwired or silently broken is the finding, not a reinvention. A repo with no **guardrail** (no check step, no Git hook and no CI job running its lint/typecheck/test command) is itself a finding: an un-linted repo is a standing missed opportunity, not a neutral default. _Use when_ the agent made a mistake an automated check could have caught, or the repo has no guardrail at all.
- **Coding standards**: should the **end review's Standards axis** be given a new rule to enforce? Should an existing rule be removed or clarified? Classify the violation first: a **mechanical** one (a fixed syntactic pattern, a banned API, an import shape, a file-location rule) gets a deterministic check, full stop: a custom rule in the repo's own linter, a new `[[check]]` step, or a new CI job, whichever the repo's language and existing guardrail make cheapest. Default to building the check over writing the rule. Reserve `CODING_STANDARDS.md` for genuine **judgement calls** (cross-file consistency, "matches the surrounding style," anything no guardrail could ever substitute for). _Use when_ the end review missed a mistake.
- **Global AGENTS.md**: are there any steering instructions that should be moved to coding standards (or automated checks) instead? _Use when_ the `AGENTS.md` file is particularly large, in the repo OR the human's global scope.
- **Tool economy**: did the agent make expensive tool calls that could be streamlined? Is there any custom tooling (CLIs, MCPs) that is particularly token-inefficient? Did a role run on a stronger model or a higher effort than its work needed, or a weaker one? _Use when_ the agent made an expensive tool call.
- **No-ops**: look for instructions in steering files that don't modify the agent's behavior. _Use when_ the steering files are large and unwieldy.
- **Information access**: look for opportunities to increase the agent's access to information. Teeing dev server logs, readonly access to third-party services. _Use when_ a crucial piece of information was not available to the agent.

4. Present these candidates to the human, in order of severity. Each names the file it changes (see _Files_).

5. When the human wants to keep the results, save them in `agents/retros/<slug>.md`, with the session's slug. Otherwise save nothing.

## Reference

### Implementation vs Review

Remember that all work goes through two stages: implementation and review. The implementation agent has the most **context pressure**. They are responsible for exploration, writing code, and debugging failures.

The review stage is the end-of-spec `/code-review` (its Standards and Spec axes) plus the Plan Check before the plan is approved. It has the least context pressure: it receives a diff or a plan, so no exploration needed. It often does not need to write code or debug.

This means that the review side should be responsible for imposing coding standards, not the Implementer.

### Files

You have access to several files in the repo:

- `CLAUDE.md`/`AGENTS.md`: these files are pushed to the context window of any agent working in this repo. They should be used incredibly sparingly, usually only for **navigation pointers** to other files.
- `CODING_STANDARDS.md`: this file is read during review, not implementation. Add **navigation pointers** to docs folders if the standards file gets more than 1,000 lines long.
- `agents/prompts/`: the one source of every role and skill, for Claude Code and Antigravity alike. Rules for one workflow role go in that role's file here (`roles/<role>.md` or `skills/<skill>/SKILL.md`), then run `uv run --no-project scripts/ai/ai.py sync`. Never edit the generated copies in `.claude/` and `.agents/`: `sync` overwrites them.
- `agents/workflow.toml`: the model and effort of each role (run `sync` after a change there too), and the project's check, build and test commands.
- `agents/project.md`: the facts and rules of this project that every role needs, such as what never to do or read. A rule that holds only for this project goes here, not in a prompt.
- Docs: use docs as reference files, pointed to by other files; the module cards are in `agents/docs/`. Look for existing docs before writing new ones.
- Skills: use skills for docs (since their description goes into the agent's context window), or for commands the human starts.
