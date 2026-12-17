# 03 — Issues, labels and milestones

## Why issues

An issue is a promise: *this piece of work exists, here is what "done" means, and this person
owns it.* Every branch and PR points to one. Teach students to read the issue's
**acceptance criteria** before writing code and to check them off before asking for review.

## Milestones

| Milestone | Due (PHT) | Contains |
| --- | --- | --- |
| **System Functionality and Menu** | 12 Dec 2026, 11:59 PM | skeleton + menu, the 9 required modules |
| **Hardening and Submission** | 16 Dec 2026, 11:59 PM | validation, error checks, report, zip |

The real deadline is **17 Dec 2026, 12:00 PM** with no late submissions — the milestone dates
leave buffer on purpose. Offer to adjust them if the group wants.

## Labels

| Label | Meaning |
| --- | --- |
| `type: feature` | new module / behaviour |
| `type: bug` | something broken |
| `type: docs` | PRD, SDD, ADR, report |
| `size: S` / `size: M` / `size: L` | rough effort, used to balance assignments |
| `foundation` | others depend on this; do it first |
| `blocked` | waiting on another issue (say which in a comment) |
| `help wanted` | owner wants a second pair of hands |

## The issue list

Bodies live in `assets/issues/` (each has a description, dependencies, and acceptance criteria).

| # | Title | Labels | Milestone |
| --- | --- | --- | --- |
| 01 | Project skeleton: Student struct, globals, and main menu loop | feature, M, foundation | Functionality |
| 02 | loadRecords: load students.csv at startup (calloc + strtok) | feature, L, foundation | Functionality |
| 03 | displayAllRecords: show every record | feature, S | Functionality |
| 04 | sortRecords: sort by lastName or GWA | feature, M | Functionality |
| 05 | searchRecord: find a student by ID | feature, S, foundation | Functionality |
| 06 | editRecord: edit a record by ID and update the CSV | feature, M | Functionality |
| 07 | addStudent: add from keyboard or additionalstudents.csv | feature, L | Functionality |
| 08 | deleteRecord: delete by ID and shrink with realloc | feature, M | Functionality |
| 09 | summarizeRecords: statistical overview | feature, L | Functionality |
| 10 | saveRecords: save to new file or append, then exit cleanly | feature, M, foundation | Functionality |
| 11 | Input validation helpers (unique ID, age, GWA, safe strings) | feature, M | Hardening |
| 12 | Memory and file error checks across all modules | bug, S | Hardening |
| 13 | Project report and documentation (PRD, SDD, ADRs, contributions) | docs, M | Hardening |
| 14 | Final submission: compile check and M182_MP1_<lastnames>.zip | docs, S | Hardening |

**Dependency order** (tell the group; it drives assignment):

```
01 skeleton ──► everything
02 load     ──► 03 display, 04 sort, 09 summary (they need data to show)
05 search   ──► 06 edit, 08 delete (both "locate record by ID")
10 save's writeRecordsToFile() ──► 06 edit, 07 add, 08 delete ("CSV should reflect the update")
                                   04 sort, 09 summary (optional "save output" prompt)
11 validate ──► 06 edit, 07 add (can start in parallel; wire in when merged)
```

So: **01 first (one person, ~1 day)**, then 02, 05, 10 early, then the rest in parallel.
Until a dependency is merged, the dependent person can still write their logic against the
prototype in `student.h` and test with a few hard-coded records.

## Creating them

### Fast path (recommended): the script

From the repo root, after `gh auth login`, with the student's OK:

```bash
bash .claude/skills/mp1-github-guide/scripts/setup-issues.sh
```

It creates the labels, both milestones, and all 14 issues; it skips anything that already
exists, so re-running is safe. Then show them `gh issue list` and the Issues tab.

### Teaching path: create one by hand first

Have the leader create issue 01 in the browser (Issues → New issue → "Module task" template)
so they see the form, then run the script for the rest.

```bash
gh issue create --title "..." --body-file path/to/body.md \
  --label "type: feature" --label "size: M" --milestone "System Functionality and Menu"
```

## Writing a good issue (for anything new they add later)

- **Title:** what, not how. `deleteRecord: delete by ID and shrink with realloc`.
- **Context:** one or two lines, and the spec section it comes from.
- **Acceptance criteria:** a checklist of *observable* behaviour someone else can verify
  without reading the code. Each item is true/false. Use "Given / When / Then" when it helps:
  > Given an ID that does not exist, when I choose Delete, then I see "Student not found."
  > and the record count does not change.
- **Out of scope:** what this issue does *not* do (prevents scope creep).
- **Dependencies:** `Depends on #5`.

Bugs found during review or testing become new issues with label `type: bug`, steps to
reproduce, expected vs actual.
