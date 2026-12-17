#!/usr/bin/env bash
# Creates the nine function issues for the Student Records project.
# Usage: install GitHub CLI, run `gh auth login`, cd into your repo, then
#        bash create_issues.sh
# Replace the usernames below with your teammates' real GitHub usernames.
# Each person must be a collaborator on the repo (Settings -> Collaborators).

DJ="dj-username"
HOWARD="howard-username"
ROUGHVINNE="roughvinne-username"
HENNA="henna-username"
RAVEN="raven-username"

# ---------------------------------------------------------------- (i)
gh issue create --assignee "$DJ" \
  --title "Implement loadRecords() - startup routine" \
  --body "$(cat <<'EOF'
## Description
Startup routine that reads the initial data file (`students.csv`) into a dynamic array in memory.

## Requirements
- Allocate the memory block with `calloc`.
- Use `strtok` to split each line into tokens (one per data item) using the CSV delimiter.
- Convert tokens to the right types (e.g. age, GWA) and store them in the record struct.

## Acceptance criteria
- [ ] All records in `students.csv` are loaded into the dynamic array.
- [ ] The record count is stored and available to the other functions.
- [ ] A missing or empty file is handled without crashing.
- [ ] Memory is allocated with `calloc` and the allocation is checked for `NULL`.
EOF
)"

# ---------------------------------------------------------------- (ii)
gh issue create --assignee "$HOWARD" \
  --title "Implement displayAllRecords()" \
  --body "$(cat <<'EOF'
## Description
Displays all student records on screen.

## Requirements
- Iterate through the dynamic array and print every record.

## Acceptance criteria
- [ ] Every record in the array is displayed.
- [ ] Output is neatly formatted (aligned columns or labeled fields).
- [ ] An empty database shows a friendly message instead of blank output.
EOF
)"

# ---------------------------------------------------------------- (iii)
gh issue create --assignee "$ROUGHVINNE" \
  --title "Implement sortRecords()" \
  --body "$(cat <<'EOF'
## Description
Sorts the array and displays the sorted records on screen.

## Requirements
- Let the user choose the sort key: **lastName** or **GWA**.
- Use Selection Sort, Bubble Sort, or a built-in sort such as `qsort`.
- Display the sorted records after sorting.

## Acceptance criteria
- [ ] Sorting by lastName works (alphabetical).
- [ ] Sorting by GWA works (note: a lower GWA is better, so decide and document the order).
- [ ] The sorted result is displayed on screen.
- [ ] Invalid menu choices are handled.
EOF
)"

# ---------------------------------------------------------------- (iv)
gh issue create --assignee "$HENNA" \
  --title "Implement searchRecord() - search by ID" \
  --body "$(cat <<'EOF'
## Description
Searches for a student by student ID and displays the matching record.

## Requirements
- Use linear search.
- Compare IDs with `strcmp` on `studentID`.

## Acceptance criteria
- [ ] A matching record is found and displayed on screen.
- [ ] A "not found" message is shown when no record matches.
- [ ] The search logic is reusable (editRecord depends on it, so consider returning the index).
EOF
)"

# ---------------------------------------------------------------- (v)
gh issue create --assignee "$RAVEN" \
  --title "Implement editRecord() - edit by ID" \
  --body "$(cat <<'EOF'
## Description
Locates a record by student ID and lets the user modify its data items.

## Requirements
- Locate the record using the search logic (see searchRecord).
- Allow modification of the data items.
- The CSV file must reflect the changes after editing.

## Acceptance criteria
- [ ] The record is located by ID, with a "not found" message otherwise.
- [ ] The user can change the data items.
- [ ] The updated data is written to `students.csv`.
- [ ] Re-running the program shows the edited values.

## Depends on
searchRecord (Henna)
EOF
)"

# ---------------------------------------------------------------- (vi)
gh issue create --assignee "$DJ" \
  --title "Implement addStudent() - add new student record" \
  --body "$(cat <<'EOF'
## Description
Adds new student records to the database.

## Requirements
- Use `realloc` to expand the array.
- Support input by either:
  - typing one student at a time from the keyboard, or
  - reading multiple additional records from `additionalstudents.csv`.
- `students.csv` must reflect the update after adding.

## Acceptance criteria
- [ ] The array grows with `realloc` and the result is checked for `NULL`.
- [ ] The record count is updated.
- [ ] Keyboard entry works for one student at a time.
- [ ] Records from `additionalstudents.csv` can be loaded.
- [ ] `students.csv` contains the new records afterward.
EOF
)"

# ---------------------------------------------------------------- (vii)
gh issue create --assignee "$DJ" \
  --title "Implement deleteRecord() - delete by ID" \
  --body "$(cat <<'EOF'
## Description
Deletes a record by student ID.

## Requirements
- Shift the subsequent elements to fill the gap.
- Decrement the record count.
- Use `realloc` to shrink the array.
- The CSV file must reflect the deletion.

## Acceptance criteria
- [ ] The correct record is removed, with a "not found" message otherwise.
- [ ] The remaining records stay in order.
- [ ] The count is decremented and the array is shrunk with `realloc`.
- [ ] Deleting the last remaining record does not crash.
- [ ] `students.csv` no longer contains the deleted record.
EOF
)"

# ---------------------------------------------------------------- (viii)
gh issue create --assignee "$HOWARD" \
  --title "Implement summarizeRecords() - statistical overview" \
  --body "$(cat <<'EOF'
## Description
Generates and displays a simple summary of the student database.

## Required output
- [ ] Total number of students
- [ ] Sex breakdown
- [ ] Age statistics: mean, median, and mode
- [ ] Valedictorian (the student with the highest GWA, i.e. the lowest numeric value)
- [ ] Latin honors count:
  - Summa cum laude: GWA of 1.20 or better
  - Magna cum laude: GWA of 1.45 or better
  - Cum laude: GWA of 1.75 or better

## Notes
- Median needs sorted ages, so sort a copy of the ages rather than the main array.
- Decide as a team how to handle ties for mode and valedictorian.
- Decide whether each student counts in only their highest honor category.

## Acceptance criteria
- [ ] All items above are displayed correctly for the sample data.
- [ ] An empty database is handled without dividing by zero.
EOF
)"

# ---------------------------------------------------------------- (ix)
gh issue create --assignee "$RAVEN" \
  --title "Implement saveRecords() - save and exit" \
  --body "$(cat <<'EOF'
## Description
Saves all records from memory to file, cleans up, and exits.

## Requirements
- Write all records to `students.csv` so the data persists.
- Free all dynamically allocated memory to prevent leaks.
- Signal successful termination (e.g. a message and a return value of 0).

## Acceptance criteria
- [ ] All records in memory are written to `students.csv`.
- [ ] The array is freed and no leaks are reported (try `valgrind`).
- [ ] The program exits cleanly with a success message.
- [ ] Reloading the file restores exactly what was saved.
EOF
)"
