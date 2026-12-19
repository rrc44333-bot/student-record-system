#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

/* ---------- DATA ---------- */

struct Student {
    int roll;
    char name[50];
    char course[30];
    char phone[15];
    float attendance;
};

struct ListNode {
    struct Student data;
    struct ListNode *next;
};

struct ListNode *head = NULL;
int count = 0;

/* ---------- HASH TABLE (roll number -> pointer to student node) ---------- */

#define HASH_SIZE 101

struct HashNode {
    int roll;
    struct ListNode *student;
    struct HashNode *next;
};

struct HashNode *table[HASH_SIZE];

int hashFunc(int roll) {
    return ((roll % HASH_SIZE) + HASH_SIZE) % HASH_SIZE;
}

void insertHash(int roll, struct ListNode *student) {
    int h = hashFunc(roll);
    struct HashNode *n = (struct HashNode *)malloc(sizeof(struct HashNode));
    if (n == NULL) return;
    n->roll = roll;
    n->student = student;
    n->next = table[h];
    table[h] = n;
}

void removeHash(int roll) {
    int h = hashFunc(roll);
    struct HashNode *cur = table[h];
    struct HashNode *prev = NULL;
    while (cur != NULL) {
        if (cur->roll == roll) {
            if (prev == NULL) table[h] = cur->next;
            else prev->next = cur->next;
            free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void clearHash() {
    for (int i = 0; i < HASH_SIZE; i++) {
        struct HashNode *cur = table[i];
        while (cur != NULL) {
            struct HashNode *temp = cur;
            cur = cur->next;
            free(temp);
        }
        table[i] = NULL;
    }
}

struct ListNode *findStudent(int roll) {
    struct HashNode *cur = table[hashFunc(roll)];
    while (cur != NULL) {
        if (cur->roll == roll) return cur->student;
        cur = cur->next;
    }
    return NULL;
}

/* ---------- LINKED LIST ---------- */

struct ListNode *appendStudent(struct Student s) {
    struct ListNode *n = (struct ListNode *)malloc(sizeof(struct ListNode));
    if (n == NULL) {
        printf("Out of memory.\n");
        return NULL;
    }
    n->data = s;
    n->next = NULL;

    if (head == NULL) {
        head = n;
    } else {
        struct ListNode *cur = head;
        while (cur->next != NULL) cur = cur->next;
        cur->next = n;
    }
    count++;
    insertHash(s.roll, n);
    return n;
}

void freeAll() {
    struct ListNode *cur = head;
    while (cur != NULL) {
        struct ListNode *temp = cur;
        cur = cur->next;
        free(temp);
    }
    head = NULL;
    count = 0;
    clearHash();
}

/* ---------- FILE STORAGE ---------- */

void saveToFile() {
    FILE *fp = fopen("students.dat", "wb");
    if (fp == NULL) return;
    fwrite(&count, sizeof(int), 1, fp);
    for (struct ListNode *cur = head; cur != NULL; cur = cur->next) {
        fwrite(&cur->data, sizeof(struct Student), 1, fp);
    }
    fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen("students.dat", "rb");
    if (fp == NULL) return;
    int n = 0;
    if (fread(&n, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return;
    }
    for (int i = 0; i < n; i++) {
        struct Student s;
        if (fread(&s, sizeof(struct Student), 1, fp) != 1) break;
        appendStudent(s);
    }
    fclose(fp);
}

/* ---------- FEATURES ---------- */

void addStudent() {
    struct Student s;
    printf("Roll number: ");
    scanf("%d", &s.roll);
    if (findStudent(s.roll) != NULL) {
        printf("Roll number already exists.\n");
        return;
    }
    printf("Name: ");
    scanf(" %49[^\n]", s.name);
    printf("Course: ");
    scanf(" %29[^\n]", s.course);
    printf("Phone: ");
    scanf("%14s", s.phone);
    printf("Attendance %%: ");
    scanf("%f", &s.attendance);

    if (appendStudent(s) != NULL) {
        saveToFile();
        printf("Student added.\n");
    }
}

void displayAll() {
    if (head == NULL) {
        printf("No records.\n");
        return;
    }
    printf("\n%-8s %-20s %-15s %-12s %-10s\n",
           "Roll", "Name", "Course", "Phone", "Attend%");
    for (struct ListNode *cur = head; cur != NULL; cur = cur->next) {
        printf("%-8d %-20s %-15s %-12s %-10.1f\n",
               cur->data.roll, cur->data.name, cur->data.course,
               cur->data.phone, cur->data.attendance);
    }
}

void searchStudent() {
    int roll;
    printf("Enter roll number: ");
    scanf("%d", &roll);
    struct ListNode *p = findStudent(roll);
    if (p == NULL) {
        printf("Student not found.\n");
        return;
    }
    printf("Roll: %d\nName: %s\nCourse: %s\nPhone: %s\nAttendance: %.1f%%\n",
           p->data.roll, p->data.name, p->data.course,
           p->data.phone, p->data.attendance);
}

void toLowerStr(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = tolower((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

void searchByName() {
    char key[50], keyLower[50], nameLower[50];
    int found = 0;
    printf("Enter name or part of name: ");
    scanf(" %49[^\n]", key);
    toLowerStr(keyLower, key);

    for (struct ListNode *cur = head; cur != NULL; cur = cur->next) {
        toLowerStr(nameLower, cur->data.name);
        if (strstr(nameLower, keyLower) != NULL) {
            if (!found) {
                printf("\n%-8s %-20s %-15s %-12s %-10s\n",
                       "Roll", "Name", "Course", "Phone", "Attend%");
            }
            printf("%-8d %-20s %-15s %-12s %-10.1f\n",
                   cur->data.roll, cur->data.name, cur->data.course,
                   cur->data.phone, cur->data.attendance);
            found++;
        }
    }
    if (!found) printf("No student found with that name.\n");
    else printf("%d student(s) found.\n", found);
}

void updateStudent() {
    int roll;
    printf("Enter roll number to update: ");
    scanf("%d", &roll);
    struct ListNode *p = findStudent(roll);
    if (p == NULL) {
        printf("Student not found.\n");
        return;
    }
    printf("New name: ");
    scanf(" %49[^\n]", p->data.name);
    printf("New course: ");
    scanf(" %29[^\n]", p->data.course);
    printf("New phone: ");
    scanf("%14s", p->data.phone);
    printf("New attendance %%: ");
    scanf("%f", &p->data.attendance);
    saveToFile();
    printf("Record updated.\n");
}

void deleteStudent() {
    int roll;
    char sure;
    printf("Enter roll number to delete: ");
    scanf("%d", &roll);
    struct ListNode *target = findStudent(roll);
    if (target == NULL) {
        printf("Student not found.\n");
        return;
    }
    printf("Are you sure? (y/n): ");
    scanf(" %c", &sure);
    if (sure != 'y' && sure != 'Y') {
        printf("Cancelled.\n");
        return;
    }

    struct ListNode *cur = head;
    struct ListNode *prev = NULL;
    while (cur != NULL && cur != target) {
        prev = cur;
        cur = cur->next;
    }
    if (prev == NULL) head = cur->next;
    else prev->next = cur->next;

    removeHash(roll);
    free(cur);
    count--;
    saveToFile();
    printf("Student deleted.\n");
}

/* ---------- MAIN ---------- */

int main() {
    int choice;
    loadFromFile();

    do {
        printf("\n===== STUDENT RECORD SYSTEM =====\n");
        printf("1. Add student\n");
        printf("2. Display all\n");
        printf("3. Search by roll number\n");
        printf("4. Update\n");
        printf("5. Delete\n");
        printf("6. Search by name\n");
        printf("7. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: searchByName(); break;
            case 7: printf("Goodbye.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 7);

    freeAll();
    return 0;
}
