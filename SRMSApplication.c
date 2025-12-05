#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students.txt"
#define CREDENTIAL_FILE "credentials.txt"

struct Student {
    int roll;
    char name[50];
    float marks;
};

char currentRole[10];
char currentUser[50];

/* Function Declarations */
int loginSystem();
void mainMenu();
void roleMenu();
void adminMenu();
void staffMenu();
void accountMenu();
void userMenu();

/* Student Functions */
void createStudent();
void readStudents();
void updateStudent();
void deleteStudent();
void searchStudent();
void displayPersonal();

/* ---------------- MAIN ---------------- */
int main() {
    int ch;

    while (1) {
        printf("\n================ SRMS APPLICATION ================\n");
        printf("1. Display Role Details\n");
        printf("2. Login to System\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: roleMenu(); break;
            case 2:
                if (loginSystem())
                    mainMenu();
                else
                    printf("\nAccess Denied. Try again.\n");
                break;
            case 3:
                printf("\nExiting Program...\n");
                exit(0);
            default:
                printf("Invalid Option. Try Again.\n");
        }
    }

    return 0;
}

/* ---------------- ROLE DETAILS MENU ---------------- */
void roleMenu() {
    int ch;
    printf("\n============= ROLE DETAILS MENU =============\n");
    printf("1. ADMIN\n");
    printf("2. STAFF\n");
    printf("3. ACCOUNT\n");
    printf("4. USER\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    switch (ch) {
        case 1:
            printf("\n--- ADMIN ROLE ---\n");
            printf("Permissions: CREATE, READ, UPDATE, DELETE, SEARCH\n");
            printf("Short Codes: C, R, U, D, S\n");
            break;
        case 2:
            printf("\n--- STAFF ROLE ---\n");
            printf("Permissions: READ, UPDATE, DELETE, SEARCH\n");
            printf("Short Codes: R, U, D, S\n");
            break;
        case 3:
            printf("\n--- ACCOUNT ROLE ---\n");
            printf("Permissions: DELETE, SEARCH\n");
            printf("Short Codes: D, S\n");
            break;
        case 4:
            printf("\n--- USER ROLE ---\n");
            printf("Permissions: DISPLAY ALL, DISPLAY PERSONAL\n");
            printf("Short Codes: D, P\n");
            break;
        default:
            printf("Invalid choice.\n");
    }
}

/* ---------------- LOGIN SYSTEM ---------------- */
int loginSystem() {
    char username[50], password[50];
    char fileUsername[50], filePassword[50], fileRole[10];

    printf("\n=============== LOGIN ===============\n");
    printf("Username: ");
    scanf("%49s", username);
    printf("Password: ");
    scanf("%49s", password);

    FILE *file = fopen(CREDENTIAL_FILE, "r");
    if (file == NULL) {
        printf("Error opening credential file.\n");
        return 0;
    }

    while (fscanf(file, "%s %s %s", fileRole, fileUsername, filePassword) == 3) {
        if (strcmp(username, fileUsername) == 0 &&
            strcmp(password, filePassword) == 0) {

            strcpy(currentRole, fileRole);
            strcpy(currentUser, fileUsername);

            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

/* ---------------- MAIN ROLE MENU ---------------- */
void mainMenu() {
    if (strcmp(currentRole, "ADMIN") == 0)
        adminMenu();
    else if (strcmp(currentRole, "STAFF") == 0)
        staffMenu();
    else if (strcmp(currentRole, "ACCOUNT") == 0)
        accountMenu();
    else
        userMenu();
}

/* ---------------- ADMIN MENU ---------------- */
void adminMenu() {
    int ch;
    while (1) {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Create Student\n");
        printf("2. Read Students\n");
        printf("3. Update Student\n");
        printf("4. Delete Student\n");
        printf("5. Search Student\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: createStudent(); break;
            case 2: readStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: searchStudent(); break;
            case 6: return;
            default: printf("Invalid Choice.\n");
        }
    }
}

/* ---------------- STAFF MENU ---------------- */
void staffMenu() {
    int ch;
    while (1) {
        printf("\n===== STAFF MENU =====\n");
        printf("1. Read Students\n");
        printf("2. Update Student\n");
        printf("3. Delete Student\n");
        printf("4. Search Student\n");
        printf("5. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: readStudents(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: searchStudent(); break;
            case 5: return;
            default: printf("Invalid Choice.\n");
        }
    }
}

/* ---------------- ACCOUNT MENU ---------------- */
void accountMenu() {
    int ch;
    while (1) {
        printf("\n===== ACCOUNT MENU =====\n");
        printf("1. Delete Student\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: deleteStudent(); break;
            case 2: searchStudent(); break;
            case 3: return;
            default: printf("Invalid Choice.\n");
        }
    }
}

/* ---------------- USER MENU ---------------- */
void userMenu() {
    int ch;
    while (1) {
        printf("\n===== USER MENU =====\n");
        printf("1. Display All Students\n");
        printf("2. Display Personal Details\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: readStudents(); break;
            case 2: displayPersonal(); break;
            case 3: return;
            default: printf("Invalid Choice.\n");
        }
    }
}

/* ---------------- STUDENT FUNCTIONS ---------------- */
void createStudent() {
    struct Student s;
    FILE *file = fopen(STUDENT_FILE, "a");

    printf("Enter Roll: ");
    scanf("%d", &s.roll);
    printf("Enter Name: ");
    scanf("%s", s.name);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fprintf(file, "%d %s %.2f\n", s.roll, s.name, s.marks);
    fclose(file);

    printf("Student Added Successfully!\n");
}

void readStudents() {
    struct Student s;
    FILE *file = fopen(STUDENT_FILE, "r");

    if (!file) {
        printf("No student records found.\n");
        return;
    }

    printf("\n--- Student List ---\n");
    while (fscanf(file, "%d %s %f", &s.roll, s.name, &s.marks) == 3) {
        printf("Roll: %d | Name: %s | Marks: %.2f\n", s.roll, s.name, s.marks);
    }
    fclose(file);
}

void updateStudent() {
    int roll, found = 0;
    struct Student s;

    FILE *file = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("Enter roll to update: ");
    scanf("%d", &roll);

    while (fscanf(file, "%d %s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == roll) {
            found = 1;
            printf("Enter new name: ");
            scanf("%s", s.name);
            printf("Enter new marks: ");
            scanf("%f", &s.marks);
        }
        fprintf(temp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(file);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Updated Successfully!\n");
    else
        printf("Roll not found.\n");
}

void deleteStudent() {
    int roll, found = 0;
    struct Student s;

    FILE *file = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("Enter roll to delete: ");
    scanf("%d", &roll);

    while (fscanf(file, "%d %s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == roll)
            found = 1;
        else
            fprintf(temp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(file);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Deleted Successfully!\n");
    else
        printf("Roll not found.\n");
}

void searchStudent() {
    int roll, found = 0;
    struct Student s;
    FILE *file = fopen(STUDENT_FILE, "r");

    printf("Enter roll to search: ");
    scanf("%d", &roll);

    while (fscanf(file, "%d %s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == roll) {
            found = 1;
            printf("\nRoll: %d | Name: %s | Marks: %.2f\n", s.roll, s.name, s.marks);
            break;
        }
    }

    fclose(file);

    if (!found)
        printf("Roll not found.\n");
}

void displayPersonal() {
    struct Student s;
    FILE *file = fopen(STUDENT_FILE, "r");

    while (fscanf(file, "%d %s %f", &s.roll, s.name, &s.marks) == 3) {
        if (strcmp(s.name, currentUser) == 0) {
            printf("\nYour Details:\n");
            printf("Roll: %d | Name: %s | Marks: %.2f\n",
                   s.roll, s.name, s.marks);
            fclose(file);
            return;
        }
    }

    fclose(file);
    printf("No personal record found.\n");
}
