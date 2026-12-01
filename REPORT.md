# Student Result Management System

**C Programming Mini Project Report**

| | |
| --- | --- |
| Prepared by | Dikseeka |
| Date | 1 December 2026 |
| Language | C (C11) |
| Program | `student_result.c` |
| Repository | https://github.com/TGvenomYT/student-result-system |

The repository is private. The link opens for the GitHub account that owns it. A reviewer who needs access can be added from the repository settings.

---

## 1. Problem statement

A small academic department keeps student marks on paper. Staff need a console program that can:

- store a student's roll number, name, and marks in three subjects
- compute the total, percentage, and letter grade
- show every result, find one student, and report class statistics
- remove a record that was entered by mistake
- save the records to a file so they are still there the next time the program runs

The program is menu-driven. It does not use a database. One text file, `students.txt`, is the whole store.

## 2. Objectives

1. Accept and validate student records from the keyboard.
2. Calculate total marks, percentage, and grade from three subject marks.
3. Display all records in a fixed table.
4. Search for a student by roll number.
5. Summarise the class: size, average percentage, pass count, fail count, and topper.
6. Delete a record by roll number.
7. Load records at startup and save them after every change and on exit.

## 3. Scope

The program handles one class of at most 100 students. Each student has one roll number, one name, and marks in Programming, Mathematics, and English. Marks are whole numbers from 0 to 100. Roll numbers are unique positive integers.

The program does not print report cards, does not connect to a network, and does not edit a single subject mark in place. Changing marks means removing the student and adding the record again.

## 4. Environment

| Item | Used for this project |
| --- | --- |
| Language | C11 |
| Compiler | `gcc -std=c11 -Wall -Wextra -Wpedantic` (Apple clang 21 on this machine) |
| Build | `make` |
| Interface | Terminal menu |
| Storage | Plain text file `students.txt` in the working directory |

No external libraries are required. The program uses only the C standard library: `stdio.h`, `stdlib.h`, and `string.h`.

## 5. How the program is organised

Everything lives in one file, `student_result.c`, so the mini project stays easy to compile and read. Work is split into functions.

| Function | Responsibility |
| --- | --- |
| `main` | Load the file, show the menu, dispatch the choice, save on exit |
| `add_student` | Validate a new record, store it, and save |
| `display_all` | Print the result table |
| `search_student` | Find one roll number and print that row |
| `show_statistics` | Class average, pass and fail counts, topper |
| `remove_student` | Delete one record and close the gap in the array |
| `load_records` / `save_records` | Read and write `students.txt` |
| `parse_record` | Turn one file line into a `Student` |
| `total_of`, `percentage_of`, `grade_of` | Derived result values |
| `read_line`, `read_int` | Keyboard input with basic checks |

The menu is:

1. Add student
2. Display all results
3. Search by roll number
4. Class statistics
5. Remove student
6. Exit

## 6. Data design

A student is one structure. Total, percentage, and grade are not stored. They are computed whenever a row is printed or a summary is made, so the file cannot drift out of date with the grade rule.

```c
typedef struct {
    int roll;
    char name[NAME_LEN];
    int marks[SUBJECTS];
} Student;
```

The running program keeps the class in a fixed array:

- `students[MAX_STUDENTS]` with `MAX_STUDENTS` equal to 100
- `student_count` is the number of occupied slots
- `NAME_LEN` is 40, including the terminating null
- `SUBJECTS` is 3

Search and delete walk this array from the start. That is enough for 100 records and keeps the program free of dynamic allocation.

Each stored line looks like this:

```text
101|Ada Lovelace|92|88|95
```

The fields are roll, name, Programming marks, Mathematics marks, and English marks, separated by `|`. A name may contain spaces. A name may not contain `|`, because that character is the separator.

## 7. Grade rule

Percentage is the total of the three marks, divided by 300, times 100.

| Percentage | Grade | Result |
| --- | --- | --- |
| 90 and above | A | Pass |
| 75 to below 90 | B | Pass |
| 60 to below 75 | C | Pass |
| 40 to below 60 | D | Pass |
| Below 40 | F | Fail |

A student passes when the grade is D or higher. There is no separate minimum mark per subject.

## 8. Processing

**Startup.** Open `students.txt` if it exists. Read one line at a time. Skip blank lines and lines that do not match the five-field format. Stop at 100 valid records. If the file is missing, start with an empty class.

**Add.** Refuse the record when the array is full, the roll number is not a positive integer, the roll number is already present, the name is empty or contains `|`, or any mark is outside 0 to 100. Otherwise append the student and rewrite the file.

**Display.** If the class is empty, say so. Otherwise print a header and one row per student: roll, name, three marks, total, percentage to two decimal places, and grade.

**Search.** Read a roll number and scan the array. Print the matching row, or say that the roll number was not found.

**Statistics.** Walk the array once. Sum the percentages, count grades other than F, and remember the highest percentage. If two students tie, the one earlier in the array stays the topper. Print class size, average, pass count, fail count, and the topper's name, roll, percentage, and grade.

**Remove.** Find the roll number, shift every later record one place left, decrease the count, and rewrite the file.

**Exit.** Write the file again and stop.

## 9. Validation

| Input | Accepted | Rejected |
| --- | --- | --- |
| Roll number | Positive whole number, not already stored | Empty, text, zero, negative, duplicate |
| Name | Non-empty text without `\|` | Empty name, a name containing `\|` |
| Marks | Whole number from 0 to 100, once per subject | Empty, text, below 0, above 100 |
| Menu choice | 1 to 6 | Empty, text, any other number |

A line in the file that fails these checks is ignored on load. The rest of the file is still read.

## 10. Build and run

From the project directory:

```bash
make
./student_result
```

`make` runs:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -o student_result student_result.c
```

`make clean` deletes the compiled program. `students.txt` is created in the directory where the program is started. It is listed in `.gitignore` because it is runtime data, not source.

## 11. Test run

The program was compiled with the flags above and produced no warnings. The session below was run by feeding the menu answers on standard input, then starting the program a second time to confirm the file reload.

Three students were added:

| Roll | Name | Programming | Mathematics | English | Total | Percentage | Grade |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 101 | Ada Lovelace | 92 | 88 | 95 | 275 | 91.67 | A |
| 102 | Alan Turing | 78 | 81 | 74 | 233 | 77.67 | B |
| 103 | Grace Hopper | 55 | 48 | 30 | 133 | 44.33 | D |

Checks that passed in the same session:

- Adding roll 101 again was rejected with `Roll number 101 is already stored.`
- Search for 101 printed Ada Lovelace's row.
- Search for 999 printed `No student found with roll number 999.`
- With all three students present, class size was 3, the average was 71.22%, three students had passed, none had failed, and the topper was Ada Lovelace.
- Removing roll 999 was rejected.
- Removing roll 102 deleted Alan Turing. The table then showed only rolls 101 and 103.
- After exit, `students.txt` contained:

```text
101|Ada Lovelace|92|88|95
103|Grace Hopper|55|48|30
```

- Starting the program again printed `Loaded 2 student record(s) from students.txt.` and the display matched those two rows.

## 12. Limits

- The class cannot grow past 100 students.
- Names are cut at 39 characters.
- There is no way to change marks without removing and re-adding the student.
- The file is rewritten in full on each save. A failure halfway through a write can leave a short file.
- Two copies of the program started in the same directory will overwrite each other's `students.txt`.
- Pass or fail uses the overall percentage only.

## 13. Possible extensions

- Edit marks for an existing roll number.
- Sort the table by percentage or by name.
- Add more subjects without changing the file layout by hand.
- Ask for confirmation before a remove.
- Write the file to a temporary name and rename it, so a failed save cannot wipe the previous data.

## 14. Conclusion

The program meets the problem statement. It records students, computes a total, a percentage, and a grade, supports lookup, summary, and deletion, and keeps the class in `students.txt` across runs. Input that is empty, non-numeric, out of range, or duplicated is rejected instead of being stored. The implementation stays inside the C standard library and builds with one compiler command.

## 15. Repository

Source, makefile, and this report:

https://github.com/TGvenomYT/student-result-system

| File | Purpose |
| --- | --- |
| `student_result.c` | The program |
| `Makefile` | Build and clean targets |
| `README.md` | Short build and grade notes |
| `REPORT.md` | This report |
| `.gitignore` | Leaves out the compiled binary and `students.txt` |
