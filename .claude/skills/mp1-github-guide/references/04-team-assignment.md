# 04 — Who takes what

The goal is a split that is **fair** (similar total effort), **unblocked** (foundation work
first), and **reviewable** (everyone reviews someone else's code). You facilitate; the group
decides. Never assign people without the group agreeing.

## Step 1 — Ask the group (one message, wait for answers)

1. Each member's name and **GitHub username** (needed to assign).
2. Comfort with C so far: 1 (just starting) – 3 (comfortable with pointers/files).
3. Anything they *want* to own (e.g. "I like the math part" → summary).
4. Days they are not available before 16 Dec.
5. Who is the leader / repo owner (usually the one running setup).

## Step 2 — Weigh the work

| Issue | Size | Points | Note |
| --- | --- | --- | --- |
| 01 Skeleton + menu | M | 2 | **Do first**, best by the leader; merge within ~1 day |
| 02 loadRecords | L | 3 | foundation; file + `calloc` + `strtok` |
| 03 displayAllRecords | S | 1 | good first issue for a level-1 member |
| 04 sortRecords | M | 2 | |
| 05 searchRecord | S | 1 | foundation for edit/delete; merge early |
| 06 editRecord | M | 2 | |
| 07 addStudent | L | 3 | `realloc`, two input modes, validation |
| 08 deleteRecord | M | 2 | `realloc` shrink, edge cases |
| 09 summarizeRecords | L | 3 | mean/median/mode, honors |
| 10 saveRecords (+ shared writer) | M | 2 | foundation writer; merge early |
| 11 Input validation | M | 2 | |
| 12 Error-check sweep | S | 1 | |
| 13 Report + docs | M | 2 | everyone contributes their section; one person edits |
| 14 Final submission | S | 1 | |

Total ≈ 27 points → about **4–5 points each** for 6 people, **5–6** for 5.

## Step 3 — Propose a split

Pair a small issue with a large one, keep dependent issues near their dependency's owner when
sensible, and give level-1 members an S issue plus something mid-sized with a buddy reviewer.
A starting point for **6 members** (adjust to answers):

| Member | Issues | Points | Why |
| --- | --- | --- | --- |
| A (leader) | 01 Skeleton, 14 Submission, 12 Error sweep | 4 | owns structure; knows the whole codebase at the end |
| B | 02 loadRecords, 03 display | 4 | display is how you test load |
| C | 05 search, 06 edit, 13 report editor | 5 | edit reuses search; report is assembled from everyone's sections |
| D | 10 save + writer, 08 delete | 4 | delete needs the writer |
| E | 07 addStudent, 11 validation | 5 | add is the main user of validation |
| F | 09 summary, 04 sort | 5 | both are "analyze the list" features |

For **5 members**, drop F: 04 sort goes to B, 09 summary to D, and 08 delete moves from D to A (A 6, B 6, C 5, D 5, E 5 points).

Show the proposal as a table, explain the reasoning in 2–3 lines, and ask for changes.

## Step 4 — Assign on GitHub (after the group agrees)

Show the command, then run it with their OK (assigning is low-risk and reversible):

```bash
gh issue edit <number> --add-assignee <github-username>
```

Then everyone runs `gh issue list --assignee @me` to see their list.

## Step 5 — Review rotation

Each PR needs one approval from someone **other than the author**. Use a fixed rotation so no
one reviews only their friend and everyone sees code from another part of the system:

```
A → reviews B   B → reviews C   C → reviews D   D → reviews E   E → reviews F   F → reviews A
```

Put the rotation in `CONTRIBUTING.md`. For foundation issues (01, 02, 05, 10) add a second
reviewer, because everyone depends on them.

## Step 6 — Keep it moving

- Short daily check-in (chat is fine): *what I merged, what I'm doing, what blocks me.*
- When blocked: add the `blocked` label and comment `Blocked by #N` on the issue.
- Re-balance if someone is overloaded: unassign/reassign on GitHub so the record stays true —
  the report's contribution section is built from it.
