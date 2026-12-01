/*
 * Student Result Management System
 *
 * Staff record roll numbers, names, and subject marks, then compute the
 * total, percentage, and grade. Academic insight ranks the class and writes
 * one remark per student.
 *
 * The grading rules are not fixed in the program. A settings menu can change
 * the class size, the subjects, the mark ceiling, the grade percentages, the
 * subject pass mark, and the insight thresholds while the program is running.
 * Those choices are saved in settings.txt and used on the next launch.
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAP_STUDENTS 200
#define CAP_SUBJECTS 8
#define NAME_LEN 40
#define SUBJECT_NAME_LEN 24
#define FILE_NAME_LEN 40
#define LINE_LEN 512
#define SETTINGS_FILE "settings.txt"

typedef struct {
    int max_students;
    int subject_count;
    char subject_names[CAP_SUBJECTS][SUBJECT_NAME_LEN];
    int max_marks;
    int grade_cut[4];
    int subject_pass;
    int uneven_gap;
    int border_marks;
    int consistent_spread;
    char records_file[FILE_NAME_LEN];
} Settings;

typedef struct {
    int roll;
    char name[NAME_LEN];
    int marks[CAP_SUBJECTS];
} Student;

static Settings settings;
static Student students[CAP_STUDENTS];
static int student_count = 0;

static void trim_newline(char *text) {
    size_t length = strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
    }
}

static void copy_text(char *dest, size_t size, const char *src) {
    size_t i = 0;
    if (size == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < size) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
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

static int valid_label(const char *text, size_t limit) {
    return text[0] != '\0' &&
           strlen(text) < limit &&
           strchr(text, '|') == NULL &&
           strchr(text, '=') == NULL;
}

static int valid_filename(const char *name) {
    size_t i;
    size_t length = strlen(name);

    if (length == 0 || length >= FILE_NAME_LEN || name[0] == '.') {
        return 0;
    }
    if (strcmp(name, SETTINGS_FILE) == 0) {
        return 0;
    }
    for (i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)name[i];
        if (!isalnum(ch) && ch != '.' && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

static int grade_order_ok(const int cuts[]) {
    return cuts[0] <= 100 &&
           cuts[0] > cuts[1] &&
           cuts[1] > cuts[2] &&
           cuts[2] > cuts[3] &&
           cuts[3] >= 1;
}

static int max_total(void) {
    return settings.subject_count * settings.max_marks;
}

static void set_defaults(void) {
    memset(&settings, 0, sizeof settings);
    settings.max_students = 100;
    settings.subject_count = 3;
    copy_text(settings.subject_names[0], SUBJECT_NAME_LEN, "Programming");
    copy_text(settings.subject_names[1], SUBJECT_NAME_LEN, "Mathematics");
    copy_text(settings.subject_names[2], SUBJECT_NAME_LEN, "English");
    settings.max_marks = 100;
    settings.grade_cut[0] = 90;
    settings.grade_cut[1] = 75;
    settings.grade_cut[2] = 60;
    settings.grade_cut[3] = 40;
    settings.subject_pass = 40;
    settings.uneven_gap = 25;
    settings.border_marks = 15;
    settings.consistent_spread = 15;
    copy_text(settings.records_file, FILE_NAME_LEN, "students.txt");
}

static int settings_ok(const Settings *candidate) {
    int i;
    int ceiling;

    if (candidate->max_students < 1 || candidate->max_students > CAP_STUDENTS) {
        return 0;
    }
    if (candidate->subject_count < 1 || candidate->subject_count > CAP_SUBJECTS) {
        return 0;
    }
    if (candidate->max_marks < 1 || candidate->max_marks > 1000) {
        return 0;
    }
    if (!grade_order_ok(candidate->grade_cut)) {
        return 0;
    }
    if (candidate->subject_pass < 0 || candidate->subject_pass > candidate->max_marks) {
        return 0;
    }
    if (candidate->uneven_gap < 1 || candidate->uneven_gap > candidate->max_marks) {
        return 0;
    }
    if (candidate->consistent_spread < 0 ||
        candidate->consistent_spread > candidate->max_marks) {
        return 0;
    }
    ceiling = candidate->subject_count * candidate->max_marks;
    if (candidate->border_marks < 1 || candidate->border_marks > ceiling) {
        return 0;
    }
    if (!valid_filename(candidate->records_file)) {
        return 0;
    }
    for (i = 0; i < candidate->subject_count; i++) {
        int j;
        if (!valid_label(candidate->subject_names[i], SUBJECT_NAME_LEN)) {
            return 0;
        }
        for (j = 0; j < i; j++) {
            if (strcmp(candidate->subject_names[i], candidate->subject_names[j]) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

static int save_settings(void) {
    FILE *file = fopen(SETTINGS_FILE, "w");
    int i;

    if (file == NULL) {
        printf("Could not open %s for writing.\n", SETTINGS_FILE);
        return 0;
    }
    fprintf(file, "max_students=%d\n", settings.max_students);
    fprintf(file, "subject_count=%d\n", settings.subject_count);
    for (i = 0; i < settings.subject_count; i++) {
        fprintf(file, "subject%d=%s\n", i + 1, settings.subject_names[i]);
    }
    fprintf(file, "max_marks=%d\n", settings.max_marks);
    fprintf(file, "grade_a=%d\n", settings.grade_cut[0]);
    fprintf(file, "grade_b=%d\n", settings.grade_cut[1]);
    fprintf(file, "grade_c=%d\n", settings.grade_cut[2]);
    fprintf(file, "grade_d=%d\n", settings.grade_cut[3]);
    fprintf(file, "subject_pass=%d\n", settings.subject_pass);
    fprintf(file, "uneven_gap=%d\n", settings.uneven_gap);
    fprintf(file, "border_marks=%d\n", settings.border_marks);
    fprintf(file, "consistent_spread=%d\n", settings.consistent_spread);
    fprintf(file, "records_file=%s\n", settings.records_file);
    fclose(file);
    return 1;
}

static int assign_int(const char *value, int *slot) {
    char *end = NULL;
    long parsed = strtol(value, &end, 10);
    if (end == value || *end != '\0') {
        return 0;
    }
    *slot = (int)parsed;
    return 1;
}

static void load_settings(void) {
    FILE *file;
    char line[LINE_LEN];
    Settings next;

    set_defaults();
    file = fopen(SETTINGS_FILE, "r");
    if (file == NULL) {
        save_settings();
        printf("Created %s with the default rules.\n", SETTINGS_FILE);
        return;
    }

    next = settings;
    while (fgets(line, sizeof line, file) != NULL) {
        char *key;
        char *value;
        char *equals;

        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        equals = strchr(line, '=');
        if (equals == NULL || equals == line) {
            continue;
        }
        *equals = '\0';
        key = line;
        value = equals + 1;

        if (strcmp(key, "max_students") == 0) {
            assign_int(value, &next.max_students);
        } else if (strcmp(key, "subject_count") == 0) {
            assign_int(value, &next.subject_count);
        } else if (strncmp(key, "subject", 7) == 0 && isdigit((unsigned char)key[7])) {
            int index = atoi(key + 7) - 1;
            if (index >= 0 && index < CAP_SUBJECTS) {
                copy_text(next.subject_names[index], SUBJECT_NAME_LEN, value);
            }
        } else if (strcmp(key, "max_marks") == 0) {
            assign_int(value, &next.max_marks);
        } else if (strcmp(key, "grade_a") == 0) {
            assign_int(value, &next.grade_cut[0]);
        } else if (strcmp(key, "grade_b") == 0) {
            assign_int(value, &next.grade_cut[1]);
        } else if (strcmp(key, "grade_c") == 0) {
            assign_int(value, &next.grade_cut[2]);
        } else if (strcmp(key, "grade_d") == 0) {
            assign_int(value, &next.grade_cut[3]);
        } else if (strcmp(key, "subject_pass") == 0) {
            assign_int(value, &next.subject_pass);
        } else if (strcmp(key, "uneven_gap") == 0) {
            assign_int(value, &next.uneven_gap);
        } else if (strcmp(key, "border_marks") == 0) {
            assign_int(value, &next.border_marks);
        } else if (strcmp(key, "consistent_spread") == 0) {
            assign_int(value, &next.consistent_spread);
        } else if (strcmp(key, "records_file") == 0) {
            copy_text(next.records_file, FILE_NAME_LEN, value);
        }
    }
    fclose(file);

    if (!settings_ok(&next)) {
        printf("Ignored %s because a value was out of range. Defaults are in use.\n",
               SETTINGS_FILE);
        save_settings();
        return;
    }
    settings = next;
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
    for (i = 0; i < settings.subject_count; i++) {
        total += student->marks[i];
    }
    return total;
}

static float percentage_of(const Student *student) {
    return (total_of(student) * 100.0f) / max_total();
}

static int total_for_percent(int percent) {
    return (percent * max_total() + 99) / 100;
}

static char grade_of(const Student *student) {
    int total = total_of(student);
    if (total >= total_for_percent(settings.grade_cut[0])) {
        return 'A';
    }
    if (total >= total_for_percent(settings.grade_cut[1])) {
        return 'B';
    }
    if (total >= total_for_percent(settings.grade_cut[2])) {
        return 'C';
    }
    if (total >= total_for_percent(settings.grade_cut[3])) {
        return 'D';
    }
    return 'F';
}

static int save_records(void) {
    FILE *file = fopen(settings.records_file, "w");
    int i;
    int subject;

    if (file == NULL) {
        printf("Could not open %s for writing.\n", settings.records_file);
        return 0;
    }
    for (i = 0; i < student_count; i++) {
        fprintf(file, "%d|%s", students[i].roll, students[i].name);
        for (subject = 0; subject < settings.subject_count; subject++) {
            fprintf(file, "|%d", students[i].marks[subject]);
        }
        fprintf(file, "\n");
    }
    fclose(file);
    return 1;
}

static int parse_record(char *line, Student *student) {
    char *fields[2 + CAP_SUBJECTS];
    int expected = 2 + settings.subject_count;
    int field_count = 0;
    char *cursor = line;
    int subject;
    char *end = NULL;

    memset(student, 0, sizeof *student);
    fields[field_count++] = cursor;
    while (*cursor != '\0' && field_count < expected) {
        if (*cursor == '|') {
            *cursor = '\0';
            fields[field_count++] = cursor + 1;
        }
        cursor++;
    }
    if (field_count != expected || !valid_label(fields[1], NAME_LEN)) {
        return 0;
    }

    student->roll = (int)strtol(fields[0], &end, 10);
    if (end == fields[0] || *end != '\0' || student->roll <= 0) {
        return 0;
    }
    copy_text(student->name, NAME_LEN, fields[1]);

    for (subject = 0; subject < settings.subject_count; subject++) {
        end = NULL;
        student->marks[subject] = (int)strtol(fields[2 + subject], &end, 10);
        if (end == fields[2 + subject] || *end != '\0' ||
            student->marks[subject] < 0 ||
            student->marks[subject] > settings.max_marks) {
            return 0;
        }
    }
    return 1;
}

static void load_records(void) {
    FILE *file = fopen(settings.records_file, "r");
    char line[LINE_LEN];
    int skipped = 0;

    student_count = 0;
    if (file == NULL) {
        return;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        Student student;
        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        if (student_count >= settings.max_students || !parse_record(line, &student)) {
            skipped++;
            continue;
        }
        students[student_count++] = student;
    }
    fclose(file);
    if (skipped > 0) {
        printf("Skipped %d line(s) in %s that do not match the current settings.\n",
               skipped, settings.records_file);
    }
}

static void print_header(void) {
    int subject;
    int width = 29 + settings.subject_count * 9 + 25;
    int i;

    printf("\n%-6s %-20s", "Roll", "Name");
    for (subject = 0; subject < settings.subject_count; subject++) {
        printf(" %8.8s", settings.subject_names[subject]);
    }
    printf(" %7s %8s %7s\n", "Total", "Percent", "Grade");
    for (i = 0; i < width; i++) {
        putchar('-');
    }
    putchar('\n');
}

static void print_student(const Student *student) {
    int subject;

    printf("%-6d %-20.20s", student->roll, student->name);
    for (subject = 0; subject < settings.subject_count; subject++) {
        printf(" %8d", student->marks[subject]);
    }
    printf(" %7d %8.2f %7c\n",
           total_of(student),
           percentage_of(student),
           grade_of(student));
}

static void add_student(void) {
    Student student;
    int subject;

    memset(&student, 0, sizeof student);
    if (student_count >= settings.max_students) {
        printf("The record list is full (%d students).\n", settings.max_students);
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
    if (!valid_label(student.name, NAME_LEN)) {
        printf("Name cannot be empty or contain '|' or '='.\n");
        return;
    }

    for (subject = 0; subject < settings.subject_count; subject++) {
        char prompt[80];
        snprintf(prompt, sizeof prompt, "%s marks (0-%d): ",
                 settings.subject_names[subject], settings.max_marks);
        if (!read_int(prompt, &student.marks[subject]) ||
            student.marks[subject] < 0 ||
            student.marks[subject] > settings.max_marks) {
            printf("Marks must be a whole number from 0 to %d.\n", settings.max_marks);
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

    for (subject = 1; subject < settings.subject_count; subject++) {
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

    for (subject = 1; subject < settings.subject_count; subject++) {
        if (student->marks[subject] < student->marks[weakest]) {
            weakest = subject;
        }
    }
    return weakest;
}

static int subjects_under_pass(const Student *student, int indexes[]) {
    int count = 0;
    int subject;

    for (subject = 0; subject < settings.subject_count; subject++) {
        if (student->marks[subject] < settings.subject_pass) {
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
        printf("%s", settings.subject_names[indexes[i]]);
    }
}

static int marks_to_next_grade(const Student *student, char *next_grade) {
    static const char letters[] = {'A', 'B', 'C', 'D'};
    int total = total_of(student);
    int i;

    for (i = 3; i >= 0; i--) {
        int need = total_for_percent(settings.grade_cut[i]);
        if (total < need) {
            *next_grade = letters[i];
            return need - total;
        }
    }
    *next_grade = 'A';
    return 0;
}

static void print_remark(const Student *student) {
    int failed[CAP_SUBJECTS];
    int failed_count = subjects_under_pass(student, failed);
    char next_grade = 'A';
    int gap = marks_to_next_grade(student, &next_grade);

    printf("  Remark: ");
    if (grade_of(student) == 'F') {
        if (failed_count == 0) {
            printf("Needs support to reach a pass.\n");
        } else {
            printf("Needs support in ");
            print_subject_list(failed, failed_count);
            printf(".\n");
        }
        return;
    }
    if (failed_count > 0) {
        printf("Passed overall, but below %d in ", settings.subject_pass);
        print_subject_list(failed, failed_count);
        printf(".\n");
        return;
    }
    if (gap > 0 && gap <= settings.border_marks) {
        printf("%d mark(s) short of grade %c.\n", gap, next_grade);
        return;
    }
    if (mark_spread(student) >= settings.uneven_gap) {
        int weakest = weakest_subject(student);
        printf("Uneven performance; weakest subject is %s (%d).\n",
               settings.subject_names[weakest],
               student->marks[weakest]);
        return;
    }
    if (grade_of(student) == 'A' && mark_spread(student) < settings.consistent_spread) {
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
    int order[CAP_STUDENTS];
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
        printf("%-6d %-6d %-20.20s %7.2f%% %7c %9.1f%%\n",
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
    int subject_total[CAP_SUBJECTS];
    int weakest = 0;
    int student;
    int subject;

    for (subject = 0; subject < settings.subject_count; subject++) {
        subject_total[subject] = 0;
    }
    for (student = 0; student < student_count; student++) {
        for (subject = 0; subject < settings.subject_count; subject++) {
            subject_total[subject] += students[student].marks[subject];
        }
    }

    printf("\nClass subject averages\n");
    for (subject = 0; subject < settings.subject_count; subject++) {
        float average = (float)subject_total[subject] / student_count;
        printf("  %-20s %6.2f\n", settings.subject_names[subject], average);
        if (subject_total[subject] < subject_total[weakest]) {
            weakest = subject;
        }
    }
    printf("Weakest subject in the class: %s.\n", settings.subject_names[weakest]);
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
    int failed[CAP_SUBJECTS];
    return grade_of(student) != 'F' && subjects_under_pass(student, failed) > 0;
}

static int near_next_grade(const Student *student) {
    char next_grade = 'A';
    int gap = marks_to_next_grade(student, &next_grade);
    return gap > 0 && gap <= settings.border_marks;
}

static int uneven_performance(const Student *student) {
    return mark_spread(student) >= settings.uneven_gap;
}

static void show_insights(void) {
    int i;

    if (student_count == 0) {
        printf("No student records yet.\n");
        return;
    }

    printf("\nAcademic insight\n");
    printf("A subject below %d is a subject fail. A spread of %d or more is uneven.\n",
           settings.subject_pass, settings.uneven_gap);
    printf("Within %d marks of the next grade cut counts as borderline.\n",
           settings.border_marks);

    print_merit_order();
    print_subject_diagnosis();
    print_watch_line("Passed overall, failed a subject", hidden_subject_fail);
    print_watch_line("Within the borderline window", near_next_grade);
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

    printf("\nClass size:          %d\n", student_count);
    printf("Class limit:         %d\n", settings.max_students);
    printf("Class average:       %.2f%%\n", percentage_sum / student_count);
    printf("Passed:              %d\n", pass_count);
    printf("Failed:              %d\n", student_count - pass_count);
    printf("Topper:              %s (roll %d, %.2f%%, grade %c)\n",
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

static int highest_stored_mark(void) {
    int highest = 0;
    int student;
    int subject;

    for (student = 0; student < student_count; student++) {
        for (subject = 0; subject < settings.subject_count; subject++) {
            if (students[student].marks[subject] > highest) {
                highest = students[student].marks[subject];
            }
        }
    }
    return highest;
}

static int subject_name_taken(const char *name, int except) {
    int i;
    for (i = 0; i < settings.subject_count; i++) {
        if (i != except && strcmp(settings.subject_names[i], name) == 0) {
            return 1;
        }
    }
    return 0;
}

static void list_subjects(void) {
    int i;
    for (i = 0; i < settings.subject_count; i++) {
        printf("  %d. %s\n", i + 1, settings.subject_names[i]);
    }
}

static int read_subject_index(const char *prompt) {
    int choice;
    if (!read_int(prompt, &choice) || choice < 1 || choice > settings.subject_count) {
        printf("Choose a subject number from the list.\n");
        return -1;
    }
    return choice - 1;
}

static void show_settings(void) {
    static const char letters[] = {'A', 'B', 'C', 'D'};
    int i;

    printf("\nCurrent settings\n");
    printf("Class size limit:     %d (memory ceiling %d)\n",
           settings.max_students, CAP_STUDENTS);
    printf("Marks per subject:    %d\n", settings.max_marks);
    printf("Maximum total:        %d\n", max_total());
    printf("Subjects:\n");
    list_subjects();
    for (i = 0; i < 4; i++) {
        printf("Grade %c at:           %d%% (%d marks)\n",
               letters[i],
               settings.grade_cut[i],
               total_for_percent(settings.grade_cut[i]));
    }
    printf("Subject pass mark:    %d\n", settings.subject_pass);
    printf("Uneven gap:           %d\n", settings.uneven_gap);
    printf("Borderline window:    %d mark(s)\n", settings.border_marks);
    printf("Consistent A spread:  under %d\n", settings.consistent_spread);
    printf("Records file:         %s\n", settings.records_file);
}

static void edit_class_limit(void) {
    int value;
    if (!read_int("New class size limit: ", &value)) {
        printf("No change.\n");
        return;
    }
    if (value < student_count) {
        printf("%d students are already stored. Remove some before lowering the limit.\n",
               student_count);
        return;
    }
    if (value < 1 || value > CAP_STUDENTS) {
        printf("Enter a limit from 1 to %d.\n", CAP_STUDENTS);
        return;
    }
    settings.max_students = value;
    save_settings();
    printf("Class size limit is now %d.\n", value);
}

static void edit_max_marks(void) {
    int value;
    int ceiling;

    if (!read_int("New marks per subject: ", &value)) {
        printf("No change.\n");
        return;
    }
    if (value < 1 || value > 1000) {
        printf("Enter a maximum from 1 to 1000.\n");
        return;
    }
    if (value < highest_stored_mark()) {
        printf("A stored mark is above %d. Remove or replace that record first.\n", value);
        return;
    }
    if (value < settings.subject_pass || value < settings.uneven_gap ||
        value < settings.consistent_spread) {
        printf("Lower the pass mark, uneven gap, or consistent spread first.\n");
        return;
    }
    ceiling = settings.subject_count * value;
    if (settings.border_marks > ceiling) {
        printf("Lower the borderline window first. It cannot exceed the new total of %d.\n",
               ceiling);
        return;
    }
    settings.max_marks = value;
    save_settings();
    printf("Each subject is now marked out of %d.\n", value);
}

static void edit_grade_cuts(void) {
    int cuts[4];
    static const char letters[] = {'A', 'B', 'C', 'D'};
    int i;

    printf("Current cuts: A %d, B %d, C %d, D %d.\n",
           settings.grade_cut[0], settings.grade_cut[1],
           settings.grade_cut[2], settings.grade_cut[3]);
    for (i = 0; i < 4; i++) {
        char prompt[64];
        snprintf(prompt, sizeof prompt, "Grade %c at or above (percent): ", letters[i]);
        if (!read_int(prompt, &cuts[i])) {
            printf("No change.\n");
            return;
        }
    }
    if (!grade_order_ok(cuts)) {
        printf("Enter four descending percentages, with A at most 100 and D at least 1.\n");
        return;
    }
    memcpy(settings.grade_cut, cuts, sizeof cuts);
    save_settings();
    printf("Grade cuts updated.\n");
}

static void edit_subject_pass(void) {
    int value;
    if (!read_int("Subject pass mark: ", &value)) {
        printf("No change.\n");
        return;
    }
    if (value < 0 || value > settings.max_marks) {
        printf("Enter a mark from 0 to %d.\n", settings.max_marks);
        return;
    }
    settings.subject_pass = value;
    save_settings();
    printf("A subject below %d is now a subject fail.\n", value);
}

static void edit_uneven_gap(void) {
    int value;
    if (!read_int("Uneven when the spread is at least: ", &value)) {
        printf("No change.\n");
        return;
    }
    if (value < 1 || value > settings.max_marks) {
        printf("Enter a gap from 1 to %d.\n", settings.max_marks);
        return;
    }
    settings.uneven_gap = value;
    save_settings();
    printf("Uneven gap is now %d.\n", value);
}

static void edit_border(void) {
    int value;
    int ceiling = max_total();
    if (!read_int("Borderline within how many marks: ", &value)) {
        printf("No change.\n");
        return;
    }
    if (value < 1 || value > ceiling) {
        printf("Enter a window from 1 to %d.\n", ceiling);
        return;
    }
    settings.border_marks = value;
    save_settings();
    printf("Borderline window is now %d mark(s).\n", value);
}

static void edit_consistent_spread(void) {
    int value;
    if (!read_int("Grade A is consistent when the spread is under: ", &value)) {
        printf("No change.\n");
        return;
    }
    if (value < 0 || value > settings.max_marks) {
        printf("Enter a spread from 0 to %d.\n", settings.max_marks);
        return;
    }
    settings.consistent_spread = value;
    save_settings();
    printf("Consistent A now requires a spread under %d.\n", value);
}

static void rename_subject(void) {
    int index;
    char name[SUBJECT_NAME_LEN];

    list_subjects();
    index = read_subject_index("Subject number to rename: ");
    if (index < 0) {
        return;
    }
    read_line("New name: ", name, sizeof name);
    if (!valid_label(name, SUBJECT_NAME_LEN)) {
        printf("Name cannot be empty or contain '|' or '='.\n");
        return;
    }
    if (subject_name_taken(name, index)) {
        printf("That subject name is already used.\n");
        return;
    }
    copy_text(settings.subject_names[index], SUBJECT_NAME_LEN, name);
    save_settings();
    printf("Subject %d is now %s.\n", index + 1, name);
}

static void add_subject(void) {
    char name[SUBJECT_NAME_LEN];
    int fill = 0;
    int i;

    if (settings.subject_count >= CAP_SUBJECTS) {
        printf("The subject list is full (%d).\n", CAP_SUBJECTS);
        return;
    }
    read_line("New subject name: ", name, sizeof name);
    if (!valid_label(name, SUBJECT_NAME_LEN)) {
        printf("Name cannot be empty or contain '|' or '='.\n");
        return;
    }
    if (subject_name_taken(name, -1)) {
        printf("That subject name is already used.\n");
        return;
    }
    if (student_count > 0) {
        char prompt[96];
        snprintf(prompt, sizeof prompt,
                 "Mark to give every current student in %s (0-%d): ",
                 name, settings.max_marks);
        if (!read_int(prompt, &fill) || fill < 0 || fill > settings.max_marks) {
            printf("No subject added.\n");
            return;
        }
    }
    copy_text(settings.subject_names[settings.subject_count], SUBJECT_NAME_LEN, name);
    for (i = 0; i < student_count; i++) {
        students[i].marks[settings.subject_count] = fill;
    }
    settings.subject_count++;
    save_settings();
    save_records();
    printf("Added %s. The maximum total is now %d.\n", name, max_total());
}

static void remove_subject(void) {
    int index;
    int student;
    int subject;
    int ceiling;

    if (settings.subject_count == 1) {
        printf("Keep at least one subject.\n");
        return;
    }
    list_subjects();
    index = read_subject_index("Subject number to remove: ");
    if (index < 0) {
        return;
    }
    for (subject = index; subject < settings.subject_count - 1; subject++) {
        copy_text(settings.subject_names[subject], SUBJECT_NAME_LEN,
                  settings.subject_names[subject + 1]);
    }
    settings.subject_names[settings.subject_count - 1][0] = '\0';
    for (student = 0; student < student_count; student++) {
        for (subject = index; subject < settings.subject_count - 1; subject++) {
            students[student].marks[subject] = students[student].marks[subject + 1];
        }
        students[student].marks[settings.subject_count - 1] = 0;
    }
    settings.subject_count--;
    ceiling = max_total();
    if (settings.border_marks > ceiling) {
        settings.border_marks = ceiling;
        printf("Borderline window was lowered to %d so it still fits the total.\n",
               ceiling);
    }
    save_settings();
    save_records();
    printf("Subject removed. %d subject(s) remain.\n", settings.subject_count);
}

static void change_records_file(void) {
    char name[FILE_NAME_LEN];
    char previous[FILE_NAME_LEN];

    read_line("New records file name: ", name, sizeof name);
    if (!valid_filename(name)) {
        printf("Use letters, digits, '.', '_' or '-', and do not use %s.\n",
               SETTINGS_FILE);
        return;
    }
    if (strcmp(name, settings.records_file) == 0) {
        printf("Already using %s.\n", name);
        return;
    }
    if (!save_records()) {
        return;
    }
    copy_text(previous, sizeof previous, settings.records_file);
    copy_text(settings.records_file, FILE_NAME_LEN, name);
    if (!save_settings()) {
        copy_text(settings.records_file, FILE_NAME_LEN, previous);
        return;
    }
    load_records();
    printf("Now using %s with %d student(s). The previous class is still in %s.\n",
           settings.records_file, student_count, previous);
}

static void manage_settings(void) {
    int choice = 0;

    while (choice != 13) {
        printf("\nSettings\n");
        printf("1. Show settings\n");
        printf("2. Class size limit\n");
        printf("3. Marks per subject\n");
        printf("4. Grade percentages\n");
        printf("5. Subject pass mark\n");
        printf("6. Uneven gap\n");
        printf("7. Borderline window\n");
        printf("8. Consistent A spread\n");
        printf("9. Rename a subject\n");
        printf("10. Add a subject\n");
        printf("11. Remove a subject\n");
        printf("12. Records file\n");
        printf("13. Back\n");
        if (!read_int("Choose an option: ", &choice)) {
            printf("Choose a number from the settings menu.\n");
            continue;
        }
        switch (choice) {
        case 1:
            show_settings();
            break;
        case 2:
            edit_class_limit();
            break;
        case 3:
            edit_max_marks();
            break;
        case 4:
            edit_grade_cuts();
            break;
        case 5:
            edit_subject_pass();
            break;
        case 6:
            edit_uneven_gap();
            break;
        case 7:
            edit_border();
            break;
        case 8:
            edit_consistent_spread();
            break;
        case 9:
            rename_subject();
            break;
        case 10:
            add_subject();
            break;
        case 11:
            remove_subject();
            break;
        case 12:
            change_records_file();
            break;
        case 13:
            break;
        default:
            printf("Choose a number from 1 to 13.\n");
            break;
        }
    }
}

static void print_menu(void) {
    printf("\nStudent Result Management System\n");
    printf("1. Add student\n");
    printf("2. Display all results\n");
    printf("3. Search by roll number\n");
    printf("4. Class statistics\n");
    printf("5. Academic insight\n");
    printf("6. Remove student\n");
    printf("7. Settings\n");
    printf("8. Exit\n");
}

int main(void) {
    int choice = 0;

    load_settings();
    load_records();
    printf("Loaded %d student record(s) from %s.\n",
           student_count, settings.records_file);
    printf("Rules: %d subject(s), %d marks each, class limit %d.\n",
           settings.subject_count, settings.max_marks, settings.max_students);

    while (choice != 8) {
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
            manage_settings();
            break;
        case 8:
            if (save_records() && save_settings()) {
                printf("Records saved to %s. Settings saved to %s. Goodbye.\n",
                       settings.records_file, SETTINGS_FILE);
            }
            break;
        default:
            printf("Choose a number from 1 to 8.\n");
            break;
        }
    }
    return 0;
}
