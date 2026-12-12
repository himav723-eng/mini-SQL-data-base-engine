#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 500
#define NAME_LEN 80
#define FILE_NAME "students.txt"

typedef struct {
    int id;
    char name[NAME_LEN];
    int marks;
} Student;

Student students[MAX_ROWS];
int count = 0;

void trim_newline(char *s) {
    s[strcspn(s, "\r\n")] = '\0';
}

void load_data(void) {
    FILE *fp = fopen(FILE_NAME, "r");
    if (!fp) return;
    while (count < MAX_ROWS &&
           fscanf(fp, "%d|%79[^|]|%d\n",
                  &students[count].id,
                  students[count].name,
                  &students[count].marks) == 3) {
        count++;
    }
    fclose(fp);
}

void save_data(void) {
    FILE *fp = fopen(FILE_NAME, "w");
    if (!fp) {
        printf("Could not save data.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%d\n",
                students[i].id, students[i].name, students[i].marks);
    }
    fclose(fp);
}

void show_help(void) {
    printf("\nMINI SQL DATABASE ENGINE - SIMPLE COMMANDS\n");
    printf("------------------------------------------\n");
    printf("1. CREATE TABLE students\n");
    printf("2. INSERT INTO students VALUES (1, Geethika, 95)\n");
    printf("3. SELECT * FROM students\n");
    printf("4. DELETE FROM students WHERE id = 1\n");
    printf("5. HELP\n");
    printf("6. EXIT\n");
    printf("\nUse a single name without spaces. Marks must be 0 to 100.\n\n");
}

int main(void) {
    char command[256];
    load_data();

    printf("\n=====================================\n");
    printf("      MINI SQL DATABASE ENGINE\n");
    printf("=====================================\n");
    printf("Simple command-line student database\n");
    printf("Type HELP to see the available commands.\n");

    while (1) {
        printf("\nmini-sql> ");
        if (!fgets(command, sizeof(command), stdin)) break;
        trim_newline(command);

        if (strcmp(command, "EXIT") == 0 || strcmp(command, ".exit") == 0) {
            save_data();
            printf("Data saved. Goodbye!\n");
            break;
        }
        else if (strcmp(command, "HELP") == 0) {
            show_help();
        }
        else if (strcmp(command, "CREATE TABLE students") == 0) {
            printf("Table 'students' is ready.\n");
        }
        else if (strcmp(command, "SELECT * FROM students") == 0) {
            if (count == 0) {
                printf("No student records found.\n");
            } else {
                printf("\n%-8s %-20s %-8s\n", "ID", "NAME", "MARKS");
                printf("--------------------------------------\n");
                for (int i = 0; i < count; i++) {
                    printf("%-8d %-20s %-8d\n",
                           students[i].id, students[i].name, students[i].marks);
                }
            }
        }
        else if (strncmp(command, "INSERT INTO students VALUES", 27) == 0) {
            int id, marks;
            char name[NAME_LEN];
            if (sscanf(command + 27, " (%d, %79[^,], %d)", &id, name, &marks) == 3) {
                while (name[0] == ' ') memmove(name, name + 1, strlen(name));
                size_t n = strlen(name);
                while (n > 0 && name[n - 1] == ' ') name[--n] = '\0';

                if (id <= 0 || marks < 0 || marks > 100 || name[0] == '\0') {
                    printf("Invalid values. Use a positive ID and marks from 0 to 100.\n");
                } else if (count >= MAX_ROWS) {
                    printf("Database is full.\n");
                } else {
                    int exists = 0;
                    for (int i = 0; i < count; i++)
                        if (students[i].id == id) exists = 1;
                    if (exists) {
                        printf("That student ID already exists.\n");
                    } else {
                        students[count].id = id;
                        strncpy(students[count].name, name, NAME_LEN - 1);
                        students[count].name[NAME_LEN - 1] = '\0';
                        students[count].marks = marks;
                        count++;
                        save_data();
                        printf("Student inserted successfully.\n");
                    }
                }
            } else {
                printf("Format: INSERT INTO students VALUES (1, Geethika, 95)\n");
            }
        }
        else if (strncmp(command, "DELETE FROM students WHERE id =", 31) == 0) {
            int id, found = 0;
            if (sscanf(command + 31, "%d", &id) == 1) {
                for (int i = 0; i < count; i++) {
                    if (students[i].id == id) {
                        for (int j = i; j < count - 1; j++)
                            students[j] = students[j + 1];
                        count--;
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    save_data();
                    printf("Student deleted successfully.\n");
                } else {
                    printf("Student ID not found.\n");
                }
            } else {
                printf("Format: DELETE FROM students WHERE id = 1\n");
            }
        }
        else {
            printf("Unsupported command. Type HELP to see the four supported database commands.\n");
        }
    }
    return 0;
}
