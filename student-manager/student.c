
#include <stdio.h>
#include "student.h"

float read_grade(int number)
{
    float grade;

    printf("Grade %d: ", number);
    scanf("%f", &grade);

    while (grade < 0 || grade > 100) {
        printf("Grade must be between 0 and 100.\n");
        printf("Grade %d: ", number);
        scanf("%f", &grade);
    }

    return grade;
}

float compute_average(const Student *s)
{
    float sum = 0.0f;

    for (int i = 0; i < NUM_GRADES; i++) {
        sum += s->grades[i];
    }

    return sum / NUM_GRADES;
}

void print_student(const Student *s)
{
    printf("%-6d %-24s", s->id, s->name);

    for (int i = 0; i < NUM_GRADES; i++) {
        printf("%8.1f", s->grades[i]);
    }

    printf("   avg: %.2f\n", s->average);
}

void print_all(const Student *list, int count)
{
    if (count == 0) {
        printf("No students yet.\n");
        return;
    }

    printf("\n%-6s %-24s %8s %8s %8s   %s\n",
           "ID", "Name", "Grade 1", "Grade 2", "Grade 3", "Average");

    for (const Student *p = list; p < list + count; p++) {
        print_student(p);
    }
}

Student *find_student(Student *list, int count, int id)
{
    for (Student *p = list; p < list + count; p++) {
        if (p->id == id) {
            return p;
        }
    }

    return NULL;
}

void swap_students(Student *a, Student *b)
{
    Student temp = *a;
    *a = *b;
    *b = temp;
}

void sort_by_average(Student *list, int count)
{
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (list[j].average < list[j + 1].average) {
                swap_students(&list[j], &list[j + 1]);
            }
        }
    }
}

void add_student(Student *list, int *count)
{
    if (*count == MAX_STUDENTS) {
        printf("List is full!\n");
        return;
    }

    printf("ID: ");
    scanf("%d", &list[*count].id);

    if (find_student(list, *count, list[*count].id) != NULL) {
        printf("ID already exists!\n");
        return;
    }

    printf("Name: ");
    scanf(" %49[^\n]", list[*count].name);

    for (int i = 0; i < NUM_GRADES; i++) {
        list[*count].grades[i] = read_grade(i + 1);
    }

    list[*count].average = compute_average(&list[*count]);
    (*count)++;

    printf("Student added.\n");
}

void update_grades(Student *s)
{
    for (int i = 0; i < NUM_GRADES; i++) {
        s->grades[i] = read_grade(i + 1);
    }

    s->average = compute_average(s);
}

int delete_student(Student *list, int *count, int id)
{
    Student *target = find_student(list, *count, id);

    if (target == NULL) {
        return 0;
    }

    for (Student *p = target; p < list + *count - 1; p++) {
        *p = *(p + 1);
    }

    (*count)--;
    return 1;
}

void print_stats(const Student *list, int count)
{
    if (count == 0) {
        printf("No students yet.\n");
        return;
    }

    const Student *highest = list;
    const Student *lowest = list;
    float total = 0.0f;

    for (const Student *p = list; p < list + count; p++) {
        if (p->average > highest->average) {
            highest = p;
        }

        if (p->average < lowest->average) {
            lowest = p;
        }

        total += p->average;
    }

    printf("Highest average: %.2f (%s)\n",
           highest->average, highest->name);

    printf("Lowest average:  %.2f (%s)\n",
           lowest->average, lowest->name);

    printf("Class average:   %.2f\n", total / count);
}