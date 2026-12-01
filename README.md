# Student Result Management System

A small C console program for a programming mini project. It stores student roll numbers, names, and subject marks, then computes the total, percentage, and letter grade. Academic insight ranks the class and writes a remark for a hidden subject failure, a total close to the next grade, or uneven marks. Subjects, grade cuts, and those insight rules can be changed from the settings menu while the program is running. Records are saved in `students.txt` and the rules in `settings.txt`.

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
2. Display results. Choose this class, highest marks first, or every class sorted by name. Inside a class, equal totals list the lower roll number first.
3. Search by roll number
4. Show class statistics
5. Academic insight
6. Remove a student
7. Classes
8. Settings
9. Exit and save

## Classes

The main screen lists every class. Type a class name, such as `CSE-B`, to open it. The name is not case sensitive. Menu option 7 adds, renames, or removes a class. Each class has its own students. A department can keep up to 20 classes. The first class is named Class 1.

1. Show every class and how many students it has
2. Open a class
3. Add a class by name
4. Rename a class
5. Remove a class by typing its name again

Only the open class is used by add, display, search, statistics, and insight. Opening another class saves the one that was open. The last class cannot be removed.

## Settings

Menu option 8 changes the rules without recompiling. The rules apply to every class. The first run writes `settings.txt`. Later runs load it.

| Setting | Default | Allowed |
| --- | --- | --- |
| Students per class | 100 | 1–200, and not below the number of students in the open class |
| Subjects | Programming, Mathematics, English | 1–8 names |
| Marks per subject | 100 | 1–1000, and not below a mark already stored |
| Grade A, B, C, D | 90, 75, 60, 40 | Descending percentages, A at most 100, D at least 1 |
| Subject pass mark | 40 | 0 to the marks per subject |
| Uneven gap | 25 | 1 to the marks per subject |
| Borderline window | 15 marks | 1 to the current maximum total |
| Consistent A spread | under 15 | 0 to the marks per subject |

Adding a subject asks for one mark to give every student already in the open class, then the maximum total grows. Removing a subject drops that column.

## Academic insight

Menu option 5 ranks the class by total. Students with the same total share a rank, and the lower roll number is listed first. The `Above` column is the share of the class with a lower total.

The class weak subject is the subject with the lowest average. Three watch lists use the current settings:

- passed overall, but a subject is below the subject pass mark
- within the borderline window of the next grade cut
- highest subject mark minus lowest subject mark is at least the uneven gap

Each student also gets one remark. The first matching rule wins: overall fail, hidden subject fail, inside the borderline window, uneven marks, consistent A, otherwise steady. Search prints that same remark under the result row.

## Grade scale

| Percentage | Grade |
| --- | --- |
| 90 and above | A |
| 75–89.99 | B |
| 60–74.99 | C |
| 40–59.99 | D |
| Below 40 | F |

With the default rules, marks for each subject must be a whole number from 0 to 100. Roll numbers must be unique and positive. The default class holds up to 100 students.
