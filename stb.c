#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN    "\x1b[36m"
#define RESET   "\x1b[0m"
#define BOLD    "\x1b[1m"

typedef struct Student {
    int roll;
    char name[50];
    float marks;
    int totalClasses;
    int attendedClasses;
    struct Student *next;
} Student;

Student *head = NULL;

void printBanner(const char *title) {
    printf(BOLD CYAN "\n===========================================\n" RESET);
    printf(BOLD CYAN "      %s\n" RESET, title);
    printf(BOLD CYAN "===========================================\n" RESET);
}

void loading(const char *message) {
    printf(GREEN "%s", message);
    fflush(stdout);
    for (int i = 0; i < 3; i++) {
        printf(".");
        fflush(stdout);
        sleep(1);
    }
    printf("\n" RESET);
}

void addStudent(int roll, char name[], float marks) {
    Student *newStudent = (Student *)malloc(sizeof(Student));
    newStudent->roll = roll;
    strcpy(newStudent->name, name);
    newStudent->marks = marks;
    newStudent->totalClasses = 0;
    newStudent->attendedClasses = 0;
    newStudent->next = head;
    head = newStudent;
    printf(GREEN "\n✔ Student Added Successfully!\n" RESET);
}

void displayStudents() {
    Student *temp = head;
    if (temp == NULL) {
        printf(RED "\nNo students found!\n" RESET);
        return;
    }
    printBanner("Student Records");
    printf(YELLOW "%-10s %-20s %-10s\n" RESET, "Roll", "Name", "Marks");
    while (temp != NULL) {
        printf("%-10d %-20s %-10.2f\n", temp->roll, temp->name, temp->marks);
        temp = temp->next;
    }
}

void searchStudent(int roll) {
    Student *temp = head;
    while (temp != NULL) {
        if (temp->roll == roll) {
            printf(GREEN "\n✔ Student Found:\n" RESET);
            printf("Roll No: %d, Name: %s, Marks: %.2f\n", temp->roll, temp->name, temp->marks);
            return;
        }
        temp = temp->next;
    }
    printf(RED "\nStudent Not Found!\n" RESET);
}

void updateStudent(int roll, float newMarks) {
    Student *temp = head;
    while (temp != NULL) {
        if (temp->roll == roll) {
            temp->marks = newMarks;
            printf(GREEN "\n✔ Student Marks Updated!\n" RESET);
            return;
        }
        temp = temp->next;
    }
    printf(RED "\nStudent Not Found!\n" RESET);
}

void deleteStudent(int roll) {
    Student *temp = head, *prev = NULL;
    while (temp != NULL && temp->roll != roll) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf(RED "\nStudent Not Found!\n" RESET);
        return;
    }
    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }
    free(temp);
    printf(GREEN "\n✔ Student Deleted!\n" RESET);
}

void markAttendance(int roll, int present) {
    Student *temp = head;
    while (temp != NULL) {
        if (temp->roll == roll) {
            temp->totalClasses++;
            if (present) temp->attendedClasses++;
            printf(GREEN "\n✔ Attendance Updated!\n" RESET);
            return;
        }
        temp = temp->next;
    }
    printf(RED "\nStudent Not Found!\n" RESET);
}

void displayAttendance() {
    Student *temp = head;
    if (temp == NULL) {
        printf(RED "\nNo students found!\n" RESET);
        return;
    }
    printBanner("Attendance Report");
    printf(YELLOW "%-10s %-20s %-15s %-10s\n" RESET, "Roll", "Name", "Attendance", "Classes");
    while (temp != NULL) {
        float percentage = temp->totalClasses > 0 ? (temp->attendedClasses * 100.0) / temp->totalClasses : 0;
        printf("%-10d %-20s %-14.2f%% (%d/%d)\n",
               temp->roll, temp->name, percentage,
               temp->attendedClasses, temp->totalClasses);
        temp = temp->next;
    }
}

void saveToFile() {
    FILE *file = fopen("students.txt", "w");
    if (!file) {
        printf(RED "Error opening file!\n" RESET);
        return;
    }
    Student *temp = head;
    while (temp != NULL) {
        fprintf(file, "%d %s %.2f %d %d\n",
                temp->roll, temp->name, temp->marks,
                temp->totalClasses, temp->attendedClasses);
        temp = temp->next;
    }
    fclose(file);
    printf(GREEN "\n✔ Data Saved to File!\n" RESET);
}

void loadFromFile() {
    FILE *file = fopen("students.txt", "r");
    if (!file) {
        printf(YELLOW "\nNo existing data found!\n" RESET);
        return;
    }
    int roll, total, attended;
    char name[50];
    float marks;
    while (fscanf(file, "%d %s %f %d %d", &roll, name, &marks, &total, &attended) != EOF) {
        Student *newStudent = (Student *)malloc(sizeof(Student));
        newStudent->roll = roll;
        strcpy(newStudent->name, name);
        newStudent->marks = marks;
        newStudent->totalClasses = total;
        newStudent->attendedClasses = attended;
        newStudent->next = head;
        head = newStudent;
    }
    fclose(file);
    printf(GREEN "\n✔ Data Loaded from File!\n" RESET);
}

int main() {
    int choice, roll, present;
    float marks;
    char name[50];

    printBanner("Welcome to Student Management System");
    loading("Initializing");
    loadFromFile();

    while (1) {
        printBanner("Main Menu");
        printf(BLUE "1. Add Student\n2. Display Students\n3. Search Student\n4. Update Student\n5. Delete Student\n6. Save to File\n7. Exit\n8. Mark Attendance\n9. View Attendance\n" RESET);
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Roll No: "); scanf("%d", &roll);
                printf("Enter Name: "); scanf("%s", name);
                printf("Enter Marks: "); scanf("%f", &marks);
                addStudent(roll, name, marks);
                break;
            case 2:
                displayStudents(); break;
            case 3:
                printf("Enter Roll No to Search: ");
                scanf("%d", &roll);
                searchStudent(roll);
                break;
            case 4:
                printf("Enter Roll No to Update: ");
                scanf("%d", &roll);
                printf("Enter New Marks: ");
                scanf("%f", &marks);
                updateStudent(roll, marks);
                break;
            case 5:
                printf("Enter Roll No to Delete: ");
                scanf("%d", &roll);
                deleteStudent(roll);
                break;
            case 6:
                saveToFile(); break;
            case 7:
                saveToFile();
                printBanner("Thank You for Using the System!");
                exit(0);
            case 8:
                printf("Enter Roll No: ");
                scanf("%d", &roll);
                printf("Present? (1=Yes, 0=No): ");
                scanf("%d", &present);
                markAttendance(roll, present);
                break;
            case 9:
                displayAttendance(); break;
            default:
                printf(RED "Invalid choice! Try again.\n" RESET);
        }
    }
    return 0;
}