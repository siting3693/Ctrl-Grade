# Ctrl-Grade

Ctrl-Grade is a C++ student performance monitoring and analysis system created for CCA101 - Principles of Programming.

## Features

- View student coursework records
- Sort and rank students
- Analyse coursework components
- Identify students at academic risk
- Update final examination marks
- Generate overall and individual student reports

## Requirements

- A C++17-compatible compiler
- A terminal that supports standard input and output

## Build

With g++:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic ctrlGrade.cpp -o ctrlGrade.exe
```

In VS Code, open the project and run the default **C/C++: g++.exe build active file** task.

## Run

Run the executable from the project directory:

```powershell
.\ctrlGrade.exe
```

The repository includes `student.txt` as the example input dataset. Keep it in the project directory and run the program from that directory; the program loads this file automatically.

## Input Format

Each line in the example `student.txt` contains:

```text
StudentID StudentName<TAB> CW1 CW2 CW3 CW4 CW5 CW6
```

The included names and records are sample data. Replace them before distributing the project if they represent real students.
