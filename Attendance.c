#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    char status[5];
};

void addStudent();
void markAttendance();
void viewAttendance();

int main() {
    int choice;
    
    // Ensure file exists
    FILE *fp = fopen("attendance.dat", "ab+");
    fclose(fp);

    while (1) {
        printf("\n Attendance Management System \n");
        printf("1. Add Student\n");
        printf("2. Mark Attendance\n");
        printf("3. View Attendance\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: markAttendance(); break;
            case 3: viewAttendance(); break;
            case 4: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void addStudent() {
    struct Student s;
    FILE *fp = fopen("attendance.dat", "ab");
    
    printf("\nEnter Student ID: ");
    scanf("%d", &s.id);

    printf("Enter Student Name: ");
    scanf(" %[^\n]", s.name);

    strcpy(s.status, "N/A");

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Student added successfully!\n");
}

void markAttendance() {
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen("attendance.dat", "rb+");
    
    printf("\nEnter Student ID to mark attendance: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            found = 1;
            printf("Enter Attendance (P/A): ");
            scanf("%s", s.status);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            printf("Attendance updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Student ID not found.\n");

    fclose(fp);
}

void viewAttendance() {
    struct Student s;
    FILE *fp = fopen("attendance.dat", "rb");

    printf("\nID\tName\t\tStatus\n");
    printf("\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("%d\t%-15s%s\n", s.id, s.name, s.status);
    }

    fclose(fp);
}
