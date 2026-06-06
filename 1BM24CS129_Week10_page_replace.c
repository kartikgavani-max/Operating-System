#include <stdio.h>

void FIFO(int pages[], int n, int frames) {
    int frame[20], i, j, k = 0, flag, faults = 0;

    for(i = 0; i < frames; i++)
        frame[i] = -1;

    for(i = 0; i < n; i++) {
        flag = 0;

        for(j = 0; j < frames; j++) {
            if(frame[j] == pages[i]) {
                flag = 1;
                break;
            }
        }

        if(flag == 0) {
            frame[k] = pages[i];
            k = (k + 1) % frames;
            faults++;
        }
    }

    printf("\nFIFO Page Faults = %d\n", faults);
}

void LRU(int pages[], int n, int frames) {
    int frame[20], time[20];
    int i, j, pos, faults = 0, count = 0, flag;

    for(i = 0; i < frames; i++)
        frame[i] = -1;

    for(i = 0; i < n; i++) {
        flag = 0;

        for(j = 0; j < frames; j++) {
            if(frame[j] == pages[i]) {
                count++;
                time[j] = count;
                flag = 1;
                break;
            }
        }

        if(flag == 0) {
            pos = 0;

            for(j = 1; j < frames; j++) {
                if(frame[j] == -1) {
                    pos = j;
                    break;
                }

                if(time[j] < time[pos])
                    pos = j;
            }

            frame[pos] = pages[i];
            count++;
            time[pos] = count;
            faults++;
        }
    }

    printf("LRU Page Faults = %d\n", faults);
}

void Optimal(int pages[], int n, int frames) {
    int frame[20];
    int i, j, k, pos, faults = 0;
    int flag, farthest, found;

    for(i = 0; i < frames; i++)
        frame[i] = -1;

    for(i = 0; i < n; i++) {
        flag = 0;

        for(j = 0; j < frames; j++) {
            if(frame[j] == pages[i]) {
                flag = 1;
                break;
            }
        }

        if(flag == 0) {
            pos = -1;

            for(j = 0; j < frames; j++) {
                if(frame[j] == -1) {
                    pos = j;
                    break;
                }
            }

            if(pos == -1) {
                farthest = i;

                for(j = 0; j < frames; j++) {
                    found = 0;

                    for(k = i + 1; k < n; k++) {
                        if(frame[j] == pages[k]) {
                            if(k > farthest) {
                                farthest = k;
                                pos = j;
                            }
                            found = 1;
                            break;
                        }
                    }

                    if(!found) {
                        pos = j;
                        break;
                    }
                }
            }

            frame[pos] = pages[i];
            faults++;
        }
    }

    printf("Optimal Page Faults = %d\n", faults);
}

int main() {
    int n, frames, i;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    int pages[n];

    printf("Enter page reference string:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    FIFO(pages, n, frames);
    LRU(pages, n, frames);
    Optimal(pages, n, frames);

    return 0;
}