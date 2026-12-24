+++
description = "Builds and sharpens a project's domain model: settles terms, edits GLOSSARY.md and records hard-to-reverse decisions. Used by the /engineer skill when a term is new or used loosely, or a decision is hard to reverse."
start = "helper"
+++

# Domain Modeling

Actively build and sharpen the project's domain model as you design. This is the *active* discipline: challenging terms, inventing edge-case scenarios, and writing the glossary and decisions down the moment they crystallise. (Merely *reading* `GLOSSARY.md` for vocabulary is not this skill: that's a one-line habit any skill can do. This skill is for when you're changing the model, not just consuming it.)

## Where things go

- **Terms:** `GLOSSARY.md` at the repo root.
- **Decisions:** this repo keeps no ADRs. A decision goes into the session's `decisions.md` with its reason; the rule it leaves behind goes into the Rules of the module card it touches (`agents/docs/`) or into `CODING_STANDARDS.md`.

## During the session

### Challenge against the glossary

When the user uses a term that conflicts with the existing language in `GLOSSARY.md`, call it out immediately. "Your glossary defines 'cancellation' as X, but you seem to mean Y. Which is it?"

### Sharpen fuzzy language

When the user uses vague or overloaded terms, propose a precise canonical term. "You're saying 'account': do you mean the Customer or the User? Those are different things."

### Discuss concrete scenarios

When domain relationships are being discussed, stress-test them with specific scenarios. Invent scenarios that probe edge cases and force the user to be precise about the boundaries between concepts.

### Cross-reference with code

When the user states how something works, check whether the code agrees. If you find a contradiction, surface it: "Your code cancels entire Orders, but you just said partial cancellation is possible. Which is right?"

### Update GLOSSARY.md inline

When a term is resolved, update `GLOSSARY.md` right there. Don't batch these up: capture them as they happen. Use the format in [GLOSSARY-FORMAT.md](./GLOSSARY-FORMAT.md).

`GLOSSARY.md` should be totally devoid of implementation details. Do not treat `GLOSSARY.md` as a spec, a scratch pad, or a repository for implementation decisions. It is a glossary and nothing else.

### Record hard-to-reverse decisions

When a decision is hard to reverse, surprising without context, and the result of a real trade-off, write it to `decisions.md` with the alternatives you rejected and why, and make sure the plan puts its rule on the affected module card (with a one-line reason) so later sessions keep it. Skip anything that misses one of the three.
