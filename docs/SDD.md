# System Design Document — Student Records Management System (MP1)

> **Companion docs** · What & why: [`PRD.md`](PRD.md) · Decisions: [`adr/`](adr/README.md)

This document explains **how** the program is built. Rationale for individual choices lives in
the ADRs. **Rule:** the PR that implements a module also fills in that module's section here.

## 1. Purpose and scope
<!-- One paragraph. -->

## 2. Structure

```
M182_MP1_<lastnames>.c   main(), menu loop, definitions of studentList and recordCount
src/student.h            Student typedef, extern globals, all prototypes
src/load.c               loadRecords
src/display.c            displayAllRecords
src/sort.c               sortRecords
src/search.c             searchRecord + findStudentIndex helper
src/edit.c               editRecord
src/add.c                addStudent
src/delete.c             deleteRecord
src/summary.c            summarizeRecords
src/save.c               saveRecords + writeRecordsToFile helper
src/validate.c           input validation helpers
data/students.csv        initial records
data/additionalstudents.csv
```

Why split into files: [ADR-0001](adr/0001-split-modules-into-files.md).

### 2.1 Call flow

```
main → loadRecords → loop { show menu → read choice → call module } → saveRecords → exit
editRecord / deleteRecord → findStudentIndex (search.c)
editRecord / addStudent / deleteRecord → writeRecordsToFile (save.c)
```

## 3. Data structures

```c
typedef struct {
    char studentID[10];
    char lastName[50];
    char firstName[50];
    char sex;
    int age;
    char course[20];
    float GWA;
} Student;

extern Student *studentList;   /* defined in M182_MP1_<lastnames>.c */
extern int recordCount;
```

<!-- Note any limits, e.g. studentID[10] holds 9 characters + '\0': "2026-00123" is 10 characters —
     decide and document how the group handles that (see open question in PRD §7). -->

## 4. Memory management  ← the instructor reads this closely

| Moment | Call | Size | On failure |
| --- | --- | --- | --- |
| Startup | `calloc(n, sizeof(Student))` | n = rows in CSV | "Memory allocation failed!" → exit |
| Add | `tmp = realloc(studentList, (recordCount + k) * sizeof(Student))` | | old block kept; free; exit |
| Delete | shift left, then `tmp = realloc(studentList, (recordCount - 1) * sizeof(Student))` | | |
| Exit | `free(studentList); studentList = NULL;` | | |

<!-- Explain: why realloc goes through a temporary pointer; what happens when the last record is
     deleted; how you checked for leaks (valgrind / -fsanitize=address, if available). -->

## 5. File handling

- **Format:** <!-- header line, delimiter, field order, line endings -->
- **When written:** <!-- write-through after each change vs on exit — ADR-0003 -->
- **New vs append:** <!-- how the user chooses; what gets written for sorted records and the summary -->
- **Errors:** every `fopen` checked; message names the file; every file `fclose`d.

## 6. Modules
<!-- One subsection per module, written by its owner in their PR:
### 6.x <functionName> (owner: @handle, issue #n)
- What it does, inputs/outputs, algorithm, edge cases handled, which helpers it uses. -->

## 7. Error and input handling
<!-- Summarize the validation helpers and the rules: unique ID, age > 0, 1.00 ≤ GWA ≤ 5.00,
     safe strings (fgets + size), non-numeric input. -->

## 8. Build and run

```bash
gcc -Wall -Wextra -Isrc src/*.c M182_MP1_<lastnames>.c -o mp1
./mp1          # Windows: mp1.exe
```

## 9. Testing
<!-- The manual test checklist used before submission (from issue 14). -->
