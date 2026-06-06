#include <stdio.h>

int main() {
    int n, m, i, j, k;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resource types: ");
    scanf("%d", &m);

    int alloc[n][m], req[n][m];
    int avail[m];

    printf("\nEnter Allocation Matrix:\n");
    for(i = 0; i < n; i++) {
        for(j = 0; j < m; j++) {
            scanf("%d", &alloc[i][j]);
        }
    }

    printf("\nEnter Request Matrix:\n");
    for(i = 0; i < n; i++) {
        for(j = 0; j < m; j++) {
            scanf("%d", &req[i][j]);
        }
    }

    printf("\nEnter Available Resources:\n");
    for(i = 0; i < m; i++) {
        scanf("%d", &avail[i]);
    }

    int finish[n], safeSeq[n];
    int count = 0;

    // Initialize finish array
    for(i = 0; i < n; i++) {
        int flag = 0;

        for(j = 0; j < m; j++) {
            if(alloc[i][j] != 0) {
                flag = 1;
                break;
            }
        }

        if(flag == 0)
            finish[i] = 1;
        else
            finish[i] = 0;
    }

    while(count < n) {
        int found = 0;

        for(i = 0; i < n; i++) {
            if(finish[i] == 0) {

                for(j = 0; j < m; j++) {
                    if(req[i][j] > avail[j])
                        break;
                }

                if(j == m) {
                    for(k = 0; k < m; k++)
                        avail[k] += alloc[i][k];

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if(found == 0)
            break;
    }

    int deadlock = 0;

    for(i = 0; i < n; i++) {
        if(finish[i] == 0) {
            deadlock = 1;
            break;
        }
    }

    if(deadlock) {
        printf("\nDeadlock Detected!\n");
        printf("Processes involved in deadlock: ");

        for(i = 0; i < n; i++) {
            if(finish[i] == 0)
                printf("P%d ", i);
        }
    } else {
        printf("\nNo Deadlock Detected.\n");
        printf("Execution Sequence: ");

        for(i = 0; i < count; i++) {
            printf("P%d", safeSeq[i]);

            if(i != count - 1)
                printf(" -> ");
        }
    }

    printf("\n");
    return 0;
}