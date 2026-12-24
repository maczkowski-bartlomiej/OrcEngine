+++
description = "Review the changes since a fixed point (commit, branch, tag, or merge-base) along two axes: Standards (does the code follow this repo's documented coding standards?) and Spec (does the code match what the originating issue/spec asked for?). Runs both reviews in parallel sub-agents and reports them side by side. Use when the user wants to review a branch, a PR, work-in-progress changes, or asks to \"review since X\"."
start = "any"
+++

Two-axis review of the diff between `HEAD` and a fixed point the user supplies:

- **Standards**: does the code conform to this repo's documented coding standards?
- **Spec**: does the code faithfully implement the originating issue / spec?

Both axes run as **parallel sub-agents** so they don't pollute each other's context, then this skill aggregates their findings.

Each sub-agent writes its report to a file, so the reports survive a summarised context and can be re-read cheaply. The caller may name the two paths (the Orchestrator passes `agents/sessions/<slug>/review-standards.md` and `review-spec.md`); otherwise use `agents/scratch/review-standards.md` and `agents/scratch/review-spec.md`.

Run every `ai.py` command below from the root of the checkout.

## Process

### 1. Pin the fixed point

Whatever the user said is the fixed point (a commit SHA, branch name, tag, `main`, `HEAD~5`, etc.). If they didn't specify one, ask for it.

The diff command is `uv run --no-project scripts/ai/ai.py review-diff --base <fixed-point>`: the stat, then the diff against the merge-base, with generated files and the workflow's own files (sessions, archive, backlog, generated prompts) only in the stat. Also note the list of commits via `git log <fixed-point>..HEAD --oneline`.

Run the preflight once here, before going further: the diff command with `--stat-only` added (`uv run --no-project scripts/ai/ai.py review-diff --base <fixed-point> --stat-only`), which prints only the stat. Its `[AI-REVIEW-DIFF FAIL]` line reports a bad ref or an empty diff, which should fail here, not inside two parallel sub-agents. The sub-agents run the full diff command (without `--stat-only`) themselves; do not read the diff in this context.

### 2. Identify the spec source

Look for the originating spec, in this order:

1. A path the user or the Orchestrator passed as an argument.
2. `agents/sessions/<branch name>/spec.md`, when it exists.
3. If nothing is found, ask the user where the spec is. If they say there isn't one, the **Spec** sub-agent is skipped and its section reports "no spec available".

### 3. Identify the standards sources

The sources are `CODING_STANDARDS.md`, `agents/project.md`, the module cards in `agents/docs/` the diff touches, `GLOSSARY.md`, and any other file in the repo that documents how code should be written (such as `CONTRIBUTING.md`): search for those.

On top of whatever the repo documents, the Standards axis always carries the **smell baseline** below: a fixed set of Fowler code smells (_Refactoring_, ch.3) that applies even when a repo documents nothing. Three rules bind it:

- **The repo overrides.** A documented repo standard always wins; where it endorses something the baseline would flag, suppress the smell.
- **Always a judgement call.** Each smell is a labelled heuristic ("possible Feature Envy"), never a hard violation. Like any standard here, skip anything tooling already enforces.
- **Only with a payoff.** Report a smell only when you can name what it costs: a likely bug, or a specific change that gets easier once it is fixed. Without one, leave it out.

Each smell reads *what it is* → *how to fix*; match it against the diff:

- **Mysterious Name**: a function, variable, or type whose name doesn't reveal what it does or holds. → rename it; if no honest name comes, the design's murky.
- **Duplicated Code**: the same logic shape appears in more than one hunk or file in the change. → extract the shared shape, call it from both. Two short copies that agree are fine ("Small duplication over abstraction" in `CODING_STANDARDS.md`): report only copies that have drifted, must change together, or number three or more.
- **Feature Envy**: a method that reaches into another object's data more than its own. → move the method onto the data it envies.
- **Data Clumps**: the same few fields or params keep travelling together (a type wanting to be born). → bundle them into one type, pass that.
- **Primitive Obsession**: a primitive or string standing in for a domain concept that deserves its own type. → give the concept its own small type.
- **Repeated Switches**: the same `switch`/`if`-cascade on the same type recurs across the change. → replace with polymorphism, or one map both sites share.
- **Shotgun Surgery**: one logical change forces scattered edits across many files in the diff. → gather what changes together into one module.
- **Divergent Change**: one file or module is edited for several unrelated reasons. → split so each module changes for one reason.
- **Speculative Generality**: abstraction, parameters, or hooks added for needs the spec doesn't have. → delete it; inline back until a real need shows.
- **Message Chains**: long `a.b().c().d()` navigation the caller shouldn't depend on. → hide the walk behind one method on the first object.
- **Middle Man**: a class or function that mostly just delegates onward. → cut it, call the real target direct.
- **Refused Bequest**: a subclass or implementer that ignores or overrides most of what it inherits. → drop the inheritance, use composition.

### 4. Spawn both sub-agents in parallel

Issue both sub-agent calls together, in the foreground:

- **Standards**: {{spawn reviewer-standards}}.
- **Spec**: {{spawn reviewer-spec}}.

<!-- only claude -->
If the session does not know these agents (it started before their files existed), use `general-purpose`.
<!-- end -->
<!-- only antigravity -->
If the session does not know these agents (it started before their files existed), use `TypeName: "self"`.
<!-- end -->
Give each its report path; it writes the report there and replies with only the path. When both have replied, read the two files.

**Standards sub-agent prompt** should include:

- The diff command from step 1 (without `--stat-only`) and the commit list.
- The list of standards sources from step 3, **plus the smell baseline from step 3 with its three rules** pasted in full (the sub-agent has no other access to it).
- This brief, pasted in full:

  ```markdown
  Cover the whole diff against `CODING_STANDARDS.md`, `agents/project.md`, the module cards in `agents/docs/` the diff touches, `GLOSSARY.md` and the other sources listed, plus the smell baseline. Run `uv run --no-project scripts/ai/ai.py backlog` once for the titles of the issues that are already known.

  Leave out a smell without a real cost: it is saved nowhere, so do not mention it, not even as a remark. A documented repo standard overrides the baseline. Skip anything tooling enforces. Under 400 words.

  Sort the report into these three sections, in this order. Number the findings through the whole report, one finding per number, each with its file and line. An empty section says `None.`

  ## Must fix

  A violation of a documented rule. Cite the rule (file and rule). A baseline smell never belongs here.

  ## Fix now

  A smell with a named cost, in this session's own code (the code this diff adds or changes), whose fix changes no behaviour and needs no decision. Name the smell, quote the hunk and state the cost. A test body clearly longer than "Small tests" in `CODING_STANDARDS.md` allows (builder excluded) is a judgement call and belongs here too.

  ## Backlog

  A problem that needs a human decision or reaches beyond this session's code. Give a title that states the problem in one sentence, its type (`design`, `bug` or `idea`), the modules, the symbol next to the file and line, its cost, and the open question for the human. Leave out a problem that is already in the backlog, or that a rule or a card declares deliberate.
  ```

**Spec sub-agent prompt** should include:

- The diff command from step 1 (without `--stat-only`) and the commit list.
- The path or fetched contents of the spec.
- The brief: "Report: (a) requirements the spec asked for that are missing or partial; (b) behaviour in the diff that wasn't asked for (scope creep); (c) requirements that look implemented but where the implementation looks wrong; (d) concrete examples in the spec (a code, a count, a file) that describe runtime behaviour and have no test at a public seam; do not ask for tests that only scan docs, scripts or source text for words or paths. Quote the spec line for each finding. Under 400 words."

If the spec is missing, skip the Spec sub-agent and note this in the final report.

### 5. Aggregate

Present the two reports under the titles **Standards** and **Spec**, verbatim or lightly cleaned; the three sections of the Standards report keep their headings. Do **not** merge or rerank findings, because the two axes are deliberately separate (see _Why two axes_).

End with a one-line summary: total findings per axis, and the worst issue _within each axis_ (if any). Don't pick a single winner across axes: that's the reranking the separation exists to prevent.

### 6. Backlog items, only when the human started the review

Skip this step when `/orchestrate` runs the review: the Orchestrator writes the backlog files itself.

After the summary, show the items of the `## Backlog` section as a numbered list and ask the human which of them to keep. Write a file in `agents/backlog/` only for those they pick, one per item, in the shape of `agents/backlog/README.md`; without a session, `Found:` names the branch instead. The others are saved nowhere.

## Why two axes

A change can pass one axis and fail the other:

- Code that follows every standard but implements the wrong thing → **Standards pass, Spec fail.**
- Code that does exactly what the issue asked but breaks the project's conventions → **Spec pass, Standards fail.**

Reporting them separately stops one axis from masking the other.
