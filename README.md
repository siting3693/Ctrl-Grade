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

`student.txt` must remain in the same directory as the executable.

## Input Format

Each line in `student.txt` contains:

```text
StudentID StudentName<TAB> CW1 CW2 CW3 CW4 CW5 CW6
```

Names in the included dataset are sample data. Replace them before distributing the project if they represent real students.
