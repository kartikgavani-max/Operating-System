#include <stdio.h>

struct Task {
    int taskNo;
    int executionTime;
    int period;
};

int main() {
    int n, i, j;
    float utilization = 0;

    printf("Enter number of tasks: ");
    scanf("%d", &n);

    struct Task t[n], temp;

    for(i = 0; i < n; i++) {
        t[i].taskNo = i + 1;

        printf("\nTask %d\n", i + 1);
        printf("Execution Time: ");
        scanf("%d", &t[i].executionTime);

        printf("Period: ");
        scanf("%d", &t[i].period);

        utilization += (float)t[i].executionTime / t[i].period;
    }

    // Sort tasks by period (smaller period => higher priority)
    for(i = 0; i < n - 1; i++) {
        for(j = i + 1; j < n; j++) {
            if(t[i].period > t[j].period) {
                temp = t[i];
                t[i] = t[j];
                t[j] = temp;
            }
        }
    }

    printf("\n--- Rate Monotonic Scheduling Priority Order ---\n");
    printf("Higher Priority -> Lower Priority\n");

    printf("\nTask\tExecution Time\tPeriod\tPriority\n");

    for(i = 0; i < n; i++) {
        printf("T%d\t%d\t\t%d\tP%d\n",
               t[i].taskNo,
               t[i].executionTime,
               t[i].period,
               i + 1);
    }

    printf("\nCPU Utilization = %.4f\n", utilization);

    float bound = n * (pow(2.0, 1.0/n) - 1);

    printf("Schedulability Bound = %.4f\n", bound);

    if(utilization <= bound)
        printf("Task Set is Schedulable under RMS.\n");
    else
        printf("Task Set may not be Schedulable under RMS.\n");

    return 0;
}