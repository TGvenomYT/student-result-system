/*
 * Student Result Management System
 *
 * Problem: A department needs a small console program to record each
 * student's roll number, name, and marks in three subjects, then compute
 * the total, percentage, and grade. Staff must be able to look up a
 * student, see class statistics, remove a record, and keep the data in a
 * file so it is still there the next time the program runs.
 *
 * Academic insight ranks the class and writes one remark per student.
 * The remark flags an overall fail, a subject below 40 despite an overall
 * pass, a total within 15 marks of the next grade, or a spread of 25 or
 * more between the highest and lowest subject.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LEN 40
#define SUBJECTS 3
#define LINE_LEN 160
#define DATA_FILE "students.txt"
#define UNEVEN_GAP 25
#define BORDER_MARKS 15
#define SUBJECT_PASS 40

typedef struct {
    int roll;
    char name[NAME_LEN];
    int marks[SUBJECTS];
} Student;

static const char *SUBJECTS_NAMES[SUBJECTS] = {
    "Programming",
    "Mathematics",
    "English"
};

static Student students[MAX_STUDENTS];
static int student_count = 0;

static void trim_newline(char *text) {
    size_t length = strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
    }
}

static void read_line(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    if (strchr(buffer, '\n') == NULL) {
        int extra = getchar();
        while (extra != '\n' && extra != EOF) {
            extra = getchar();
        }
    }
    trim_newline(buffer);
}

static int read_int(const char *prompt, int *value) {
    char buffer[64];
    char *end = NULL;
    long parsed;

    read_line(prompt, buffer, sizeof buffer);
    if (buffer[0] == '\0') {
        return 0;
    }
    parsed = strtol(buffer, &end, 10);
    if (end == buffer || *end != '\0') {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

static int find_index(int roll) {
    int i;
    for (i = 0; i < student_count; i++) {
        if (students[i].roll == roll) {
            return i;
        }
    }
    return -1;
}

static int total_of(const Student *student) {
    int i;
    int total = 0;
    for (i = 0; i < SUBJECTS; i++) {
        total += student->marks[i];
    }
    return total;
}

static float percentage_of(const Student *student) {
    return (total_of(student) * 100.0f) / (SUBJECTS * 100.0f);
}

static char grade_of(const Student *student) {
    float percentage = percentage_of(student);
    if (percentage >= 90.0f) {
        return 'A';
    }
    if (percentage >= 75.0f) {
        return 'B';
    }
    if (percentage >= 60.0f) {
        return 'C';
    }
    if (percentage >= 40.0f) {
        return 'D';
    }
    return 'F';
}

static int save_records(void) {
    FILE *file = fopen(DATA_FILE, "w");
    int i;
    int subject;

    if (file == NULL) {
        printf("Could not open %s for writing.\n", DATA_FILE);
        return 0;
    }

    for (i = 0; i < student_count; i++) {
        fprintf(file, "%d|%s", students[i].roll, students[i].name);
        for (subject = 0; subject < SUBJECTS; subject++) {
            fprintf(file, "|%d", students[i].marks[subject]);
        }
        fprintf(file, "\n");
    }

    fclose(file);
    return 1;
}

static int parse_record(char *line, Student *student) {
    char *fields[1 + 1 + SUBJECTS];
    int field_count = 0;
    char *cursor = line;
    int subject;
    char *end = NULL;

    fields[field_count++] = cursor;
    while (*cursor != '\0' && field_count < 5) {
        if (*cursor == '|') {
            *cursor = '\0';
            fields[field_count++] = cursor + 1;
        }
        cursor++;
    }
    if (field_count != 5 || fields[1][0] == '\0') {
        return 0;
    }
    if (strchr(fields[1], '|') != NULL || strlen(fields[1]) >= NAME_LEN) {
        return 0;
    }

    student->roll = (int)strtol(fields[0], &end, 10);
    if (end == fields[0] || *end != '\0' || student->roll <= 0) {
        return 0;
    }
    strncpy(student->name, fields[1], NAME_LEN - 1);
    student->name[NAME_LEN - 1] = '\0';

    for (subject = 0; subject < SUBJECTS; subject++) {
        end = NULL;
        student->marks[subject] = (int)strtol(fields[2 + subject], &end, 10);
        if (end == fields[2 + subject] || *end != '\0' ||
            student->marks[subject] < 0 || student->marks[subject] > 100) {
            return 0;
        }
    }
    return 1;
}

static void load_records(void) {
    FILE *file = fopen(DATA_FILE, "r");
    char line[LINE_LEN];

    student_count = 0;
    if (file == NULL) {
        return;
    }

    while (fgets(line, sizeof line, file) != NULL && student_count < MAX_STUDENTS) {
        Student student;
        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        if (parse_record(line, &student)) {
            students[student_count++] = student;
        }
    }
    fclose(file);
}

static void print_student(const Student *student) {
    printf("%-6d %-20s %6d %6d %6d %7d %8.2f %7c\n",
           student->roll,
           student->name,
           student->marks[0],
           student->marks[1],
           student->marks[2],
           total_of(student),
           percentage_of(student),
           grade_of(student));
}

static void print_header(void) {
    printf("\n%-6s %-20s %6s %6s %6s %7s %8s %7s\n",
           "Roll", "Name", "Prog", "Math", "Eng", "Total", "Percent", "Grade");
    printf("-------------------------------------------------------------------------------\n");
}

static void add_student(void) {
    Student student;
    int subject;

    if (student_count >= MAX_STUDENTS) {
        printf("The record list is full (%d students).\n", MAX_STUDENTS);
        return;
    }

    if (!read_int("Roll number: ", &student.roll) || student.roll <= 0) {
        printf("Roll number must be a positive whole number.\n");
        return;
    }
    if (find_index(student.roll) >= 0) {
        printf("Roll number %d is already stored.\n", student.roll);
        return;
    }

    read_line("Student name: ", student.name, sizeof student.name);
    if (student.name[0] == '\0' || strchr(student.name, '|') != NULL) {
        printf("Name cannot be empty or contain '|'.\n");
        return;
    }

    for (subject = 0; subject < SUBJECTS; subject++) {
        char prompt[64];
        snprintf(prompt, sizeof prompt, "%s marks (0-100): ", SUBJECTS_NAMES[subject]);
        if (!read_int(prompt, &student.marks[subject]) ||
            student.marks[subject] < 0 || student.marks[subject] > 100) {
            printf("Marks must be a whole number from 0 to 100.\n");
            return;
        }
    }

    students[student_count++] = student;
    if (save_records()) {
        printf("Saved %s. Total %d, percentage %.2f, grade %c.\n",
               student.name,
               total_of(&student),
               percentage_of(&student),
               grade_of(&student));
    }
}

static void display_all(void) {
    int i;
    if (student_count == 0) {
        printf("No student records yet.\n");
        return;
    }
    print_header();
    for (i = 0; i < student_count; i++) {
        print_student(&students[i]);
    }
    printf("\n%d student(s) on record.\n", student_count);
}

static int mark_spread(const Student *student) {
    int lowest = student->marks[0];
    int highest = student->marks[0];
    int subject;

    for (subject = 1; subject < SUBJECTS; subject++) {
        if (student->marks[subject] < lowest) {
            lowest = student->marks[subject];
        }
        if (student->marks[subject] > highest) {
            highest = student->marks[subject];
        }
    }
    return highest - lowest;
}

static int weakest_subject(const Student *student) {
    int weakest = 0;
    int subject;

    for (subject = 1; subject < SUBJECTS; subject++) {
        if (student->marks[subject] < student->marks[weakest]) {
            weakest = subject;
        }
    }
    return weakest;
}

static int subjects_under_pass(const Student *student, int indexes[]) {
    int count = 0;
    int subject;

    for (subject = 0; subject < SUBJECTS; subject++) {
        if (student->marks[subject] < SUBJECT_PASS) {
            indexes[count++] = subject;
        }
    }
    return count;
}

static void print_subject_list(const int indexes[], int count) {
    int i;

    for (i = 0; i < count; i++) {
        if (i > 0 && i == count - 1) {
            printf(" and ");
        } else if (i > 0) {
            printf(", ");
        }
        printf("%s", SUBJECTS_NAMES[indexes[i]]);
    }
}

static int marks_to_next_grade(const Student *student, char *next_grade) {
    static const int cuts[] = {120, 180, 225, 270};
    static const char grades[] = {'D', 'C', 'B', 'A'};
    int total = total_of(student);
    int i;

    for (i = 0; i < 4; i++) {
        if (total < cuts[i]) {
            *next_grade = grades[i];
            return cuts[i] - total;
        }
    }
    *next_grade = 'A';
    return 0;
}

static void print_remark(const Student *student) {
    int failed[SUBJECTS];
    int failed_count = subjects_under_pass(student, failed);
    char next_grade = 'A';
    int gap = marks_to_next_grade(student, &next_grade);

    printf("  Remark: ");
    if (grade_of(student) == 'F') {
        printf("Needs support in ");
        print_subject_list(failed, failed_count);
        printf(".\n");
        return;
    }
    if (failed_count > 0) {
        printf("Passed overall, but below 40 in ");
        print_subject_list(failed, failed_count);
        printf(".\n");
        return;
    }
    if (gap > 0 && gap <= BORDER_MARKS) {
        printf("%d mark(s) short of grade %c.\n", gap, next_grade);
        return;
    }
    if (mark_spread(student) >= UNEVEN_GAP) {
        int weakest = weakest_subject(student);
        printf("Uneven performance; weakest subject is %s (%d).\n",
               SUBJECTS_NAMES[weakest],
               student->marks[weakest]);
        return;
    }
    if (grade_of(student) == 'A' && mark_spread(student) < 15) {
        printf("Consistent high performer.\n");
        return;
    }
    printf("Steady performance across subjects.\n");
}

static int is_weaker(int left, int right) {
    int left_total = total_of(&students[left]);
    int right_total = total_of(&students[right]);

    if (left_total != right_total) {
        return left_total < right_total;
    }
    return students[left].roll > students[right].roll;
}

static void order_by_merit(int order[]) {
    int i;
    int j;

    for (i = 0; i < student_count; i++) {
        order[i] = i;
    }
    for (i = 1; i < student_count; i++) {
        int key = order[i];
        j = i - 1;
        while (j >= 0 && is_weaker(order[j], key)) {
            order[j + 1] = order[j];
            j--;
        }
        order[j + 1] = key;
    }
}

static int students_below(int index) {
    int below = 0;
    int i;
    int total = total_of(&students[index]);

    for (i = 0; i < student_count; i++) {
        if (total_of(&students[i]) < total) {
            below++;
        }
    }
    return below;
}

static void print_merit_order(void) {
    int order[MAX_STUDENTS];
    int i;
    int rank = 1;

    order_by_merit(order);
    printf("\nMerit order\n");
    printf("%-6s %-6s %-20s %8s %7s %10s\n",
           "Rank", "Roll", "Name", "Percent", "Grade", "Above");
    for (i = 0; i < student_count; i++) {
        int index = order[i];
        if (i > 0 &&
            total_of(&students[index]) != total_of(&students[order[i - 1]])) {
            rank = i + 1;
        }
        printf("%-6d %-6d %-20s %7.2f%% %7c %9.1f%%\n",
               rank,
               students[index].roll,
               students[index].name,
               percentage_of(&students[index]),
               grade_of(&students[index]),
               (100.0f * students_below(index)) / student_count);
    }
    printf("Above is the share of the class with a lower total.\n");
}

static void print_subject_diagnosis(void) {
    int subject_total[SUBJECTS] = {0, 0, 0};
    int weakest = 0;
    int student;
    int subject;

    for (student = 0; student < student_count; student++) {
        for (subject = 0; subject < SUBJECTS; subject++) {
            subject_total[subject] += students[student].marks[subject];
        }
    }

    printf("\nClass subject averages\n");
    for (subject = 0; subject < SUBJECTS; subject++) {
        float average = (float)subject_total[subject] / student_count;
        printf("  %-14s %6.2f\n", SUBJECTS_NAMES[subject], average);
        if (subject_total[subject] < subject_total[weakest]) {
            weakest = subject;
        }
    }
    printf("Weakest subject in the class: %s.\n", SUBJECTS_NAMES[weakest]);
}

static void print_watch_line(const char *label, int (*matches)(const Student *)) {
    int i;
    int found = 0;

    printf("\n%s\n", label);
    for (i = 0; i < student_count; i++) {
        if (matches(&students[i])) {
            printf("  %s (roll %d)\n", students[i].name, students[i].roll);
            found = 1;
        }
    }
    if (!found) {
        printf("  None.\n");
    }
}

static int hidden_subject_fail(const Student *student) {
    int failed[SUBJECTS];
    return grade_of(student) != 'F' && subjects_under_pass(student, failed) > 0;
}

static int near_next_grade(const Student *student) {
    char next_grade = 'A';
    int gap = marks_to_next_grade(student, &next_grade);
    return gap > 0 && gap <= BORDER_MARKS;
}

static int uneven_performance(const Student *student) {
    return mark_spread(student) >= UNEVEN_GAP;
}

static void show_insights(void) {
    int i;

    if (student_count == 0) {
        printf("No student records yet.\n");
        return;
    }

    printf("\nAcademic insight\n");
    printf("A subject below 40 is a subject fail. A spread of %d or more is uneven.\n",
           UNEVEN_GAP);
    printf("Within %d marks of the next grade cut counts as borderline.\n",
           BORDER_MARKS);

    print_merit_order();
    print_subject_diagnosis();
    print_watch_line("Passed overall, failed a subject", hidden_subject_fail);
    print_watch_line("Within 15 marks of the next grade", near_next_grade);
    print_watch_line("Uneven subject marks", uneven_performance);

    printf("\nRemarks\n");
    for (i = 0; i < student_count; i++) {
        printf("%s (roll %d, grade %c)\n",
               students[i].name,
               students[i].roll,
               grade_of(&students[i]));
        print_remark(&students[i]);
    }
}

static void search_student(void) {
    int roll;
    int index;

    if (!read_int("Roll number to search: ", &roll)) {
        printf("Enter a numeric roll number.\n");
        return;
    }
    index = find_index(roll);
    if (index < 0) {
        printf("No student found with roll number %d.\n", roll);
        return;
    }
    print_header();
    print_student(&students[index]);
    print_remark(&students[index]);
}

static void show_statistics(void) {
    int i;
    int pass_count = 0;
    int top_index = 0;
    float percentage_sum = 0.0f;

    if (student_count == 0) {
        printf("No student records yet.\n");
        return;
    }

    for (i = 0; i < student_count; i++) {
        float percentage = percentage_of(&students[i]);
        percentage_sum += percentage;
        if (grade_of(&students[i]) != 'F') {
            pass_count++;
        }
        if (percentage > percentage_of(&students[top_index])) {
            top_index = i;
        }
    }

    printf("\nClass size:        %d\n", student_count);
    printf("Class average:     %.2f%%\n", percentage_sum / student_count);
    printf("Passed (D or above): %d\n", pass_count);
    printf("Failed:            %d\n", student_count - pass_count);
    printf("Topper:            %s (roll %d, %.2f%%, grade %c)\n",
           students[top_index].name,
           students[top_index].roll,
           percentage_of(&students[top_index]),
           grade_of(&students[top_index]));
}

static void remove_student(void) {
    int roll;
    int index;
    int i;

    if (!read_int("Roll number to remove: ", &roll)) {
        printf("Enter a numeric roll number.\n");
        return;
    }
    index = find_index(roll);
    if (index < 0) {
        printf("No student found with roll number %d.\n", roll);
        return;
    }

    printf("Removed %s (roll %d).\n", students[index].name, students[index].roll);
    for (i = index; i < student_count - 1; i++) {
        students[i] = students[i + 1];
    }
    student_count--;
    save_records();
}

static void print_menu(void) {
    printf("\nStudent Result Management System\n");
    printf("1. Add student\n");
    printf("2. Display all results\n");
    printf("3. Search by roll number\n");
    printf("4. Class statistics\n");
    printf("5. Academic insight\n");
    printf("6. Remove student\n");
    printf("7. Exit\n");
}

int main(void) {
    int choice = 0;

    load_records();
    printf("Loaded %d student record(s) from %s.\n", student_count, DATA_FILE);

    while (choice != 7) {
        print_menu();
        if (!read_int("Choose an option: ", &choice)) {
            printf("Choose a number from the menu.\n");
            continue;
        }
        switch (choice) {
        case 1:
            add_student();
            break;
        case 2:
            display_all();
            break;
        case 3:
            search_student();
            break;
        case 4:
            show_statistics();
            break;
        case 5:
            show_insights();
            break;
        case 6:
            remove_student();
            break;
        case 7:
            if (save_records()) {
                printf("Records saved to %s. Goodbye.\n", DATA_FILE);
            }
            break;
        default:
            printf("Choose a number from 1 to 7.\n");
            break;
        }
    }
    return 0;
}
