# 02 — Branching and commits

## The branch rule

`main` always compiles and only changes through merged PRs. Every issue gets its own branch.

**Name:** `<type>/<issue-number>-<short-kebab-name>`

| Example | When |
| --- | --- |
| `feat/4-sort-records` | a new module / feature |
| `fix/17-delete-off-by-one` | a bug |
| `docs/13-sdd-memory-section` | documentation only |
| `chore/1-project-skeleton` | setup, build, CI |

The issue number in the name links work to its issue and tells reviewers what to check.

## Starting work on an issue (every time)

```bash
git switch main
git pull                                  # get everyone's merged work first
git switch -c feat/4-sort-records         # -c = create and switch
```

Explain: branching from an *up-to-date* main is the #1 way to avoid conflicts later.

## The commit loop

```bash
git status                 # what changed?
git diff                   # read your own changes before anyone else does
git add src/sort.c         # stage specific files (avoid `git add .` until you know why)
git diff --staged          # exactly what will be committed
git commit                 # message: see below
git push -u origin HEAD    # first push of the branch; afterwards just `git push`
```

Commit **small and often**: one logical step per commit ("selection sort by GWA works",
"add sort-by-lastName option"), not one giant commit at the end. Small commits are easier
to review, to undo, and they show each member's contribution for the report.

## Commit messages — Conventional Commits

```
<type>(<scope>): <summary in imperative mood, ≤ 72 chars, no period>

<optional body: WHY this change, what alternatives, anything surprising.
Wrap at ~72 chars.>

<optional footer: Refs #4>
```

**Types**

| type | use for |
| --- | --- |
| `feat` | new behaviour the user can see (a module, a menu option) |
| `fix` | a bug fix |
| `refactor` | restructuring with no behaviour change |
| `docs` | README, PRD, SDD, ADR, report, comments only |
| `test` | test data / test scripts |
| `build` | compiler flags, CI workflow |
| `chore` | everything else (gitignore, folder setup) |
| `style` | formatting only |

**Scopes** for this project: `menu`, `load`, `display`, `sort`, `search`, `edit`, `add`,
`delete`, `summary`, `save`, `validate`, `csv`, `ci`, `prd`, `sdd`, `adr`, `report`.

**Good vs bad**

| ❌ Bad | ✅ Good | Why |
| --- | --- | --- |
| `update` | `feat(sort): sort records by GWA using selection sort` | says what and where |
| `fixed bug` | `fix(delete): shrink array with realloc after shifting records` | names the bug |
| `final na talaga` | `fix(load): skip CSV header line before tokenizing` | describes the change, not the mood |
| `added stuff to sort.c and fixed load` | two commits, one per change | one idea per commit |
| `feat(add): Added keyboard input.` | `feat(add): read a new student from the keyboard` | imperative, no period |

Imperative mood test: the summary should complete the sentence
*"If applied, this commit will ___."*

### How you (Claude) help with a message

1. Run `git diff --staged` (if nothing is staged, tell them to `git add` first).
2. If the diff mixes two unrelated changes, suggest splitting with `git add -p` or by file.
3. Propose **one** message in the format above, plus one line on why the type/scope fit.
4. Let the student run `git commit -m "…"` (or `git commit` to open the editor for a body).
   Do not commit for them.

## Keeping your branch up to date

If main moved while you worked (someone merged):

```bash
git switch main && git pull
git switch feat/4-sort-records
git merge main             # bring their work into your branch
```

Use merge, not rebase, in this project: it never rewrites shared history, which is safer
for beginners. Never `git push --force` to a shared branch.

## Merge conflicts

They are normal; they mean two people edited the same lines. Teach:

1. `git status` lists "both modified" files.
2. Open the file; find `<<<<<<<`, `=======`, `>>>>>>>`. Top = yours, bottom = theirs.
3. Decide what the code should be (often both pieces), delete the markers.
4. Compile to check: `gcc -Wall -Wextra -Isrc src/*.c M182_MP1_*.c -o mp1`
5. `git add <file>` then `git commit` (git pre-fills a merge message; keep it).

If the conflict is in `src/student.h` or the menu, talk to the file's owner first.

## Oops recovery (show, don't panic)

| Problem | Fix |
| --- | --- |
| Committed to main by accident (not pushed) | `git switch -c feat/N-name` then `git switch main && git reset --hard origin/main` — explain before running; it's destructive on main only |
| Typo in last message (not pushed) | `git commit --amend` |
| Want to undo a pushed commit | `git revert <sha>` (makes a new commit that undoes it) |
| Lost in the middle of something | `git status` — it usually tells you the next command |

Always explain what a destructive command will throw away before the student runs it.
