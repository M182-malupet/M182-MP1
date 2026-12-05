# M182 MP1 — Student Records Management System

MATH 182 Machine Project 1 (UP Baguio). A menu-driven C program that manages student records
with structures, pointers, dynamic memory, and file handling.

**Group:** <!-- names -->

## Build and run

Requires `gcc` (Windows: MinGW-w64 via MSYS2, or the one bundled with Code::Blocks; use Git Bash).

```bash
gcc -Wall -Wextra -Isrc src/*.c M182_MP1_*.c -o mp1
./mp1            # Windows: ./mp1.exe
```

Run from the repo root so the program finds `data/students.csv`.

## Docs
- [What we're building — PRD](docs/PRD.md)
- [How it's built — SDD](docs/SDD.md)
- [Why — decision records](docs/adr/README.md)
- [How we work together](CONTRIBUTING.md)
