# Student Result Management System

A small C console program for a programming mini project. It stores student roll numbers, names, and marks in three subjects, then computes the total, percentage, and letter grade. Records are saved in `students.txt` and loaded again on the next run.

## Build

```bash
make
```

## Run

```bash
./student_result
```

## Menu

1. Add a student
2. Display every result
3. Search by roll number
4. Show class statistics
5. Remove a student
6. Exit and save

## Grade scale

| Percentage | Grade |
| --- | --- |
| 90 and above | A |
| 75–89.99 | B |
| 60–74.99 | C |
| 40–59.99 | D |
| Below 40 | F |

Marks for each subject must be a whole number from 0 to 100. Roll numbers must be unique and positive. The program holds up to 100 students.
