#include <stdio.h>

struct Task {
    int id;
    int executionTime;
    int deadline;
};

struct Process {
    int pid;
    int share;
};

void EDF() {
    int n, i, j;
    struct Task t[20], temp;

    printf("\nEnter number of tasks: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        t[i].id = i + 1;

        printf("\nTask %d\n", i + 1);
        printf("Execution Time: ");
        scanf("%d", &t[i].executionTime);

        printf("Deadline: ");
        scanf("%d", &t[i].deadline);
    }

    // Sort tasks based on earliest deadline
    for(i = 0; i < n - 1; i++) {
        for(j = i + 1; j < n; j++) {
            if(t[i].deadline > t[j].deadline) {
                temp = t[i];
                t[i] = t[j];
                t[j] = temp;
            }
        }
    }

    printf("\n===== Earliest Deadline First Scheduling =====\n");
    printf("Task\tExecution Time\tDeadline\n");

    for(i = 0; i < n; i++) {
        printf("T%d\t%d\t\t%d\n",
               t[i].id,
               t[i].executionTime,
               t[i].deadline);
    }
}

void ProportionalScheduling() {
    int n, i;
    float totalShare = 0;

    printf("\nEnter number of processes: ");
    scanf("%d", &n);

    struct Process p[20];

    for(i = 0; i < n; i++) {
        p[i].pid = i + 1;

        printf("Enter CPU Share for Process P%d: ", i + 1);
        scanf("%d", &p[i].share);

        totalShare += p[i].share;
    }

    printf("\n===== Proportional Share Scheduling =====\n");
    printf("Process\tShare\tCPU Allocation(%%)\n");

    for(i = 0; i < n; i++) {
        float allocation = (p[i].share / totalShare) * 100;

        printf("P%d\t%d\t%.2f%%\n",
               p[i].pid,
               p[i].share,
               allocation);
    }
}

int main() {
    int choice;

    do {
        printf("\n\n===== Real-Time CPU Scheduling =====");
        printf("\n1. Earliest Deadline First (EDF)");
        printf("\n2. Proportional Share Scheduling");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                EDF();
                break;

            case 2:
                ProportionalScheduling();
                break;

            case 3:
                printf("\nExiting Program...\n");
                break;

            default:
                printf("\nInvalid Choice!");
        }

    } while(choice != 3);

    return 0;
}