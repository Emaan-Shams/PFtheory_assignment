#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char designation[50];
    float salary;
};

void displayEmployees(struct Employee employees[], int n) {
    int i;
    printf("\n--- Employee Records ---\n");
    printf("ID\tName\t\tDesignation\t\tSalary\n");
    printf("-----------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%-10s\t%-15s\t%.2f\n", employees[i].id, employees[i].name, employees[i].designation, employees[i].salary);
    }
}

void findHighestSalary(struct Employee employees[], int n) {
    int i, maxIndex = 0;
    for (i = 1; i < n; i++) {
        if (employees[i].salary > employees[maxIndex].salary) {
            maxIndex = i;
        }
    }
    printf("\nEmployee with Highest Salary:\n");
    printf("ID: %d, Name: %s, Designation: %s, Salary: %.2f\n",
           employees[maxIndex].id, employees[maxIndex].name,
           employees[maxIndex].designation, employees[maxIndex].salary);
}

void searchEmployee(struct Employee employees[], int n) {
    int choice, i;
    printf("\nSearch Employee:\n1. By ID\n2. By Name\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int id;
        printf("Enter ID to search: ");
        scanf("%d", &id);
        for (i = 0; i < n; i++) {
            if (employees[i].id == id) {
                printf("Employee Found: ID=%d, Name=%s, Designation=%s, Salary=%.2f\n",
                       employees[i].id, employees[i].name, employees[i].designation, employees[i].salary);
                return;
            }
        }
    } else if (choice == 2) {
        char name[50];
        printf("Enter Name to search: ");
        scanf("%s", name);
        for (i = 0; i < n; i++) {
            if (strcmp(employees[i].name, name) == 0) {
                printf("Employee Found: ID=%d, Name=%s, Designation=%s, Salary=%.2f\n",
                       employees[i].id, employees[i].name, employees[i].designation, employees[i].salary);
                return;
            }
        }
    }
    printf("Employee not found!\n");
}

void giveBonus(struct Employee employees[], int n, float threshold) {
    int i;
    for (i = 0; i < n; i++) {
        if (employees[i].salary < threshold) {
            employees[i].salary = employees[i].salary * 1.10;
        }
    }
}

int main() {
    int n, i;
    printf("Enter number of employees: ");
    scanf("%d", &n);

    struct Employee employees[n];

    for (i = 0; i < n; i++) {
        printf("\nEnter details for Employee %d:\n", i + 1);
        printf("ID: ");
        scanf("%d", &employees[i].id);
        printf("Name: ");
        scanf("%s", employees[i].name);
        printf("Designation: ");
        scanf("%s", employees[i].designation);
        printf("Salary: ");
        scanf("%f", &employees[i].salary);
    }

    displayEmployees(employees, n);
    findHighestSalary(employees, n);
    searchEmployee(employees, n);

    float threshold;
    printf("\nEnter salary threshold for bonus: ");
    scanf("%f", &threshold);
    giveBonus(employees, n, threshold);

    printf("\nAfter applying bonus (for salaries < %.2f):\n", threshold);
    displayEmployees(employees, n);

    return 0;
}

