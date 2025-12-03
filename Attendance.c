#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    char status[5];
};

// Function declarations
void addStudent();
void deleteStudent();
void updateName();
void markAttendance();
void viewAttendance();
void saveDailyReport();

int main() {
    int choice;

    // Ensure main file exists
    FILE *fp = fopen("students.dat", "ab+");
    fclose(fp);

    while (1) {
        printf("\n===== Attendance Management System =====\n");
        printf("1. Add Student\n");
        printf("2. Delete Student\n");
        printf("3. Update Student Name\n");
        printf("4. Mark Attendance\n");
        printf("5. View Attendance\n");
        printf("6. Save Daily Report\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: deleteStudent(); break;
            case 3: updateName(); break;
            case 4: markAttendance(); break;
            case 5: viewAttendance(); break;
            case 6: saveDailyReport(); break;
            case 7: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

// Add student
void addStudent() {
    struct Student s;
    FILE *fp = fopen("students.dat", "ab");

    printf("Enter Student ID: ");
    scanf("%d", &s.id);
    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);
    strcpy(s.status, "N/A");

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Student added successfully!\n");
}

// Delete student by ID
void deleteStudent() {
    struct Student s;
    int id;
    int found = 0;

    FILE *fp = fopen("students.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            found = 1;
            continue; // Skip writing this record
        }
        fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        printf("Student deleted successfully!\n");
    else
        printf("Student not found!\n");
}

// Update student name by ID
void updateName() {
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen("students.dat", "rb+");

    printf("Enter Student ID to update name: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            found = 1;
            printf("Enter new name: ");
            scanf(" %[^\n]", s.name);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            printf("Name updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Student ID not found!\n");

    fclose(fp);
}

// Mark attendance
void markAttendance() {
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen("students.dat", "rb+");

    printf("Enter Student ID: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            found = 1;
            printf("Enter Attendance (P/A): ");
            scanf("%s", s.status);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            printf("Attendance updated!\n");
            break;
        }
    }

    if (!found)
        printf("Student not found!\n");

    fclose(fp);
}

// View all students
void viewAttendance() {
    struct Student s;
    FILE *fp = fopen("students.dat", "rb");

    printf("\nID\tName\t\tStatus\n");
    printf("\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("%d\t%-15s%s\n", s.id, s.name, s.status);
    }

    fclose(fp);
}

// Save daily report to a text file with date
void saveDailyReport() {
    struct Student s;
    char filename[50];

    printf("Enter today's date (e.g., 2025-01-30): ");
    scanf("%s", filename);

    strcat(filename, ".txt");  // Create report file

    FILE *fp = fopen("students.dat", "rb");
    FILE *report = fopen(filename, "w");

    fprintf(report, "Daily Attendance Report - %s\n", filename);
    fprintf(report, "ID\tName\t\tStatus\n");
    fprintf(report, "\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        fprintf(report, "%d\t%-15s%s\n", s.id, s.name, s.status);
    }

    fclose(fp);
    fclose(report);

    printf("Report saved as %s\n", filename);
}
