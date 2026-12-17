# 05 — Pull requests and code reviews

## Before opening a PR (author checklist)

```bash
git switch main && git pull && git switch -         # get latest main, return to your branch
git merge main                                      # resolve conflicts now, not in review
gcc -Wall -Wextra -Isrc src/*.c M182_MP1_*.c -o mp1   # zero warnings
./mp1                                               # click through YOUR feature + one other
```

Then re-read the issue's acceptance criteria and check each one yourself.

## Opening it

```bash
git push
gh pr create --fill --assignee @me --reviewer <rotation-reviewer>
```

`gh pr create` (or the browser) loads `.github/pull_request_template.md`. Fill every section.
Open as **Draft** (`--draft`) if you want early feedback; mark ready with `gh pr ready`.

## Writing the PR description

| Section | What goes in it | Example |
| --- | --- | --- |
| **Title** | Conventional Commit style; becomes the squash-commit on main | `feat(delete): delete a record by ID and shrink the array` |
| **Closes** | `Closes #8` — auto-closes the issue on merge | |
| **What** | 1–3 bullets of behaviour, not code | "Asks for confirmation before deleting" |
| **How** | the design choice a reviewer should know | "Shifts with a for-loop instead of `memmove` so it's easy to read" |
| **Acceptance criteria** | copy from the issue, tick what is done, explain anything not | |
| **How to test** | exact steps + input a reviewer can type | "Choose 7, enter `2026-00003`, answer `y`, choose 2" |
| **Screenshots / output** | paste terminal output of the run | |
| **Notes for reviewer** | what you're unsure about | "Is `realloc(ptr, 0)` OK when deleting the last record?" |

**Bad:** "done sort pls check". **Good:** says what changed, why, how to verify, and links the issue.

## Reviewing (reviewer checklist)

Teach reviewers that the goal is *the code and the learning*, not judging the person.

1. **Check out and run it** — don't only read the diff:
   ```bash
   gh pr checkout <pr-number>
   gcc -Wall -Wextra -Isrc src/*.c M182_MP1_*.c -o mp1 && ./mp1
   ```
2. **Acceptance criteria:** test each one. Unticked or failing → request changes.
3. **The spec's must-haves for this module** (e.g. `realloc` via temp pointer, `fopen` checked,
   `strcmp` for search, `free` before exit).
4. **Edge cases:** 0 records, 1 record, first/last record, duplicate ID, letters where a number
   is expected, very long input.
5. **Readability:** names, a short comment where the logic is not obvious, no dead code.
6. **Scope:** does it change files outside its issue (especially `student.h`)? Ask why.

### Comment well

Use **Conventional Comments** prefixes so the author knows what is required:

| Prefix | Meaning | Example |
| --- | --- | --- |
| `issue:` | must fix before merge | `issue: if realloc fails here, studentList is lost — assign to a temp first.` |
| `suggestion:` | better way, optional | `suggestion: pull the column printing into a helper; sort could reuse it.` |
| `question:` | you don't understand | `question: why start the loop at 1?` |
| `nitpick:` | tiny style thing | `nitpick: extra blank line.` |
| `praise:` | something done well | `praise: nice handling of the Windows \r.` |

Be specific (line + reason + suggested direction), ask instead of command, and give at least one
`praise:`. Use GitHub's **suggestion** block for small fixes.

Finish with **Approve**, **Request changes** (any `issue:`), or **Comment** (questions only):

```bash
gh pr review <n> --approve --body "Tested all 6 criteria with the sample CSV. LGTM."
gh pr review <n> --request-changes --body "See the two issue: comments on realloc."
```

## After review (author)

- Reply to every comment: fix it (`Fixed in <sha>`) or explain why not. Resolve the thread.
- Push fixes as new commits (don't force-push); re-request review: `gh pr edit <n> --add-reviewer <name>`.
- Never merge your own PR without an approval, even if you technically can.

## Merging

- CI `build` green + ≥1 approval (2 for foundation issues).
- **Squash and merge**; make sure the squash title is a good Conventional Commit and the body
  keeps `Closes #N`.
- Delete the branch (auto if the setting is on). Everyone: `git switch main && git pull`.

## How you (Claude) help

- **Author:** review their diff against the issue's criteria *before* they open the PR, point out
  gaps as questions/hints, and help fill the template from their own explanation.
- **Reviewer:** help them build a test plan and phrase comments with the prefixes above. You may
  point out a bug you see, but let the human reviewer decide and write the comment.
- **Never** approve, merge, or post review comments on their behalf unless they explicitly ask.
