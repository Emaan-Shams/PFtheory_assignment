#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <error.h>

#define INITIAL_CAPACITY 4
#define INPUT_BUF 4096

struct Buffer {
    char **lines;
    int size;
    int capacity;
};

void die(const char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(EXIT_FAILURE);
}

void ensureCapacity(struct Buffer *buf, int minCap) {
    if (buf->capacity >= minCap) return;
    int newCap = buf->capacity ? buf->capacity : INITIAL_CAPACITY;
    while (newCap < minCap) newCap *= 2;
    char **newLines = (char **)realloc(buf->lines, newCap * sizeof(char *));
    if (newLines == NULL) die("realloc failed while growing lines array");
    buf->lines = newLines;
    buf->capacity = newCap;
}

void shrinkToFit(struct Buffer *buf) {
    if (buf->size == 0) {
        free(buf->lines);
        buf->lines = NULL;
        buf->capacity = 0;
        return;
    }
    if (buf->capacity == buf->size) return;
    char **newLines = (char **)realloc(buf->lines, buf->size * sizeof(char *));
    if (newLines == NULL) die("realloc failed in shrinkToFit");
    buf->lines = newLines;
    buf->capacity = buf->size;
}

void insertLine(struct Buffer *buf, int index, const char *text) {
    int i;
    if (index < 0 || index > buf->size) die("insert index out of range");
    ensureCapacity(buf, buf->size + 1);
    for (i = buf->size; i > index; i--) {
        buf->lines[i] = buf->lines[i - 1];
    }
    size_t len = strlen(text);
    buf->lines[index] = (char *)malloc(len + 1);
    if (buf->lines[index] == NULL) die("malloc failed for new line");
    strcpy(buf->lines[index], text);
    buf->size++;
}

void deleteLine(struct Buffer *buf, int index) {
    int i;
    if (index < 0 || index >= buf->size) die("delete index out of range");
    free(buf->lines[index]);
    for (i = index; i < buf->size - 1; i++) {
        buf->lines[i] = buf->lines[i + 1];
    }
    buf->size--;
}

void printAllLines(const struct Buffer *buf) {
    int i;
    for (i = 0; i < buf->size; i++) {
        printf("%d: %s\n", i, buf->lines[i]);
    }
}

void freeAll(struct Buffer *buf) {
    int i;
    for (i = 0; i < buf->size; i++) {
        free(buf->lines[i]);
    }
    free(buf->lines);
    buf->lines = NULL;
    buf->size = 0;
    buf->capacity = 0;
}

void saveToFile(const struct Buffer *buf, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) die("failed to open file for writing");
    int i;
    for (i = 0; i < buf->size; i++) {
        if (fprintf(fp, "%s\n", buf->lines[i]) < 0) {
            fclose(fp);
            die("fprintf failed while saving");
        }
    }
    fclose(fp);
}

void loadFromFile(struct Buffer *buf, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) die("failed to open file for reading");

    freeAll(buf);
    buf->lines = NULL;
    buf->size = 0;
    buf->capacity = 0;

    char temp[INPUT_BUF];
    int i;
    while (fgets(temp, sizeof(temp), fp) != NULL) {
        size_t len = strlen(temp);
        if (len > 0 && temp[len - 1] == '\n') temp[len - 1] = '\0';
        insertLine(buf, buf->size, temp);
    }
    fclose(fp);
}

void readLineExact(char *temp, size_t tempSize, char **out) {
    if (fgets(temp, tempSize, stdin) == NULL) die("failed to read line");
    size_t len = strlen(temp);
    if (len > 0 && temp[len - 1] == '\n') temp[len - 1] = '\0';
    len = strlen(temp);
    char *p = (char *)malloc(len + 1);
    if (p == NULL) die("malloc failed for input line");
    strcpy(p, temp);
    *out = p;
}

int main() {
    struct Buffer buf;
    buf.lines = NULL;
    buf.size = 0;
    buf.capacity = 0;

    ensureCapacity(&buf, INITIAL_CAPACITY);

    int choice;
    int index;
    int i;
    char temp[INPUT_BUF];
    char *line = NULL;
    char filename[256];

    for (i = 0; ; i++) {
        printf("\nMenu:\n");
        printf("1. Insert line at index\n");
        printf("2. Delete line at index\n");
        printf("3. Print all lines\n");
        printf("4. Shrink to fit\n");
        printf("5. Save to file\n");
        printf("6. Load from file\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) die("invalid input for choice");
        int c = getchar();
        if (c != '\n' && c != EOF) { /* consume rest of line */ }

        if (choice == 1) {
            printf("Enter index: ");
            if (scanf("%d", &index) != 1) die("invalid index");
            c = getchar();
            if (c != '\n' && c != EOF) { }
            printf("Enter text: ");
            readLineExact(temp, sizeof(temp), &line);
            insertLine(&buf, index, line);
            free(line);
        } else if (choice == 2) {
            printf("Enter index: ");
            if (scanf("%d", &index) != 1) die("invalid index");
            c = getchar();
            if (c != '\n' && c != EOF) { }
            deleteLine(&buf, index);
        } else if (choice == 3) {
            printAllLines(&buf);
        } else if (choice == 4) {
            shrinkToFit(&buf);
            printf("Shrunk capacity to size=%d\n", buf.size);
        } else if (choice == 5) {
            printf("Enter filename to save: ");
            readLineExact(temp, sizeof(temp), &line);
            strncpy(filename, line, sizeof(filename) - 1);
            filename[sizeof(filename) - 1] = '\0';
            saveToFile(&buf, filename);
            free(line);
        } else if (choice == 6) {
            printf("Enter filename to load: ");
            readLineExact(temp, sizeof(temp), &line);
            strncpy(filename, line, sizeof(filename) - 1);
            filename[sizeof(filename) - 1] = '\0';
            loadFromFile(&buf, filename);
            free(line);
        } else if (choice == 7) {
            break;
        } else {
            printf("Invalid choice\n");
        }
    }

    freeAll(&buf);
    return 0;
}

