# Hospital Management System (C++)

Academic console application demonstrating modular object-oriented hospital administration.

![Language](https://img.shields.io/badge/Project-C%2B%2B-2563eb) ![Scope](https://img.shields.io/badge/Scope-Academic%20project-64748b)

## Features

- Patient and doctor records.
- appointments.
- prescriptions.
- patient history.
- billing, revenue and search menu options.
- text-file persistence..

## Architecture

```mermaid
flowchart TD
    Menu --> Patient[Patient and doctor modules] --> Appointments[Appointments and prescriptions] --> Billing[Billing] --> Files[Local text files]
```

`Hospital-Management-System/HMS.cpp` is the entry point. `Pat`, `Doc`, `App`, `Pres` and `Bill` header/source pairs implement domain records. Text files hold local records.

## Getting started

Clone the repository and open its root in a terminal. Windows commands below assume Python, Node.js or a GCC C++ compiler is available as appropriate.

```powershell
git clone https://github.com/burhanahmad878/Hospital-Management-System.git
cd Hospital-Management-System
cd Hospital-Management-System
g++ -std=c++17 *.cpp -o hospital.exe
.\hospital.exe
```


## Verification

**Source snapshot result:** All C++ translation units compiled together with GCC in C++17 mode.

To reproduce the relevant check (run from the appropriate source directory):

```text
g++ -std=c++17 *.cpp -o hospital.exe
```

## Limitations and future improvements

Academic project, not clinical software. Cases 21–23 currently fall through into subsequent cases and exit; repair before relying on billing navigation. Use fictional records only; no access control or encryption.

## Author

[Burhan Ahmad](https://github.com/burhanahmad878) — Software Engineering student.

## License

No new license is granted by this documentation. Check the repository for existing licensing terms before redistribution.

<!-- verified-visuals -->
## Application preview

![Application preview](docs/execution.png)

Actual execution output rendered as a terminal-style image. See [raw output](docs/run-output.txt) for the full transcript.

<!-- project-insights:begin -->
## Project Insights

![Repository analytics: language distribution and weekly commits](docs/project-insights/dashboard.svg)

Statistics are refreshed weekly using GitHub repository data and default-branch commit history. Language percentages are based on GitHub-reported bytes; activity includes documentation changes and excludes automated analytics refresh commits. These are activity metrics, not code coverage or production-readiness scores.

[View repository activity](https://github.com/burhanahmad878/Hospital-Management-System/graphs/commit-activity) | [Refresh workflow](https://github.com/burhanahmad878/Hospital-Management-System/actions/workflows/project-insights.yml)
<!-- project-insights:end -->
