# Student Result Management System

**Project title:** Student Result Management System

**C Programming Mini Project Report**

| | |
| --- | --- |
| Date | 1 December 2026 |
| Language | C (C23) |
| Program | `student_result.c` |
| Repository | https://github.com/TGvenomYT/student-result-system |

## Team members

| Name | Roll number |
| --- | --- |
| R Niranjan | 26AD105 |
| M Varun | 26AD179 |
| Varun M | 26AD178 |
| Mukunth Kiruthik R S | 26AD099 |
| Ashwin P M | 26AD015 |

The repository is public: https://github.com/TGvenomYT/student-result-system

---

## 1. Problem statement

A small academic department keeps student marks on paper. Staff need a console program that can:

- store a student's roll number, name, and marks in the subjects the department is using
- compute the total, percentage, and letter grade from the rules currently in force
- show every result, find one student, and report class statistics
- rank the class and explain a result that a letter grade hides: a failed subject inside an overall pass, a total close to the next grade, or uneven marks
- keep several named classes, and open one class at a time
- change the grading rules from the menu, without recompiling
- remove a record that was entered by mistake
- save every class and the rules so they are still there the next time the program runs

The program is menu-driven. It does not use a database. Each class has its own student file. `settings.txt` holds the class names and the rules.

## 2. Objectives

1. Accept and validate student records from the keyboard.
2. Calculate total marks, percentage, and grade from the current subjects and grade cuts.
3. Display the open class by total marks, and display every class sorted by class name.
4. Search for a student by roll number.
5. Summarise the class: size, average percentage, pass count, fail count, and topper.
6. Produce an academic insight report: merit rank, the weak subject, watch lists, and one remark per student.
7. Keep up to 20 named classes, and open, rename, or remove one without mixing its students with another class.
8. Change the students-per-class limit, subjects, mark ceiling, grade percentages, and insight thresholds at runtime.
9. Delete a record from the open class by roll number.
10. Load the open class and the class list at startup, and save them after a change and on exit.

## 3. Scope

Faculty can keep up to 20 named classes. One class is open at a time, and that class holds up to 100 students by default. The limit can move between 1 and 200. The default subjects are Programming, Mathematics, and English, each marked out of 100, and the subject list can move between 1 and 8. Marks are whole numbers from 0 up to the current maximum. Roll numbers are unique inside the open class. The same roll number may exist in a different class.

The program does not print report cards, does not connect to a network, and does not edit a single subject mark in place. Changing marks means removing the student and adding the record again.

## 4. Environment

| Item | Used for this project |
| --- | --- |
| Language | C23 |
| Compiler | `gcc -std=c23 -Wall -Wextra -Wpedantic` (Apple clang 21 on this machine) |
| Build | `make` |
| Interface | Terminal menu |
| Storage | One student file per class, plus `settings.txt` for class names and rules |

No external libraries are required. The program uses `stdio.h`, `stdlib.h`, `string.h`, and `ctype.h`. C23 is the 2023 revision of C, published as ISO/IEC 9899:2024. It is the latest standard this compiler accepts.

## 5. How the program is organised

Everything lives in one file, `student_result.c`, so the mini project stays easy to compile and read. Work is split into functions.

| Function | Responsibility |
| --- | --- |
| `main` | Load the class list and the open class, show the menu, save on exit |
| `manage_classes` | Add, open, rename, and remove named classes |
| `manage_settings` | Change any grading rule and write `settings.txt` |
| `add_student` | Validate a new record against the current rules, store it, and save |
| `display_results` | Show the open class by marks, or every class sorted by name |
| `search_student` | Find one roll number and print that row |
| `show_statistics` | Class average, pass and fail counts, topper |
| `show_insights` | Merit order, weak subject, watch lists, and remarks |
| `print_remark` | One remark for a student, also shown after a search |
| `remove_student` | Delete one record and close the gap in the array |
| `load_records` / `save_records` | Read and write the current records file |
| `load_settings` / `save_settings` | Read and write `settings.txt` |
| `parse_record` | Turn one file line into a `Student` |
| `total_of`, `percentage_of`, `grade_of` | Derived result values, using the current settings |
| `read_line`, `read_int` | Keyboard input with basic checks |

The menu is:

1. Add student
2. Display results
3. Search by roll number
4. Class statistics
5. Academic insight
6. Remove student
7. Classes
8. Settings
9. Exit

## 6. Data design

A student is one structure. Total, percentage, and grade are not stored. They are computed whenever a row is printed or a summary is made, so the file cannot drift out of date with the grade rule.

```c
typedef struct {
    int roll;
    char name[NAME_LEN];
    int marks[CAP_SUBJECTS];
} Student;
```

The running program keeps the class in an array of 200 students. Each student has room for 8 subject marks. How many of those slots are in use is a setting: `max_students` and `subject_count`. Search and delete walk the occupied part of the array. The arrays are fixed so the program does not need `malloc`. The rules inside those ceilings are not fixed.

`NAME_LEN` is 40, including the terminating null. A subject name can be 23 characters.

Each stored line has one field per current subject:

```text
101|Ada Lovelace|92|88|95
```

With the default subjects the fields are roll, name, Programming, Mathematics, and English, separated by `|`. A name may contain spaces. A name may not contain `|` or `=`.

`settings.txt` stores one rule per line, as `key=value`. The first run creates it. A file that fails the range checks is ignored, and the defaults are written back.

## 7. Grade rule

Percentage is the total of the current marks, divided by the current maximum total, times 100. The default maximum total is 3 subjects times 100 marks, which is 300. After a subject is added or the mark ceiling changes, the same marks produce a different percentage.

| Percentage | Grade | Result |
| --- | --- | --- |
| 90 and above | A | Pass |
| 75 to below 90 | B | Pass |
| 60 to below 75 | C | Pass |
| 40 to below 60 | D | Pass |
| Below 40 | F | Fail |

A student passes when the grade is D or higher. The letter grade uses the overall percentage only. A subject mark below the subject pass mark does not, by itself, change that letter. Academic insight reports that case separately.

The four percentages above are the defaults. Menu option 8 can replace them, as long as they stay in descending order, A is at most 100, and D is at least 1. The mark total for a percentage is the smallest whole total that reaches it. For a maximum total of 300, those totals are 270, 225, 180, and 120.

## 8. Named classes and settings

The main screen lists every class. Typing a class name, in any mix of capital letters, saves the open class and opens that one. The program then returns to the main screen with the new class name at the top. Menu option 7 adds, renames, or removes a class. The program starts with one class, named Class 1. Faculty can add a class by typing a name such as CSE-A or ECE-1, up to 20 classes. Names must be unique and cannot contain `|` or `=`.

Each class keeps its own students. Add, display, search, statistics, insight, and remove all act on the open class only. The main menu prints the open class and its student count. Opening another class saves the current students first, then loads the chosen class. Renaming a class does not move its students. Removing a class asks for the name to be typed again, deletes that class's students, and opens another class that remains. The last class cannot be removed.

The grading rules are shared by every class. Menu option 8 changes those rules while a class is open, and the next calculation uses the new rule.

| Setting | Default | Accepted change |
| --- | --- | --- |
| Class size limit | 100 | 1 to 200, and not below the number of students already stored |
| Marks per subject | 100 | 1 to 1000, not below a stored mark, and not below the pass mark, uneven gap, or consistent spread |
| Grade percentages | 90, 75, 60, 40 | Four descending values |
| Subject pass mark | 40 | 0 to the marks per subject |
| Uneven gap | 25 | 1 to the marks per subject |
| Borderline window | 15 | 1 to the current maximum total |
| Consistent A spread | under 15 | 0 to the marks per subject |
| Subject names | Programming, Mathematics, English | Rename, add, or remove, with 1 to 8 subjects |
| Named classes | Class 1 | 1 to 20 unique names, from menu option 7 |

Adding a subject asks for the mark to store for every student in the open class, then saves both files. The maximum total grows at once, so percentages and grades can change without any old mark being edited. Removing the last subject is refused. If removal would make the borderline window larger than the new total, the window is lowered to that total.

## 9. Academic insight

Menu option 5 is the part that goes past a normal result register. It does not store a second copy of the marks. Rank, averages, and remarks are calculated from the same array when the option is chosen.

**Merit order.** Students are ordered by total marks, highest first. Equal totals share a rank, and the next total takes the next open rank (1, 2, 2, 4). When totals match, the lower roll number is listed first. The `Above` column is the percentage of the class with a strictly lower total. A student tied with someone else is not counted as above that person.

**Class subject diagnosis.** The program averages every current subject. The subject with the lowest average is named the weak subject. If two averages match, the earlier subject in the list is chosen.

**Watch lists.** A student can appear on more than one list. The numbers below are the defaults. The settings menu replaces them.

| List | Rule |
| --- | --- |
| Passed overall, failed a subject | Grade is D or better, and at least one subject is below the pass mark (default 40) |
| Within the borderline window | The total is short of the next grade by 1 to the window (default 15 marks) |
| Uneven subject marks | Highest subject mark minus lowest subject mark is at least the uneven gap (default 25) |

**One remark.** Search and the insight report both print a single remark. The first matching rule is used, so a serious case is not hidden by a milder one:

1. Grade F: name every subject below the pass mark. With the defaults, an overall fail always has at least one, because 40 in every subject is already a total of 120 and a D. If the pass mark is lower, the remark instead says the student needs support to reach a pass.
2. Passed overall, with a subject below the pass mark.
3. Inside the borderline window.
4. Spread at or above the uneven gap: name the weakest subject and its mark.
5. Grade A with a spread under the consistent-A setting: consistent high performer.
6. Otherwise: steady performance across subjects.

The watch lists still show every matching flag. The remark keeps the screen to one sentence per student.

## 10. Processing

**Startup.** Load `settings.txt`, or create it with one class named Class 1. Then open that class's student file. Skip blank lines and lines that do not match the current subject count and mark ceiling. If the file is missing, the class starts empty.

**Add.** Refuse the record when the class is at its current limit, the roll number is not a positive integer, the roll number is already present, the name is empty or contains `|` or `=`, or any mark is outside 0 to the current maximum. Otherwise append the student and rewrite the records file.

**Display.** Menu option 2 asks whether to show the open class or every class. The open class is printed with the highest total first. Equal totals put the lower roll number first. Every class is printed in class-name order, and the students inside each class use that same mark order. An empty class is named and then marked as having no students. The open class stays open after the full sheet is printed.

**Search.** Read a roll number and scan the array. Print the matching row and that student's remark, or say that the roll number was not found.

**Academic insight.** If the class is empty, say so. Otherwise print the merit order, the subject averages, the three watch lists, and one remark per student. Nothing is written to the records file. The text uses the settings loaded at that moment.

**Settings.** Show or replace any rule in the table in section 8. A rejected value leaves the previous rule in place. A change that affects stored marks rewrites the records file as well.

**Statistics.** Walk the array once. Sum the percentages, count grades other than F, and remember the highest percentage. If two students tie, the one earlier in the array stays the topper. Print class size, average, pass count, fail count, and the topper's name, roll, percentage, and grade.

**Remove.** Find the roll number, shift every later record one place left, decrease the count, and rewrite the file.

**Exit.** Write the records file and `settings.txt`, then stop.

## 11. Validation

| Input | Accepted | Rejected |
| --- | --- | --- |
| Roll number | Positive whole number, not already stored | Empty, text, zero, negative, duplicate |
| Name | Non-empty text without `\|` or `=` | Empty name, or a name containing `\|` or `=` |
| Marks | Whole number from 0 to the current maximum, once per subject | Empty, text, below 0, above the maximum |
| Menu choice | 1 to 9 on the main menu, 1 to 6 for classes, 1 to 12 in settings | Empty, text, any other number |
| Class name | Unique text without `\|` or `=`, up to 31 characters | Empty, duplicate, or a name containing `\|` or `=` |
| Settings value | Inside the range in section 8 | Out of range, or a change that would contradict marks already stored |

A line in the file that fails these checks is ignored on load. The rest of the file is still read.

## 12. Build and run

From the project directory:

```bash
make
./student_result
```

`make` runs:

```bash
gcc -std=c23 -Wall -Wextra -Wpedantic -o student_result student_result.c
```

`make clean` deletes the compiled program. `students.txt` and `settings.txt` are created in the directory where the program is started. Both are listed in `.gitignore` because they are runtime data, not source.

## 13. Test run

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

The same six records were then kept in memory while the rules changed:

- The uneven gap was set to 5. Insight immediately treated a spread of 7 as uneven. Ada's remark changed from "Consistent high performer" to "Uneven performance; weakest subject is Mathematics (88)." Alan was listed as uneven as well. Grace's remark stayed the hidden subject failure, because that rule is checked first.
- A subject named Science was added, with 80 marks for every current student. The maximum total moved from 300 to 400, and grade A moved from 270 marks to 360. Ada's row changed from 275 (91.67%, A) to 355 (88.75%, B) without any of her original marks being edited.
- A students-per-class limit of 2 was rejected because 6 students were already stored.

**Named classes.** Class 1 held Ada Lovelace with marks 90, 91, and 92. A second class named CSE-A was added, and Alan Turing was stored there with marks 60, 61, and 62. The class list showed one student in each. Opening Class 1 displayed only Ada. After exit and a new launch, both names were still on file and Class 1 still held Ada. Alan remained in CSE-A's own file. Removing a class required the name to be typed again, and the last remaining class could not be removed.

The screenshots below are from a later test load of five classes, CSE-A, CSE-B, ECE-A, MECH-A, and CIVIL-A, with 70 students and five subjects in each class.

### Startup

The program opens CSE-A and lists every class on the main screen.

![Main menu after loading five classes](screenshots/01-main-menu.png)

### Switching class

Typing `MECH-A` at the prompt opens that class. The next screen shows MECH-A as the open class, with 70 students.

![Switching from CSE-A to MECH-A](screenshots/02-switch-class.png)

### Results for the open class

MECH-A is listed by total marks. Aarav Reddy, roll 4001, is first with 475 marks and grade A.

![MECH-A results sorted by marks](screenshots/03-class-results.png)

### Search across classes

While MECH-A is open, a search for roll 1001 reports that Aarav Sharma is in CSE-A.

![Search finds a student in another class](screenshots/04-search-other-class.png)

### Academic insight

The insight report for CSE-A ranks Aarav Sharma first, at 95.00% and grade A.

![Academic insight merit order for CSE-A](screenshots/05-academic-insight.png)

### All classes sorted by name

The full sheet starts with CIVIL-A, then continues through CSE-A, CSE-B, ECE-A, and MECH-A. Inside each class the highest total is first.

![All classes sorted by class name](screenshots/06-all-classes.png)

## 14. Limits

- Faculty can keep at most 20 named classes, and only one is open. A class cannot grow past 200 students, or past the students-per-class limit. The subject list cannot grow past 8.
- Student names are limited to 39 characters, and subject names to 23.
- There is no way to change one stored mark without removing and re-adding the student. Adding a subject can fill that new column for the whole class.
- The mark ceiling cannot be lowered below a mark that is already stored, and the class limit cannot be lowered below the current count.
- Each file is rewritten in full on save. A failure halfway through a write can leave a short file.
- Two copies of the program started in the same directory will overwrite each other's records and settings.
- The letter grade still uses the overall percentage. A subject below the pass mark changes the remark and the watch list, not the grade letter.
- The remark shows one rule even when a student matches more than one. The watch lists are the place to see every flag.

## 15. Possible extensions

- Edit marks for an existing roll number.
- Ask for confirmation before a subject or a student is removed.
- Write the file to a temporary name and rename it, so a failed save cannot wipe the previous data.

## 16. Conclusion

The program meets the problem statement for a faculty user. It keeps a list of named classes, and each class has its own students. Opening a class, adding a result, and running insight never mix two classes. The settings menu still makes the grading rules dynamic: subjects, grade cuts, the pass mark, and the insight thresholds are read from `settings.txt` and can be replaced while a class is open. The next result uses the new rules immediately. Input that is empty, non-numeric, out of range, or duplicated is rejected instead of being stored. The implementation stays inside the C standard library and builds with one compiler command.

## 17. Repository

Source, makefile, and this report:

https://github.com/TGvenomYT/student-result-system

| File | Purpose |
| --- | --- |
| `student_result.c` | The program |
| `Makefile` | Build and clean targets |
| `README.md` | Short build and grade notes |
| `REPORT.md` | This report |
| `.gitignore` | Leaves out the compiled binary, `students.txt`, and `settings.txt` |
