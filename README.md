# Simple School Management System (`sms-simple`)

A lightweight, console-based School Management System written in C with binary file persistence (`students.dat` and `teachers.dat`).

## Features

- **Role-based access**: Admin, Teacher, Management, Student, and Guardian logins
- **Student & Teacher Management**: Add, update, delete, and search records
- **Attendance Tracking**: Mark individual or class-wide attendance by date (`dd-mm-yyyy`)
- **Marks & Grading**: Subject-specific marks entry (Math, English, Science) with automatic average, grade (`A+` to `F`), and pass/fail calculation
- **Fee Management**: Track total fees, payments, and due balances
- **Reports**: View student/teacher lists, attendance percentages, exam results, class performance, and fee summaries

## Build & Run

```bash
gcc sms_simple.c -o sms
./sms
```

On Windows (PowerShell / CMD):

```powershell
gcc sms_simple.c -o sms.exe
.\sms.exe
```

## Default Logins

| Role       | Credentials               |
|------------|---------------------------|
| Admin      | Password: `admin123`      |
| Management | Password: `mgmt123`       |
| Teacher    | Teacher ID + Contact      |
| Student    | Student ID + DOB          |
| Guardian   | Student ID + Contact      |

> **Note:** Enter names without spaces (use `_` instead, e.g. `Ann_Lee`).
