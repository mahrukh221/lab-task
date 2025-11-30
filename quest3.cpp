#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char dept[20];
    char designation[20];
    float salary;
    char joiningDate[20];
    char phone[20];
    char email[50];
    int experience;
};

int main() {
    struct Employee e[100];
    int n, choice;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        printf("ID: ");
        scanf("%d", &e[i].id);
        printf("Name: ");
        scanf("%s", e[i].name);
        printf("Department (IT/HR/Finance/Marketing/Operations): ");
        scanf("%s", e[i].dept);
        printf("Designation (Intern/Junior/Senior/Manager/Director): ");
        scanf("%s", e[i].designation);
        printf("Salary: ");
        scanf("%f", &e[i].salary);
        printf("Joining Date: ");
        scanf("%s", e[i].joiningDate);
        printf("Phone: ");
        scanf("%s", e[i].phone);
        printf("Email: ");
        scanf("%s", e[i].email);
        printf("Years of experience: ");
        scanf("%d", &e[i].experience);
    }

    while(1) {
        printf("\n1. Search Employee\n2. Department Salary Stats\n3. Annual Appraisal\n4. Promotion Eligible\n5. Exit\n");
        scanf("%d", &choice);

        if(choice == 1) {
            char key[50];
            printf("Enter name or department or designation to search: ");
            scanf("%s", key);
            for(int i = 0; i < n; i++) {
                if(strcmp(e[i].name, key) == 0 || strcmp(e[i].dept, key) == 0 || strcmp(e[i].designation, key) == 0) {
                    printf("%d %s %s %s %.2f %s %s %s %d\n", e[i].id, e[i].name, e[i].dept, e[i].designation, e[i].salary, e[i].joiningDate, e[i].phone, e[i].email, e[i].experience);
                }
            }
        }

        else if(choice == 2) {
            char d[20];
            float total = 0;
            int count = 0;
            printf("Enter department: ");
            scanf("%s", d);
            for(int i = 0; i < n; i++) {
                if(strcmp(e[i].dept, d) == 0) {
                    total += e[i].salary;
                    count++;
                }
            }
            if(count > 0) printf("Average Salary: %.2f\n", total / count);
            else printf("No record\n");
        }

        else if(choice == 3) {
            int id;
            float inc;
            printf("Enter Employee ID: ");
            scanf("%d", &id);
            printf("Enter increment percentage (5-15): ");
            scanf("%f", &inc);
            for(int i = 0; i < n; i++) {
                if(e[i].id == id) {
                    e[i].salary += e[i].salary * inc / 100;
                    printf("New Salary: %.2f\n", e[i].salary);
                }
            }
        }

        else if(choice == 4) {
            for(int i = 0; i < n; i++) {
                if(e[i].experience > 3) {
                    printf("%d %s %s %d years\n", e[i].id, e[i].name, e[i].designation, e[i].experience);
                }
            }
        }

        else if(choice == 5) break;
    }

    return 0;
}

