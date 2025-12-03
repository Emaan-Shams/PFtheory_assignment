#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "members.dat"

typedef struct {
    int id;
    char name[100];
    char batch[20];
    char membership[10];
    char regDate[11];
    char dob[11];
    char interest[10];
} Student;

typedef struct {
    Student *arr;
    int size;
    int capacity;
} Database;

void die(const char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(EXIT_FAILURE);
}

void ensureCapacity(Database *db, int minCap) {
    if (db->capacity >= minCap) return;
    int newCap = db->capacity ? db->capacity : 8;
    while (newCap < minCap) newCap *= 2;
    Student *p = (Student *)realloc(db->arr, newCap * sizeof(Student));
    if (!p) die("realloc failed");
    db->arr = p;
    db->capacity = newCap;
}

int indexById(const Database *db, int id) {
    int i;
    for (i = 0; i < db->size; i++) {
        if (db->arr[i].id == id) return i;
    }
    return -1;
}

void printStudent(const Student *s) {
    printf("ID:%d | Name:%s | Batch:%s | Membership:%s | Reg:%s | DOB:%s | Interest:%s\n",
           s->id, s->name, s->batch, s->membership, s->regDate, s->dob, s->interest);
}

void loadDatabase(Database *db, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    db->arr = NULL;
    db->size = 0;
    db->capacity = 0;
    if (!fp) return;
    Student temp;
    int i;
    while (fread(&temp, sizeof(Student), 1, fp) == 1) {
        ensureCapacity(db, db->size + 1);
        db->arr[db->size++] = temp;
    }
    fclose(fp);
}

void saveDatabase(const Database *db, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) die("cannot open file for writing");
    int written = fwrite(db->arr, sizeof(Student), db->size, fp);
    if (written != db->size) {
        fclose(fp);
        die("failed to write all records");
    }
    fclose(fp);
}

void addStudent(Database *db, const Student *s, const char *filename) {
    if (indexById(db, s->id) != -1) {
        printf("Duplicate ID. Registration rejected.\n");
        return;
    }
    FILE *fp = fopen(filename, "ab");
    if (!fp) die("cannot open file for appending");
    if (fwrite(s, sizeof(Student), 1, fp) != 1) {
        fclose(fp);
        die("failed to append record");
    }
    fclose(fp);
    ensureCapacity(db, db->size + 1);
    db->arr[db->size++] = *s;
}

void updateStudent(Database *db, int studentID, const char *filename) {
    int idx = indexById(db, studentID);
    if (idx == -1) {
        printf("Student ID not found.\n");
        return;
    }
    int choice;
    printf("Update 1) Batch 2) Membership 3) Interest 4) Name 5) RegDate 6) DOB: ");
    scanf("%d", &choice);
    int c = getchar();
    if (c != '\n' && c != EOF) { }
    if (choice == 1) {
        printf("Enter new batch (CS/SE/Cyber Security/AI): ");
        fgets(db->arr[idx].batch, sizeof(db->arr[idx].batch), stdin);
        db->arr[idx].batch[strcspn(db->arr[idx].batch, "\n")] = 0;
    } else if (choice == 2) {
        printf("Enter new membership (IEEE/ACM): ");
        fgets(db->arr[idx].membership, sizeof(db->arr[idx].membership), stdin);
        db->arr[idx].membership[strcspn(db->arr[idx].membership, "\n")] = 0;
    } else if (choice == 3) {
        printf("Enter new interest (IEEE/ACM/Both): ");
        fgets(db->arr[idx].interest, sizeof(db->arr[idx].interest), stdin);
        db->arr[idx].interest[strcspn(db->arr[idx].interest, "\n")] = 0;
    } else if (choice == 4) {
        printf("Enter new name: ");
        fgets(db->arr[idx].name, sizeof(db->arr[idx].name), stdin);
        db->arr[idx].name[strcspn(db->arr[idx].name, "\n")] = 0;
    } else if (choice == 5) {
        printf("Enter new registration date (YYYY-MM-DD): ");
        fgets(db->arr[idx].regDate, sizeof(db->arr[idx].regDate), stdin);
        db->arr[idx].regDate[strcspn(db->arr[idx].regDate, "\n")] = 0;
    } else if (choice == 6) {
        printf("Enter new DOB (YYYY-MM-DD): ");
        fgets(db->arr[idx].dob, sizeof(db->arr[idx].dob), stdin);
        db->arr[idx].dob[strcspn(db->arr[idx].dob, "\n")] = 0;
    } else {
        printf("Invalid choice.\n");
        return;
    }

    FILE *fp = fopen(filename, "rb+");
    if (!fp) die("cannot open file to update");
    Student temp;
    int found = 0;
    while (fread(&temp, sizeof(Student), 1, fp) == 1) {
        if (temp.id == studentID) {
            fseek(fp, -((long)sizeof(Student)), SEEK_CUR);
            if (fwrite(&db->arr[idx], sizeof(Student), 1, fp) != 1) {
                fclose(fp);
                die("failed to write updated record");
            }
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found) printf("Warning: record not found in file during update.\n");
}

void deleteStudent(Database *db, int studentID, const char *filename) {
    int idx = indexById(db, studentID);
    if (idx == -1) {
        printf("Student ID not found.\n");
        return;
    }
    FILE *in = fopen(filename, "rb");
    if (!in) die("cannot open source file for deletion");
    FILE *out = fopen("members.tmp", "wb");
    if (!out) {
        fclose(in);
        die("cannot open temp file for deletion");
    }

    Student temp;
    while (fread(&temp, sizeof(Student), 1, in) == 1) {
        if (temp.id != studentID) {
            if (fwrite(&temp, sizeof(Student), 1, out) != 1) {
                fclose(in); fclose(out);
                die("failed to write temp during deletion");
            }
        }
    }
    fclose(in);
    fclose(out);

    if (remove(filename) != 0) die("failed to remove original file");
    if (rename("members.tmp", filename) != 0) die("failed to rename temp file");

    int i;
    for (i = idx; i < db->size - 1; i++) db->arr[i] = db->arr[i + 1];
    db->size--;
}

void displayAll(const Database *db) {
    int i;
    if (db->size == 0) {
        printf("No records.\n");
        return;
    }
    for (i = 0; i < db->size; i++) printStudent(&db->arr[i]);
}

void reportBatch(const Database *db, const char *batch, const char *membership, const char *interest) {
    int i;
    printf("Report: Batch=%s Membership=%s Interest=%s\n", batch, membership, interest);
    for (i = 0; i < db->size; i++) {
        int okBatch = strcmp(batch, "ANY") == 0 || strcmp(db->arr[i].batch, batch) == 0;
        int okMembership = strcmp(membership, "ANY") == 0 || strcmp(db->arr[i].membership, membership) == 0;
        int okInterest = strcmp(interest, "ANY") == 0 || strcmp(db->arr[i].interest, interest) == 0;
        if (okBatch && okMembership && okInterest) printStudent(&db->arr[i]);
    }
}

Student readStudent() {
    Student s;
    int c;
    printf("Enter Student ID: ");
    scanf("%d", &s.id);
    c = getchar();
    printf("Enter Full Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0;
    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    fgets(s.batch, sizeof(s.batch), stdin);
    s.batch[strcspn(s.batch, "\n")] = 0;
    printf("Enter Membership (IEEE/ACM): ");
    fgets(s.membership, sizeof(s.membership), stdin);
    s.membership[strcspn(s.membership, "\n")] = 0;
    printf("Enter Registration Date (YYYY-MM-DD): ");
    fgets(s.regDate, sizeof(s.regDate), stdin);
    s.regDate[strcspn(s.regDate, "\n")] = 0;
    printf("Enter Date of Birth (YYYY-MM-DD): ");
    fgets(s.dob, sizeof(s.dob), stdin);
    s.dob[strcspn(s.dob, "\n")] = 0;
    printf("Enter Interest (IEEE/ACM/Both): ");
    fgets(s.interest, sizeof(s.interest), stdin);
    s.interest[strcspn(s.interest, "\n")] = 0;
    return s;
}

int main() {
    Database db = {0};
    loadDatabase(&db, FILENAME);

    int choice;
    for (;;) {
        printf("\nMenu:\n");
        printf("1. Register new student\n");
        printf("2. Update student\n");
        printf("3. Delete student\n");
        printf("4. View all registrations\n");
        printf("5. Generate batch-wise report\n");
        printf("6. Save database\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) die("invalid choice input");
        int c = getchar();

        if (choice == 1) {
            Student s = readStudent();
            addStudent(&db, &s, FILENAME);
        } else if (choice == 2) {
            int id;
            printf("Enter Student ID to update: ");
            scanf("%d", &id);
            c = getchar();
            updateStudent(&db, id, FILENAME);
        } else if (choice == 3) {
            int id;
            printf("Enter Student ID to delete: ");
            scanf("%d", &id);
            c = getchar();
            deleteStudent(&db, id, FILENAME);
        } else if (choice == 4) {
            displayAll(&db);
        } else if (choice == 5) {
            char batch[20], membership[10], interest[10];
            int c2;
            printf("Enter Batch (CS/SE/Cyber Security/AI or ANY): ");
            c2 = getchar(); if (c2 != '\n' && c2 != EOF) { }
            fgets(batch, sizeof(batch), stdin);
            batch[strcspn(batch, "\n")] = 0;
            printf("Enter Membership (IEEE/ACM or ANY): ");
            fgets(membership, sizeof(membership), stdin);
            membership[strcspn(membership, "\n")] = 0;
            printf("Enter Interest (IEEE/ACM/Both or ANY): ");
            fgets(interest, sizeof(interest), stdin);
            interest[strcspn(interest, "\n")] = 0;
            reportBatch(&db, batch, membership, interest);
        } else if (choice == 6) {
            saveDatabase(&db, FILENAME);
            printf("Database saved.\n");
        } else if (choice == 7) {
            saveDatabase(&db, FILENAME);
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    free(db.arr);
    return 0;
}

