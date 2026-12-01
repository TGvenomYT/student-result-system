# Student Result Management System

A small C console program for a programming mini project. It stores student roll numbers, names, and marks in three subjects, then computes the total, percentage, and letter grade. Academic insight ranks the class and writes a remark for a hidden subject failure, a total close to the next grade, or uneven marks. Records are saved in `students.txt` and loaded again on the next run.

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
5. Academic insight
6. Remove a student
7. Exit and save

## Academic insight

Menu option 5 ranks the class by total. Students with the same total share a rank, and the lower roll number is listed first. The `Above` column is the share of the class with a lower total.

The class weak subject is the subject with the lowest average. Three watch lists are independent:

- passed overall, but a subject is below 40
- within 15 marks of the next grade cut (120, 180, 225, or 270)
- highest subject mark minus lowest subject mark is 25 or more

Each student also gets one remark. The first matching rule wins: overall fail, hidden subject fail, within 15 marks of the next grade, uneven marks, consistent A (grade A and spread under 15), otherwise steady. Search prints that same remark under the result row.

## Grade scale

| Percentage | Grade |
| --- | --- |
| 90 and above | A |
| 75–89.99 | B |
| 60–74.99 | C |
| 40–59.99 | D |
| Below 40 | F |

Marks for each subject must be a whole number from 0 to 100. Roll numbers must be unique and positive. The program holds up to 100 students.
