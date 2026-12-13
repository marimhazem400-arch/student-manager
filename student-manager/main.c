
#include <stdio.h>
#include "student.h"

int main(void)
{
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;
    int id;
    Student *found;

    do {
        printf("\n===== Student Manager =====\n");
        printf("1. Add student\n");
        printf("2. Show all students\n");
        printf("3. Find student by ID\n");
        printf("4. Sort by average\n");
        printf("5. Update student grades\n");
        printf("6. Delete student\n");
        printf("7. Class statistics\n");
        printf("0. Exit\n");
        printf("Choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_student(students, &count);
                break;

            case 2:
                print_all(students, count);
                break;

            case 3:
                printf("Enter ID: ");
                scanf("%d", &id);

                found = find_student(students, count, id);

                if (found != NULL) {
                    print_student(found);
                } else {
                    printf("Not found.\n");
                }
                break;

            case 4:
                sort_by_average(students, count);
                printf("Sorted.\n");
                print_all(students, count);
                break;

            case 5:
                printf("Enter ID: ");
                scanf("%d", &id);

                found = find_student(students, count, id);

                if (found != NULL) {
                    update_grades(found);
                    printf("Grades updated.\n");
                } else {
                    printf("Not found.\n");
                }
                break;

            case 6:
                printf("Enter ID: ");
                scanf("%d", &id);

                if (delete_student(students, &count, id)) {
                    printf("Student deleted.\n");
                } else {
                    printf("Not found.\n");
                }
                break;

            case 7:
                print_stats(students, count);
                break;

            case 0:
                printf("Bye!\n");
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }

    } while (choice != 0);

    return 0;
}