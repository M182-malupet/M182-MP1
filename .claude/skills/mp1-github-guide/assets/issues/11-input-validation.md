## Context
Spec *2. Required Error and Input Handling* → Input Validation.

## Acceptance criteria
- [ ] Helpers in `src/validate.c`, prototyped in `student.h`, e.g. `isUniqueID`, `readInt`, `readFloat`, `readString(buf, size)`.
- [ ] `studentID` must be unique before adding.
- [ ] Age must be an integer > 0; GWA a number from 1.00 to 5.00; letters/empty input re-prompt instead of looping forever or crashing.
- [ ] String inputs never overflow (`fgets` with buffer size, newline stripped, over-long input discarded/flushed).
- [ ] `sex` accepts only the values the group documents (e.g. `M`/`F`, either case).
- [ ] Add (#{{7}}) and Edit (#{{6}}) use these helpers.

## Dependencies
Depends on #{{1}}. Can be built in parallel with everything else.
