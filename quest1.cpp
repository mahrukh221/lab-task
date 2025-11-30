#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int roll_number;
    int marks[3];
    int total_marks;
    float percentage;
    char grade[3];
} Student;

void swap_students(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

void calculate_total_and_percentage(Student *s) {
    int num_subjects = 3;
    s->total_marks = 0;
    for (int i = 0; i < num_subjects; i++) {
        s->total_marks += s->marks[i];
    }
    s->percentage = (float)s->total_marks / (num_subjects * 100) * 100;
}

void assign_grade(Student *s) {
    float p = s->percentage;

    if (p >= 90) {
        strcpy(s->grade, "A+");
    } else if (p >= 80) {
        strcpy(s->grade, "A");
    } else if (p >= 70) {
        strcpy(s->grade, "B+");
    } else if (p >= 60) {
        strcpy(s->grade, "B");
    } else if (p >= 50) {
        strcpy(s->grade, "C");
    } else {
        strcpy(s->grade, "F");
    }
}

void input_student_data(Student *s) {
    int num_subjects = 3;
    printf("\n--- Entering data for new student ---\n");
    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s->name); 
    printf("Enter Roll Number: ");
    scanf("%d", &s->roll_number);

    printf("Enter marks (0-100) for %d subjects:\n", num_subjects);
    for (int i = 0; i < num_subjects; i++) {
        printf("Subject %d Mark: ", i + 1);
        scanf("%d", &s->marks[i]);
        while (s->marks[i] < 0 || s->marks[i] > 100) {
            printf("Invalid mark! Enter mark between 0 and 100 for Subject %d: ", i + 1);
            scanf("%d", &s->marks[i]);
        }
    }
    calculate_total_and_percentage(s);
    assign_grade(s);
}

void display_student(Student s) {
    printf("\n--- Student Record for Roll No: %d ---\n", s.roll_number);
    printf("Name: %s\n", s.name);
    printf("Roll Number: %d\n", s.roll_number);
    printf("Marks (Sub1, Sub2, Sub3): %d, %d, %d\n", s.marks[0], s.marks[1], s.marks[2]);
    printf("Total Marks: %d\n", s.total_marks);
    printf("Percentage: %.2f%%\n", s.percentage);
    printf("Grade: %s\n", s.grade);
}

void sort_students_by_percentage(Student students[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (students[j].percentage < students[j+1].percentage) {
                swap_students(&students[j], &students[j+1]);
            }
        }
    }
}

void sort_students_by_grade(Student students[], int n) {
    Student sorted_students[n];
    memcpy(sorted_students, students, n * sizeof(Student));
    sort_students_by_percentage(sorted_students, n);
    
    printf("\n\n--- Students Sorted by Grade (Highest to Lowest) ---\n");
    printf("Roll No | Name                 | Percentage | Grade\n");
    printf("--------|----------------------|------------|-------\n");
    for (int i = 0; i < n; i++) {
        printf("%7d | %-20s | %10.2f%% | %s\n", sorted_students[i].roll_number, sorted_students[i].name, sorted_students[i].percentage, sorted_students[i].grade);
    }
}

void calculate_and_display_class_average(Student students[], int n) {
    if (n == 0) {
        printf("\nNo students to calculate average.\n");
        return;
    }
    int num_subjects = 3;
    int total_class_marks = 0;
    for (int i = 0; i < n; i++) {
        total_class_marks += students[i].total_marks;
    }

    float max_possible_marks = (float)n * num_subjects * 100;
    float class_average_percentage = (float)total_class_marks / max_possible_marks * 100;

    printf("\n\n--- Class Performance Analysis ---\n");
    printf("Class Average Percentage: %.2f%%\n", class_average_percentage);

    printf("\nStudents Above Class Average (%.2f%%):\n", class_average_percentage);
    for (int i = 0; i < n; i++) {
        if (students[i].percentage > class_average_percentage) {
            printf("- %s (Roll No: %d, %.2f%%)\n", students[i].name, students[i].roll_number, students[i].percentage);
        }
    }

    printf("\nStudents Below or Equal to Class Average (%.2f%%):\n", class_average_percentage);
    for (int i = 0; i < n; i++) {
        if (students[i].percentage <= class_average_percentage) {
            printf("- %s (Roll No: %d, %.2f%%)\n", students[i].name, students[i].roll_number, students[i].percentage);
        }
    }
}

void search_student(Student students[], int n) {
    int choice, roll_no;
    char search_name[50];
    int found = 0;

    printf("\n\n--- Search Student ---\n");
    printf("Search by:\n");
    printf("1. Roll Number\n");
    printf("2. Name\n");
    printf("Enter choice (1 or 2): ");
    scanf("%d", &choice);
