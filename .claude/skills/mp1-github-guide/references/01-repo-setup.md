# 01 — Repository setup

Two paths: **A. Group leader** creates the repo once. **B. Every other member** clones it.
Do one numbered step at a time and check the result before the next.

## Prerequisites (everyone)

Check each; install only what is missing.

| Tool | Check | Install |
| --- | --- | --- |
| Git | `git --version` | https://git-scm.com (Windows: Git for Windows, includes Git Bash) |
| GitHub CLI | `gh --version` | https://cli.github.com — Windows: `winget install GitHub.cli`; macOS: `brew install gh` |
| C compiler | `gcc --version` | Windows: MSYS2/MinGW-w64 or the gcc bundled with Code::Blocks/Dev-C++; macOS: `xcode-select --install` |

One-time git identity (use the **same email as your GitHub account**, or your commits will
not be linked to your profile and won't count in the Contributors graph):

```bash
git config --global user.name  "Juan Dela Cruz"
git config --global user.email "you@example.com"
git config --global init.defaultBranch main
git config --global pull.rebase false     # pull = merge; simplest for beginners
gh auth login                             # GitHub.com → HTTPS → login with browser
```

Explain: `user.email` is what GitHub uses to credit commits to you. The report's
"contributions" section will come from this history, so it matters.

## A. Group leader: create the repo (once)

1. **Create a private repo** (private keeps other groups from copying your code):
   ```bash
   gh repo create M182-MP1-<groupname> --private --clone --add-readme
   cd M182-MP1-<groupname>
   ```
2. **Copy the kit's `repo-files/` contents into the repo root** (the master prompt does this).
   Result should be:
   ```
   .claude/skills/mp1-github-guide/   ← this guide (every member gets it on clone)
   .github/ISSUE_TEMPLATE/  .github/pull_request_template.md  .github/workflows/build.yml
   docs/PRD.md  docs/SDD.md  docs/adr/
   data/            ← put students.csv and additionalstudents.csv here
   src/             ← module .c files go here
   CLAUDE.md  CONTRIBUTING.md  .gitignore  README.md
   ```
3. **Add the course CSV files** the instructor gave you to `data/`.
4. **First commit straight to main** (the only time anyone commits to main directly):
   ```bash
   git add .
   git status                       # read the list: no .exe, no personal files
   git commit -m "chore: initialize repository with team workflow and docs scaffold"
   git push
   ```
5. **Invite teammates** (they must accept the email/notification invite):
   ```bash
   gh api -X PUT repos/{owner}/{repo}/collaborators/<their-github-username> -f permission=push
   ```
   Or: repo → Settings → Collaborators → Add people.
6. **Protect `main`** so nobody pushes to it by accident:
   - Settings → Rules → Rulesets → New branch ruleset → target `main` →
     ✅ Restrict deletions, ✅ Block force pushes, ✅ Require a pull request before merging
     (1 approval), ✅ Require status checks to pass → add `build`.
   - **Limit:** on a *private* repo this needs GitHub Pro. Students get Pro free via the
     **GitHub Student Developer Pack** (https://education.github.com/pack) — the leader should
     apply with their UP email. If not available yet, make it a team rule in `CONTRIBUTING.md`
     and keep going; don't block on it.
7. **Settings → General → Pull Requests:** allow **squash merging** only, and tick
   "Automatically delete head branches". Explain: one tidy commit per issue on `main`.
8. **Create labels, milestones and issues** → `03-issues-and-milestones.md`.
9. **Assign issues** → `04-team-assignment.md`.

## B. Members: join the repo

1. Accept the invite (GitHub notification or email).
2. Clone and enter:
   ```bash
   gh repo clone <leader>/M182-MP1-<groupname>
   cd M182-MP1-<groupname>
   ```
3. Open Claude Code in that folder. This guide loads automatically from `.claude/skills/`.
4. Check you can build what is on main:
   ```bash
   gcc -Wall -Wextra -Isrc src/*.c M182_MP1_*.c -o mp1
   ```
   (Before the skeleton issue is merged there may be nothing to build yet — that's fine.)
5. See your work: `gh issue list --assignee @me`.
6. Start your first issue → `02-branching-and-commits.md`.

## Repo layout (why it is split into files)

Six people editing one giant `.c` file means constant merge conflicts. So:

- `src/student.h` — the `Student` struct, `extern Student *studentList; extern int recordCount;`,
  and every module's prototype. Owned by the skeleton issue; changes to it need the group's OK.
- `src/<module>.c` — one file per module (`load.c`, `display.c`, `sort.c`, `search.c`, `edit.c`,
  `add.c`, `delete.c`, `summary.c`, `save.c`, `validate.c`). Each person mostly touches their own.
- `M182_MP1_<lastnames>.c` — `main()`, the menu loop, and the definitions of the two globals.

The spec allows multiple `.c`/`.h` files; the main working file carries the required name.
Record this choice as ADR-0001 (`06-documentation.md`).
