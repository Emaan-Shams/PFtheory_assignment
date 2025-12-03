#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int popularity;
    int lastAccessed;
};

int main() {
    int capacity, Q;
    printf("Enter shelf capacity and number of operations: ");
    scanf("%d %d", &capacity, &Q);


    struct Book shelf[capacity];
    int count = 0;
    int time = 0;
    int i;

    for (i = 0; i < Q; i++) {
        char operation[10];
        int x, y;
        printf("Enter operation (ADD or ACCESS): ");
		scanf("%s", operation);
		

        if (strcmp(operation, "ADD") == 0) {
            scanf("%d %d", &x, &y);
            int found = 0;
            int j;
            for (j = 0; j < count; j++) {
                if (shelf[j].id == x) {
                    shelf[j].popularity = y;
                    shelf[j].lastAccessed = time++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (count < capacity) {
                    shelf[count].id = x;
                    shelf[count].popularity = y;
                    shelf[count].lastAccessed = time++;
                    count++;
                } else {
                    int oldest = 0;
                    for (j = 1; j < count; j++) {
                        if (shelf[j].lastAccessed < shelf[oldest].lastAccessed) {
                            oldest = j;
                        }
                    }
                    shelf[oldest].id = x;
                    shelf[oldest].popularity = y;
                    shelf[oldest].lastAccessed = time++;
                }
            }
        } else if (strcmp(operation, "ACCESS") == 0) {
            scanf("%d", &x);
            int found = 0;
            int j;
            for (j = 0; j < count; j++) {
                if (shelf[j].id == x) {
                    printf("%d\n", shelf[j].popularity);
                    shelf[j].lastAccessed = time++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("-1\n");
            }
        }
    }

    return 0;
}

