# 06 — Documentation: PRD, SDD, ADRs, and the report

Real teams write down **what** they are building (PRD), **how** it is built (SDD), and **why**
they chose one way over another (ADRs). The course report ("structure, design decisions —
especially pointers and memory — compile and use instructions, contributions") is just these
three, condensed. Writing them as you go means the report is nearly done by 16 Dec.

All docs live in `docs/` and change through PRs like code (`docs(sdd): …`).

| Doc | Answers | Who writes | When |
| --- | --- | --- | --- |
| `docs/PRD.md` | What does the program do, for whom, and how do we know each part is done? | leader drafts from the spec | Day 1, with the issues |
| `docs/SDD.md` | How is it structured? Files, struct, globals, memory lifecycle, CSV format, error handling | each module owner adds their section in their own PR | as modules merge |
| `docs/adr/NNNN-*.md` | Why did we choose X over Y? | whoever made the decision | when the decision is made |
| Report (PDF/DOCX) | The instructor's required report | issue 13 owner assembles | after milestone 1 |

## PRD (Product Requirements Document)

Template already in `docs/PRD.md`. Key rule: every module has **acceptance criteria** written as
observable behaviour (the same ones as the issue — link it). Keep the PRD about *what*, never
about C code.

## SDD (System Design Document)

Template in `docs/SDD.md`. The section the instructor cares most about is **§4 Memory
management**: show the life of `studentList` from `calloc` to `free`, every `realloc`, and what
happens when allocation fails. A small diagram helps:

```
start → loadRecords: calloc(n, sizeof(Student)) → studentList, recordCount = n
add    → tmp = realloc(studentList, (recordCount+1)*sizeof(Student)); check; studentList = tmp
delete → shift left; tmp = realloc(studentList, (recordCount-1)*sizeof(Student)); check
exit   → saveRecords → free(studentList); studentList = NULL
```

Rule for module owners: **your PR that implements a module also updates its SDD section.**
Reviewers check this.

## ADRs (Architecture Decision Records)

One short file per real decision, numbered, never renumbered. If a decision changes, write a new
ADR that *supersedes* the old one; don't rewrite history. Template: `docs/adr/_template.md`.

Good ADR candidates for this project (suggest these when the group hits them):

| # | Decision | Options to compare |
| --- | --- | --- |
| 0001 | Split modules into separate `.c` files | one file vs header + one file per module |
| 0002 | Sorting algorithm | selection sort vs bubble sort vs `qsort` with comparators |
| 0003 | When the CSV is written | write-through after every edit/add/delete vs only on Save and Exit (spec requires the CSV reflects edits) |
| 0004 | Missing `students.csv` at startup | exit with error vs start empty |
| 0005 | Reading user input | `scanf` with widths vs `fgets` + `sscanf`/`strtol` |
| 0006 | Report output target | separate print/save code vs one function writing to a `FILE *` |
| 0007 | Median without disturbing the list | copy ages to a temp array vs sort a copy of the records |

Write an ADR in the same PR that implements the decision, with `Status: Proposed`; switch to
`Accepted` when merged. Add it to `docs/adr/README.md`'s index.

## The final report (issue 13)

Assemble, don't rewrite:

1. **Program structure** ← SDD §2–3 (files and modules table).
2. **Design decisions, pointers & memory** ← SDD §4 + a one-paragraph summary of each ADR.
3. **Compilation and use** ← README "Build and run" + a short menu walkthrough.
4. **Contributions** ← from GitHub, so it is fair and verifiable:
   ```bash
   git shortlog -sn --no-merges                       # commits per person
   gh issue list --state closed --json number,title,assignees
   gh pr list --state merged --json number,title,author,reviews
   ```
   Table: member | issues owned | PRs merged | PRs reviewed | docs sections.

Export to PDF (e.g. VS Code "Markdown PDF" extension, or paste into Google Docs), name it as the
instructor wants, and include it in the zip (issue 14).
