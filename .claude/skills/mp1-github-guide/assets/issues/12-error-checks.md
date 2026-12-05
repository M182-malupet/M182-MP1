## Context
Spec *2. Required Error and Input Handling* → Memory Check and File Check. A final sweep across every module.

## Acceptance criteria
- [ ] Every `malloc`, `calloc`, `realloc` result is checked; `NULL` → "Memory allocation failed!" and a graceful exit (memory freed, no crash).
- [ ] Every `realloc` assigns to a temporary pointer first.
- [ ] Every `fopen` result is checked; `NULL` → a file error that names the file.
- [ ] Every opened file is `fclose`d on every path.
- [ ] `free(studentList)` happens before every exit path, not only Save and Exit.
- [ ] Builds with `-Wall -Wextra` and zero warnings.
- [ ] (Optional, if someone has Linux/WSL/macOS) run with `valgrind` or `-fsanitize=address` and paste the clean result in the PR.

## Dependencies
After #{{2}} through #{{10}} are merged.
