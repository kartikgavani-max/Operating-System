#include <stdio.h>

int mutex = 1;
int full = 0;
int empty = 5, x = 0;

int wait(int s) {
    return (--s);
}

int signal(int s) {
    return (++s);
}

int main() {
    int n, ch;

    printf("\n1. Producer");
    printf("\n2. Consumer");
    printf("\n3. Exit");

    while(1) {
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch) {
            case 1:
                if((mutex == 1) && (empty != 0)) {
                    mutex = wait(mutex);
                    full = signal(full);
                    empty = wait(empty);
                    x++;
                    printf("Producer produces item %d\n", x);
                    mutex = signal(mutex);
                }
                else {
                    printf("Buffer is Full!\n");
                }
                break;

            case 2:
                if((mutex == 1) && (full != 0)) {
                    mutex = wait(mutex);
                    full = wait(full);
                    empty = signal(empty);
                    printf("Consumer consumes item %d\n", x);
                    x--;
                    mutex = signal(mutex);
                }
                else {
                    printf("Buffer is Empty!\n");
                }
                break;

            case 3:
                return 0;

            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}