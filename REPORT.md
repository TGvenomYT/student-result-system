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
- rank the class and explain a result that a letter grade hides: a failed subject inside an overall pass, a total close to the next grade, or uneven marks
- remove a record that was entered by mistake
- save the records to a file so they are still there the next time the program runs

The program is menu-driven. It does not use a database. One text file, `students.txt`, is the whole store.

## 2. Objectives

1. Accept and validate student records from the keyboard.
2. Calculate total marks, percentage, and grade from three subject marks.
3. Display all records in a fixed table.
4. Search for a student by roll number.
5. Summarise the class: size, average percentage, pass count, fail count, and topper.
6. Produce an academic insight report: merit rank, the weak subject, watch lists, and one remark per student.
7. Delete a record by roll number.
8. Load records at startup and save them after every change and on exit.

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
| `show_insights` | Merit order, weak subject, watch lists, and remarks |
| `print_remark` | One remark for a student, also shown after a search |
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
5. Academic insight
6. Remove student
7. Exit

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

A student passes when the grade is D or higher. The letter grade uses the overall percentage only. A subject mark below 40 does not, by itself, change that letter. Academic insight reports that case separately.

## 8. Academic insight

Menu option 5 is the part that goes past a normal result register. It does not store a second copy of the marks. Rank, averages, and remarks are calculated from the same array when the option is chosen.

**Merit order.** Students are ordered by total marks, highest first. Equal totals share a rank, and the next total takes the next open rank (1, 2, 2, 4). When totals match, the lower roll number is listed first. The `Above` column is the percentage of the class with a strictly lower total. A student tied with someone else is not counted as above that person.

**Class subject diagnosis.** The program averages Programming, Mathematics, and English across the class. The subject with the lowest average is named the weak subject. If two averages match, the earlier subject in that list is chosen.

**Watch lists.** A student can appear on more than one list. The lists are:

| List | Rule |
| --- | --- |
| Passed overall, failed a subject | Grade is D or better, and at least one subject is below 40 |
| Within 15 marks of the next grade | The total is 1 to 15 marks under 120, 180, 225, or 270 |
| Uneven subject marks | Highest subject mark minus lowest subject mark is 25 or more |

Those four totals are the grade cuts: 120 is 40%, 180 is 60%, 225 is 75%, and 270 is 90%.

**One remark.** Search and the insight report both print a single remark. The first matching rule is used, so a serious case is not hidden by a milder one:

1. Grade F: name every subject below 40. An overall fail always has at least one, because 40 in every subject is already a total of 120 and a D.
2. Passed overall, with a subject below 40.
3. Within 15 marks of the next grade cut.
4. Spread of 25 or more: name the weakest subject and its mark.
5. Grade A with a spread under 15: consistent high performer.
6. Otherwise: steady performance across subjects.

The watch lists still show every matching flag. The remark keeps the screen to one sentence per student.

## 9. Processing

**Startup.** Open `students.txt` if it exists. Read one line at a time. Skip blank lines and lines that do not match the five-field format. Stop at 100 valid records. If the file is missing, start with an empty class.

**Add.** Refuse the record when the array is full, the roll number is not a positive integer, the roll number is already present, the name is empty or contains `|`, or any mark is outside 0 to 100. Otherwise append the student and rewrite the file.

**Display.** If the class is empty, say so. Otherwise print a header and one row per student: roll, name, three marks, total, percentage to two decimal places, and grade.

**Search.** Read a roll number and scan the array. Print the matching row and that student's remark, or say that the roll number was not found.

**Academic insight.** If the class is empty, say so. Otherwise print the merit order, the three subject averages, the three watch lists, and one remark per student. Nothing is written to `students.txt`.

**Statistics.** Walk the array once. Sum the percentages, count grades other than F, and remember the highest percentage. If two students tie, the one earlier in the array stays the topper. Print class size, average, pass count, fail count, and the topper's name, roll, percentage, and grade.

**Remove.** Find the roll number, shift every later record one place left, decrease the count, and rewrite the file.

**Exit.** Write the file again and stop.

## 10. Validation

| Input | Accepted | Rejected |
| --- | --- | --- |
| Roll number | Positive whole number, not already stored | Empty, text, zero, negative, duplicate |
| Name | Non-empty text without `\|` | Empty name, a name containing `\|` |
| Marks | Whole number from 0 to 100, once per subject | Empty, text, below 0, above 100 |
| Menu choice | 1 to 7 | Empty, text, any other number |

A line in the file that fails these checks is ignored on load. The rest of the file is still read.

## 11. Build and run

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

## 12. Test run

The program was compiled with the flags above and produced no warnings. Six records were loaded and menu option 5 was run:

| Roll | Name | Programming | Mathematics | English | Total | Percentage | Grade |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 101 | Ada Lovelace | 92 | 88 | 95 | 275 | 91.67 | A |
| 102 | Alan Turing | 78 | 81 | 74 | 233 | 77.67 | B |
| 104 | Grace Hopper | 90 | 88 | 20 | 198 | 66.00 | C |
| 105 | Ken Thompson | 70 | 68 | 72 | 210 | 70.00 | C |
| 106 | Mary Keller | 95 | 40 | 90 | 225 | 75.00 | B |
| 107 | Dennis Ritchie | 30 | 35 | 40 | 105 | 35.00 | F |

Merit order was Ada, Alan, Mary, Ken, Grace, Dennis, in ranks 1 through 6. Ada's `Above` value was 83.3%, because five of the six students had a lower total. Subject averages were Programming 75.83, Mathematics 66.67, and English 65.17, so English was the weak subject.

| Student | Watch lists | Remark |
| --- | --- | --- |
| Ada Lovelace | None | Consistent high performer |
| Alan Turing | None | Steady performance across subjects |
| Grace Hopper | Hidden subject fail, uneven | Passed overall, but below 40 in English |
| Ken Thompson | 15 marks from grade B | 15 mark(s) short of grade B |
| Mary Keller | Uneven | Uneven performance; weakest subject is Mathematics (40) |
| Dennis Ritchie | 15 marks from grade D | Needs support in Programming and Mathematics |

Grace is on two watch lists, and the remark uses the hidden subject failure because that rule comes first. Dennis is 15 marks short of a pass, and the remark still leads with the subjects below 40. Searching for roll 105 printed Ken Thompson's row and the borderline remark.

Removing roll 999 was rejected. Removing roll 102 deleted Alan Turing and left five rows. Starting the program again loaded those five rows from `students.txt`.

## 13. Limits

- The class cannot grow past 100 students.
- Names are cut at 39 characters.
- There is no way to change marks without removing and re-adding the student.
- The file is rewritten in full on each save. A failure halfway through a write can leave a short file.
- Two copies of the program started in the same directory will overwrite each other's `students.txt`.
- The letter grade still uses the overall percentage. A subject below 40 changes the remark and the watch list, not the grade letter.
- The remark shows one rule even when a student matches more than one. The watch lists are the place to see every flag.

## 14. Possible extensions

- Edit marks for an existing roll number.
- Add more subjects without changing the file layout by hand.
- Ask for confirmation before a remove.
- Write the file to a temporary name and rename it, so a failed save cannot wipe the previous data.

## 15. Conclusion

The program meets the problem statement. It records students, computes a total, a percentage, and a grade, supports lookup, summary, and deletion, and keeps the class in `students.txt` across runs. Academic insight adds the part a plain grade letter does not show: who outranks whom, which subject is weak for the class, who passed while failing a subject, who is within 15 marks of the next grade, and whose marks are uneven. Input that is empty, non-numeric, out of range, or duplicated is rejected instead of being stored. The implementation stays inside the C standard library and builds with one compiler command.

## 16. Repository

Source, makefile, and this report:

https://github.com/TGvenomYT/student-result-system

| File | Purpose |
| --- | --- |
| `student_result.c` | The program |
| `Makefile` | Build and clean targets |
| `README.md` | Short build and grade notes |
| `REPORT.md` | This report |
| `.gitignore` | Leaves out the compiled binary and `students.txt` |
