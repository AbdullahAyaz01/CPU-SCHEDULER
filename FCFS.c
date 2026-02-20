#include <stdio.h>

void first_come_first_serve(int n, int at[], int bt[]) {
    int current_time = 0;
    float total_wt = 0, total_tat = 0, total_rt = 0;
    int total_burst = 0;

    for (int i = 0; i < n; i++) {
        if (current_time < at[i])
            current_time = at[i];
        int response = current_time - at[i];
        int waiting = response;
        int tat = waiting + bt[i];

        total_rt += response;
        total_wt += waiting;
        total_tat += tat;
        total_burst += bt[i];

        current_time += bt[i];
    }

    int makespan = current_time;
    float avg_wt = total_wt / n;
    float avg_tat = total_tat / n;
    float avg_rt = total_rt / n;
    float throughput = (float)n / makespan;
    float cpu_util = (float)total_burst / makespan * 100.0;

    printf("\n=== FIRST COME FIRST SERVE ===\n");
    printf("Avg Waiting Time     : %.2f\n", avg_wt);
    printf("Avg Turnaround Time  : %.2f\n", avg_tat);
    printf("Avg Response Time    : %.2f\n", avg_rt);
    printf("Throughput (proc/sec): %.2f\n", throughput);
    printf("CPU Utilization (%%)  : %.2f\n", cpu_util);
}
