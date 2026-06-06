#include <stdio.h>

#define N 5

int state[N];
int fork_avail[N] = {1,1,1,1,1};

void take_fork(int p) {
    if(fork_avail[p] && fork_avail[(p + 1) % N]) {
        fork_avail[p] = 0;
        fork_avail[(p + 1) % N] = 0;
        state[p] = 1;
        printf("Philosopher %d is Eating\n", p + 1);
    }
    else {
        printf("Philosopher %d is Waiting\n", p + 1);
    }
}

void put_fork(int p) {
    if(state[p] == 1) {
        fork_avail[p] = 1;
        fork_avail[(p + 1) % N] = 1;
        state[p] = 0;
        printf("Philosopher %d finished Eating\n", p + 1);
    }
}

int main() {
    int ch, p;

    while(1) {
        printf("\nDining Philosopher Problem");
        printf("\n1. Take Fork");
        printf("\n2. Put Fork");
        printf("\n3. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch(ch) {
            case 1:
                printf("Enter Philosopher Number (1-5): ");
                scanf("%d", &p);
                take_fork(p - 1);
                break;

            case 2:
                printf("Enter Philosopher Number (1-5): ");
                scanf("%d", &p);
                put_fork(p - 1);
                break;

            case 3:
                return 0;

            default:
                printf("Invalid Choice\n");
        }
    }

    return 0;
}