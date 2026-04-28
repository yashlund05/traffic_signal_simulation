#include <stdio.h>

#define MAX 100

int main() {
    int n;
    int arrival[MAX], service[MAX];

    int i;
    int teller1_free = 0, teller2_free = 0;
    int wait1 = 0, wait2 = 0;
    int total_wait_1 = 0, total_wait_2 = 0;

    printf("Enter number of customers: ");
    scanf("%d", &n);

    printf("Enter arrival times:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &arrival[i]);
    }

    printf("Enter service times:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &service[i]);
    }

    // -------- Simulation with ONE teller --------
    teller1_free = 0;
    for (i = 0; i < n; i++) {

        if (arrival[i] >= teller1_free) {
            wait1 = 0;
            teller1_free = arrival[i] + service[i];
        } else {
            wait1 = teller1_free - arrival[i];
            teller1_free = teller1_free + service[i];
        }

        total_wait_1 += wait1;
    }

    // -------- Simulation with TWO tellers --------
    teller1_free = 0;
    teller2_free = 0;

    for (i = 0; i < n; i++) {
        int chosen_wait;

        // Choose the teller who becomes free first
        if (teller1_free <= teller2_free) {
            if (arrival[i] >= teller1_free) {
                chosen_wait = 0;
                teller1_free = arrival[i] + service[i];
            } else {
                chosen_wait = teller1_free - arrival[i];
                teller1_free += service[i];
            }
        } else {
            if (arrival[i] >= teller2_free) {
                chosen_wait = 0;
                teller2_free = arrival[i] + service[i];
            } else {
                chosen_wait = teller2_free - arrival[i];
                teller2_free += service[i];
            }
        }

        total_wait_2 += chosen_wait;
    }

    printf("\nTotal waiting time with 1 teller: %d", total_wait_1);
    printf("\nTotal waiting time with 2 tellers: %d\n", total_wait_2);

    return 0;
}
