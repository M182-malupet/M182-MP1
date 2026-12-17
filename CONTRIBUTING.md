# How we work

## The loop
1. Pick **your** issue: `gh issue list --assignee @me`. Read its acceptance criteria.
2. `git switch main && git pull && git switch -c feat/<issue#>-<short-name>`
3. Small commits, Conventional Commit messages: `feat(sort): sort records by GWA using selection sort`
4. `git push -u origin HEAD` → `gh pr create` → fill the template, `Closes #<issue#>`.
5. CI `build` must be green. One reviewer approves (two for foundation issues).
6. Squash and merge, delete the branch. Everyone: `git switch main && git pull`.

## Agreements
- Nobody pushes to `main` directly. Nobody merges their own PR without an approval.
- Never `git push --force` on a shared branch.
- `src/student.h` and the menu change only with the group's OK (comment on the issue first).
- The PR that implements a module also updates its section in `docs/SDD.md`.
- A design choice worth explaining gets an ADR in `docs/adr/`.
- Blocked? Add the `blocked` label and comment `Blocked by #N`. Say it in the group chat.
- Reviews within 24 hours. Comments use prefixes: `issue:` (must fix), `suggestion:`,
  `question:`, `nitpick:`, `praise:`.

## Review rotation
<!-- Fill in with GitHub usernames. Each PR is reviewed by the next person. -->
| Author | Reviews PRs from |
| --- | --- |
| @A | @B |
| @B | @C |
| @C | @D |
| @D | @E |
| @E | @F |
| @F | @A |

## Commit types
`feat` new behaviour · `fix` bug · `refactor` no behaviour change · `docs` · `test` · `build` CI/compiler · `chore` setup · `style` formatting
Scopes: `menu load display sort search edit add delete summary save validate csv ci prd sdd adr report`

## Need help?
Open Claude Code in this folder and ask — e.g. *"I'm starting my issue, what do I do?"*,
*"suggest a commit message"*, *"help me write my PR description"*, *"how do I review PR 12?"*.
