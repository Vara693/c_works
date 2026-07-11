#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct Student {
    char name[50];
    int rollNo;
    char mobile[15];
    char email[50];
    struct Student *next;
} Student;
Student *head = NULL;

int isValidRollNo(int rollNo) {
    return  (rollNo > 0 && rollNo <= 10); //  roll numbers are between 1 and 10
}

int isRollNoUnique(int rollNo) {
    Student *temp = head;
    while (temp != NULL) {
        if (temp->rollNo == rollNo) return 0;
        temp = temp->next;
    }
    return 1;
}

int isValidMobile(char *mobile) {
    if (strlen(mobile) != 10) return 0;
    for (int i = 0; mobile[i]; i++) {
        if (!isdigit(mobile[i])) return 0;
    }
    return 1;
}

int isMobileUnique(char *mobile) {
    Student *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->mobile, mobile) == 0) return 0;
        temp = temp->next;
    }
    return 1;
}

int isValidEmail(char *email) {
    int atCount = 0;
    for (int i = 0; email[i]; i++) {
        if (email[i] == '@') atCount++;
    }
    return atCount == 1;
}

int isValidName(char *name) {
    for (int i = 0; name[i]; i++) {
        if (!isalpha(name[i]) && name[i] != ' ') return 0; // agar alphabet ya space nahi hai
    }
    return 1;
}
Student* createStudent() {// will return pointer to student node
    Student *newNode = (Student*)malloc(sizeof(Student));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    // Name
    while (1) {
        printf("Enter Name: ");
        scanf(" %[^\n]", &newNode->name); // %[^\n] used to read string with spaces
        if (isValidName(newNode->name)) break;
        printf("Invalid name! Only alphabets and spaces allowed.\n");
    }
    // Roll No
    while (1) {
        printf("Enter Roll No: ");
        scanf("%d", &newNode->rollNo);
        if (!isValidRollNo(newNode->rollNo)) {
            printf("Invalid Roll No! Must be between 1 and 10.\n");
            continue;
        }
        if (!isRollNoUnique(newNode->rollNo)) {
            printf("Roll No already exists! Enter again.\n");
            continue;
        }
        break;
    }
    // Mobile
    while (1) {
        printf("Enter Mobile: ");
        scanf("%s", newNode->mobile);
        if (!isValidMobile(newNode->mobile)) {
            printf("Invalid Mobile! Must be 10 digits.\n");
            continue;
        }
        if (!isMobileUnique(newNode->mobile)) {
            printf("Mobile number already exists!\n");
            continue;
        }
        break;
    }
    // Email
    while (1) {
        printf("Enter Email: ");
        scanf("%s", newNode->email);
        if (isValidEmail(newNode->email)) break;
        printf("Invalid Email! Must contain exactly one '@'.\n");
    }

    newNode->next = NULL;
    return newNode;
}
// INSERT FUNCTIONS
void insertAtFirst() {
    Student *newNode = createStudent();
    if (newNode == NULL) return;

    newNode->next = head;
    head = newNode;
    printf("Inserted at First!\n");
}
void insertAtEnd() {
    Student *newNode = createStudent();
    if (newNode == NULL) return;

    if (head == NULL) { // agar ek hi node add hoga toh wohi to last hoga na
        head = newNode;
    } else {
        Student *temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }
    printf("Inserted at End!\n");
}
void insertAtPosition(int pos) {
    if (pos == 1) {
        insertAtFirst();
        return;
    }
    Student *newNode = createStudent();
    if (newNode == NULL ) return;

    Student *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Invalid position!\n");
        free(newNode);
        return;
    }
    newNode->next = temp->next;
    temp->next = newNode;
    printf("Inserted at Position %d!\n", pos);
}
// DELETE FUNCTIONS
void deleteFirst() {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    Student *temp = head;
    head = head->next;
    free(temp);
    printf("Deleted First Node!\n");
}
void deleteLast() {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    if (head->next == NULL) {
        free(head);   // jab ek hi node present hoga
        head = NULL;
    } else {
        Student *temp = head;
        while (temp->next->next != NULL) temp = temp->next; // temp->next->next != NULL because we need to stop at second last node
        free(temp->next);
        temp->next = NULL;
    }
    printf("Deleted Last Node!\n");
}
void deleteAtPosition(int pos) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    if (pos == 1) {
        deleteFirst();
        return;
    }
    Student *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }
    if (temp == NULL || temp->next == NULL) {
        printf("Invalid position!\n");
        return;
    }
    Student *delNode = temp->next;
    temp->next = delNode->next;
    free(delNode);
    printf("Deleted Node at Position %d!\n", pos);
}
// DISPLAY FUNCTION
void display() {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    Student *temp = head;
    int i = 1;
    while (temp!= NULL )
     {
        printf("\n--- Student %d ---\n", i++);
        printf("Name: %s\nRoll No: %d\nMobile: %s\nEmail: %s\n",
               temp->name, temp->rollNo, temp->mobile, temp->email);
        temp = temp->next;
    }
}
// SEARCH FUNCTION
void searchByRollNo(int rollNo) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    Student *temp = head;
    int pos = 1;
    while (temp != NULL) {
        if (temp->rollNo == rollNo) {
            printf("\nStudent Found at Position %d:\n", pos);
            printf("Name: %s\nRoll No: %d\nMobile: %s\nEmail: %s\n",
                   temp->name, temp->rollNo, temp->mobile, temp->email);
            return;
        }
        temp = temp->next;
        pos++;
    }
    printf("Student with Roll No %d not found!\n", rollNo);
}
// MAIN MENU
int main() {
    char choice;
    int pos, roll;
    while (1) {
        printf("\n--- Student Linked List Menu ---\n");
        printf("1. Insert at First\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Position\n");
        printf("4. Delete First\n");
        printf("5. Delete Last\n");
        printf("6. Delete at Position\n");
        printf("7. Display\n");
        printf("8. Search by Roll No\n");
        printf("9. Exit\n");
        printf("Enter choice: ");
        scanf(" %c", &choice);
        if(choice !='1' && choice != '2' && choice != '3' && choice != '4' && choice != '5' && choice != '6' && choice != '7' && choice != '8' && choice != '9'){
            printf("Invalid Choice");
        }
        switch (choice) {
            case '1': insertAtFirst(); break;
            case '2': insertAtEnd(); break;
            case '3':
                printf("Enter position: ");
                scanf("%d", &pos);
                insertAtPosition(pos);
                break;
            case '4': deleteFirst(); break;
            case '5': deleteLast(); break;
            case '6':
                printf("Enter position: ");
                scanf("%d", &pos);
                deleteAtPosition(pos);
                break;
            case '7': display(); break;
            case '8':
                printf("Enter Roll No to search: ");
                scanf("%d", &roll);
                searchByRollNo(roll);
                break;
            case '9': exit(0);
            default: printf("");
        }
    }
    return 0;
}