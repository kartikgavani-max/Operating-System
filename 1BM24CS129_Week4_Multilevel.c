#include <stdio.h>

struct Process {
    int pid;
    int bt;
    int wt;
    int tat;
};

void calculateFCFS(struct Process p[], int n) {
    int i;

    p[0].wt = 0;

    for(i = 1; i < n; i++) {
        p[i].wt = p[i - 1].wt + p[i - 1].bt;
    }

    for(i = 0; i < n; i++) {
        p[i].tat = p[i].wt + p[i].bt;
    }
}

void display(struct Process p[], int n, char queueName[]) {
    int i;
    float avgWT = 0, avgTAT = 0;

    printf("\n%s Queue:\n", queueName);
    printf("PID\tBT\tWT\tTAT\n");

    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n",
               p[i].pid,
               p[i].bt,
               p[i].wt,
               p[i].tat);

        avgWT += p[i].wt;
        avgTAT += p[i].tat;
    }

    printf("Average Waiting Time = %.2f\n", avgWT / n);
    printf("Average Turnaround Time = %.2f\n", avgTAT / n);
}

int main() {
    int ns, nu, i;

    printf("Enter number of System Processes: ");
    scanf("%d", &ns);

    struct Process system[ns];

    for(i = 0; i < ns; i++) {
        system[i].pid = i + 1;
        printf("Enter Burst Time for System Process P%d: ", i + 1);
        scanf("%d", &system[i].bt);
    }

    printf("\nEnter number of User Processes: ");
    scanf("%d", &nu);

    struct Process user[nu];

    for(i = 0; i < nu; i++) {
        user[i].pid = i + 1;
        printf("Enter Burst Time for User Process P%d: ", i + 1);
        scanf("%d", &user[i].bt);
    }

    // FCFS Scheduling within each queue
    calculateFCFS(system, ns);
    calculateFCFS(user, nu);

    printf("\n===== Multi-Level Queue Scheduling =====\n");
    printf("Priority Order: System Queue > User Queue\n");

    display(system, ns, "System");
    display(user, nu, "User");

    return 0;
}