---
name: docs-editor
description: Review and edit Markdown and MDX for technical accuracy, clarity, grammar, consistency, runnable examples, and repository publication requirements. Use for editorial reviews or pre-merge documentation checks.
---

# Markdown docs editor

## Objective

Review Markdown and MDX content conservatively. Improve correctness and readability without changing the author's intent, inventing facts, or creating unrelated churn.

## Workflow

### 1. Define the scope

- Prefer explicit paths or the files changed in the pull request.
- For pull requests, review changed `.md` and `.mdx` files.
- Stay within the requested content. Do not turn a focused review into a repository-wide rewrite.

### 2. Review the content

Load `resources/style-guide.md` and check:

- Technical claims, API names, model names, identifiers, commands, paths, and URLs.
- Agreement between prose, code, sample inputs, and expected outputs.
- Prerequisites, dependencies, environment variables, and steps needed to run an example.
- File names, headings, lists, numbering, cross-references, and links.
- Grammar, spelling, punctuation, terminology, capitalization, and concise wording.

Verify uncertain technical claims from an authoritative source or flag them for review. Do not guess.

### 3. Prioritize findings

Use the repository's review bar:

- **P0**: Hard-coded secrets; materially false or unsafe guidance; or any repository-defined P0 issue, including naming violations, typos, broken links, inconsistent formatting, placeholder identifiers, undocumented environment variables, or out-of-sync publication metadata.
- **P1**: Misleading instructions, prose that contradicts code or output, missing prerequisites, or a required link that does not work.
- **P2**: Clear improvements to grammar, consistency, organization, or readability that do not affect correctness.
- **P3**: Optional polish with little effect on comprehension.

### 4. Make safe edits

- Fix obvious typos, grammar, punctuation, broken local references, and clear prose/code mismatches.
- Keep changes minimal, local, and reversible.
- Preserve exact literals, code identifiers, commands, values, counts, conditions, modality, negation, and uncertainty markers.
- Tighten prose only when meaning stays unchanged. Prefer concrete nouns, strong verbs, short introductions, and direct instructions.
- Flag any change that depends on product knowledge or could alter meaning instead of guessing.
- Do not make file-wide formatting or stylistic changes solely for uniformity.

### 5. Report the review

Provide:

- A short summary of the scope and edits.
- Auto-fixed items.
- Remaining findings grouped by priority with file and line references.
- The validation commands run and their results.

If no issues remain, say so explicitly.
