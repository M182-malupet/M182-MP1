#!/usr/bin/env bash
# Creates labels, milestones and the 14 MP1 issues in the current GitHub repo.
# Safe to re-run: existing labels/milestones/issues (matched by title) are skipped.
# Usage (from repo root):  bash .claude/skills/mp1-github-guide/scripts/setup-issues.sh
set -euo pipefail

SKILL_DIR="$(cd "$(dirname "$0")/.." && pwd)"
ISSUES_DIR="$SKILL_DIR/assets/issues"
REPO="$(gh repo view --json nameWithOwner -q .nameWithOwner)"
echo "Repository: $REPO"

M1="System Functionality and Menu"
M2="Hardening and Submission"
M1_DUE="${M1_DUE:-2026-12-12T15:59:59Z}"   # 12 Dec 2026 11:59 PM PHT
M2_DUE="${M2_DUE:-2026-12-16T15:59:59Z}"   # 16 Dec 2026 11:59 PM PHT

# ---- labels -------------------------------------------------------------
label() { gh label create "$1" --color "$2" --description "$3" --force >/dev/null && echo "label: $1"; }
label "type: feature" "1D76DB" "New module or behaviour"
label "type: bug"     "D73A4A" "Something is broken"
label "type: docs"    "0075CA" "PRD, SDD, ADR, report"
label "size: S"       "C2E0C6" "Small: about half a day"
label "size: M"       "FEF2C0" "Medium: about 1-2 days"
label "size: L"       "F9D0C4" "Large: about 2-3 days"
label "foundation"    "5319E7" "Others depend on this - do first"
label "blocked"       "B60205" "Waiting on another issue"
label "help wanted"   "008672" "Owner would like a second pair of hands"

# ---- milestones ---------------------------------------------------------
milestone() {
  local title="$1" due="$2" desc="$3"
  if gh api "repos/$REPO/milestones?state=all&per_page=100" --jq '.[].title' | grep -Fxq "$title"; then
    echo "milestone exists: $title"
  else
    gh api "repos/$REPO/milestones" -f title="$title" -f due_on="$due" -f description="$desc" >/dev/null
    echo "milestone: $title"
  fi
}
milestone "$M1" "$M1_DUE" "Spec section 1: the menu and the nine required modules."
milestone "$M2" "$M2_DUE" "Spec section 2 error handling, documentation report, and the final zip. Real deadline: 17 Dec 2026 12:00 PM."

# ---- issues -------------------------------------------------------------
# file | title | labels (comma-separated) | milestone
MANIFEST=$(cat <<'LIST'
01-skeleton.md|Project skeleton: Student struct, globals, and main menu loop|type: feature,size: M,foundation|M1
02-load-records.md|loadRecords: load students.csv at startup (calloc + strtok)|type: feature,size: L,foundation|M1
03-display-all.md|displayAllRecords: show every record|type: feature,size: S|M1
04-sort-records.md|sortRecords: sort by lastName or GWA|type: feature,size: M|M1
05-search-record.md|searchRecord: find a student by ID|type: feature,size: S,foundation|M1
06-edit-record.md|editRecord: edit a record by ID and update the CSV|type: feature,size: M|M1
07-add-student.md|addStudent: add from keyboard or additionalstudents.csv|type: feature,size: L|M1
08-delete-record.md|deleteRecord: delete by ID and shrink with realloc|type: feature,size: M|M1
09-summarize-records.md|summarizeRecords: statistical overview|type: feature,size: L|M1
10-save-records.md|saveRecords: save to new file or append, then exit cleanly|type: feature,size: M,foundation|M1
11-input-validation.md|Input validation helpers (unique ID, age, GWA, safe strings)|type: feature,size: M|M2
12-error-checks.md|Memory and file error checks across all modules|type: bug,size: S|M2
13-report-docs.md|Project report and documentation (PRD, SDD, ADRs, contributions)|type: docs,size: M|M2
14-final-submission.md|Final submission: compile check and M182_MP1_<lastnames>.zip|type: docs,size: S|M2
LIST
)

EXISTING="$(gh issue list --state all --limit 500 --json title -q '.[].title')"
declare -a NUM   # spec index (1..14) -> real GitHub issue number
CREATED=()

i=0
while IFS='|' read -r file title labels ms; do
  i=$((i+1))
  [[ "$ms" == "M1" ]] && ms_title="$M1" || ms_title="$M2"
  if grep -Fxq "$title" <<<"$EXISTING"; then
    n=$(gh issue list --state all --limit 500 --json number,title -q ".[] | select(.title==\"$title\") | .number" | head -1)
    echo "issue exists: #$n $title"
  else
    args=()
    IFS=',' read -ra L <<<"$labels"; for l in "${L[@]}"; do args+=(--label "$l"); done
    url=$(gh issue create --title "$title" --body-file "$ISSUES_DIR/$file" --milestone "$ms_title" "${args[@]}")
    n="${url##*/}"
    CREATED+=("$i")
    echo "issue: #$n $title"
  fi
  NUM[$i]="$n"
done <<<"$MANIFEST"

# ---- resolve #{{k}} placeholders to real issue numbers ---------------------
for i in "${CREATED[@]}"; do
  file=$(sed -n "${i}p" <<<"$MANIFEST" | cut -d'|' -f1)
  body="$(cat "$ISSUES_DIR/$file")"
  for k in "${!NUM[@]}"; do body="${body//\{\{$k\}\}/${NUM[$k]}}"; done
  gh issue edit "${NUM[$i]}" --body "$body" >/dev/null
done

echo
echo "Done. Next: assign owners (see references/04-team-assignment.md)."
gh issue list --limit 50
