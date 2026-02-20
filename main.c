#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void first_come_first_serve(int n, int at[], int bt[]);
void shortest_job_first(int n, int at[], int bt[]);
void round_robin(int n, int at[], int bt[], int tq);
void priority_scheduling(int n, int at[], int bt[], int prio[]);
void multi_level_queue(int n, int at[], int bt[], int cat[]);
void multi_level_feedback_queue(int n, int at[], int bt[], int prio[], int cat[]);

int main() {
    int n;
    int arrival[MAX], burst[MAX], priority[MAX], category[MAX];

    printf("Enter number of processes (max %d): ", MAX);
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nProcess %d:\n", i + 1);
        printf("  Arrival time: ");
        scanf("%d", &arrival[i]);
        printf("  Burst time: ");
        scanf("%d", &burst[i]);
        printf("  Priority ( high = 1 ): ");
        scanf("%d", &priority[i]);
        do {
        printf("  Category ( 0=system, 1=interactive, 2=background ): ");
        scanf("%d", &category[i]);

        if (category[i] < 0 || category[i] > 2) {
            printf("Invalid category, Please enter 0, 1 or 2:\n");
        }
    } while (category[i] < 0 || category[i] > 2);}
    printf("================================================================================\n");
    printf("RUNNING OUR 6 SCHEDULING ALGORITHMS\n");
    printf("================================================================================\n");

    first_come_first_serve(n, arrival, burst);
    shortest_job_first(n, arrival, burst);
    round_robin(n, arrival, burst, 4);
    priority_scheduling(n, arrival, burst, priority);
    multi_level_queue(n, arrival, burst, category);
    multi_level_feedback_queue(n, arrival, burst, priority, category);

    return 0;}
