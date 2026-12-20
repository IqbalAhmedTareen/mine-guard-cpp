![MINE GUARD Banner](assets/banner.jpg)

# MINE GUARD — Coal Mine Safety & Crew Management System

![C++](https://img.shields.io/badge/Language-C%2B%2B-111111?style=flat-square&logo=cplusplus&logoColor=white)
![Modules](https://img.shields.io/badge/Modules-12-146c43?style=flat-square)
![Warnings](https://img.shields.io/badge/Compiler_Warnings-0-0f5132?style=flat-square)
![Release](https://img.shields.io/badge/Release-v2.0.0-111111?style=flat-square)
![Course](https://img.shields.io/badge/Course-FCP_Lab_(BS_AI)-146c43?style=flat-square)

A modular, menu-driven C++ console application built for **Sor Range Colliery, Quetta** to automate shift authentication, miner tag validation, worker fitness checks, methane gas monitoring, recursive escape-route planning, crew assignment, emergency oxygen planning, audit logging, and shift reporting.

> **Author:** Iqbal Ahmed Tareen (`CMSID: 621022`)  
> **Department:** Computer Science, NUST Balochistan Campus (BS AI — FCP Lab)

---

## Shift Workflow

![MINE GUARD Shift Workflow](assets/workflow.jpg)

---

## Project Architecture

![MINE GUARD Module Architecture](assets/architecture.jpg)

The system is organized into a clean modular layout with `mine_guard.cpp` as the entry point and dedicated header files (`m2.h` – `m12.h`) for each module:

| File | Module | Key Responsibility |
| :--- | :--- | :--- |
| `mine_guard.cpp` | **M01** & Main Menu | Global constants, login & lockout, password encoding/policy, date/shift validation, role-based 11-option menu |
| `m2.h` | **M02** Tag Decoder | Validates `MMM-EEEE-SK-C` miner tags and returns decoded parts via pointer parameters |
| `m3.h` | **M03** Worker Registry | Dynamic parallel arrays (`new[]`/`delete[]`), array resizing on add, `rejected.txt` logging |
| `m4.h` | **M04** Worker Search | Manual substring search (no `find()`), **recursive** wildcard tag matcher (`#`, `?`, `*`), skill & fitness search |
| `m5.h` | **M05** Gas Monitor | 5×8 2D methane array, `-1` sensor repair, section status classification, 8-char visual picture |
| `m6.h` | **M06** Fitness Check | Day-of-year medical calculation, eligibility (`FIT`, `MEDICAL-SOON`, `MEDICAL-DUE`, `REST`), per-shift summary |
| `m7.h` | **M07** Sections & Demand | Priority scoring `(depth/100)*3 + tonnes/20` and 5×5 2D crew demand matrix |
| `m8.h` | **M08** Crew Assignment | Rescue standby selection, priority-order staffing, `RESTRICTED` 4-worker cap, Foreman rule, `crew_DDMM_S.txt` |
| `m9.h` | **M09** Oxygen Planner | **Recursive** optimal cylinder search (60m / 45m / 20m) minimizing cylinder count & extra oxygen + calculator |
| `m10.h` | **M10** Escape Routes | **Recursive** DFS pathfinder on 6×6 tunnel map avoiding `CLOSED`/`SENSOR-FAIL` sections, `escape_DDMM.txt` |
| `m11.h` | **M11** Log & Undo | Persistent `mine_log.txt` with date-based serial numbers and per-user 3-slot undo stack |
| `m12.h` | **M12** Shift Report | 5-part `shift_report_DDMM_S.txt` using pointer-based index sorting without mutating original arrays |

---

## Strict Design Constraints Followed

- **Allowed Standard Headers Only:** `<iostream>`, `<fstream>`, `<string>`, `<iomanip>`, `<cmath>`, `<cctype>`
- **No STL Containers / Structs / Classes:** All records are managed with parallel arrays and dynamic memory (`new[]` / `delete[]`)
- **No Global Variables:** Only global `const` rule parameters at the top of `mine_guard.cpp`
- **3 Recursive Algorithms:** Wildcard pattern matching (`m4.h`), oxygen cylinder optimization (`m9.h`), and tunnel escape DFS (`m10.h`)

---

## Build & Run

### Compile
```bash
g++ -Wall -Wextra mine_guard.cpp -o mine_guard.exe
```

### Run
```bash
./mine_guard.exe
```

### Included Input Data Files
- `users.txt` — Accounts, encoded passwords, roles (`O`, `S`, `G`), and failed login counts
- `workers.txt` — Miner tags, names, weekly hours, and last medical dates (`DDMM`)
- `gas_log.txt` — 5 sections × 8 methane readings (3-hour intervals)
- `sections.txt` — Section IDs, names, depths (m), and pending coal (tonnes)
- `crew_requests.txt` — Section crew requests by skill level
- `tunnels.txt` — 6×6 underground tunnel distance matrix (metres; `0` = shaft exit)
