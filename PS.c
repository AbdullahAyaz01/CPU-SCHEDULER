#include <stdio.h>
#include <limits.h>

#define MAX 100 

void priority_scheduling(int n, int at[], int bt[], int prio[]) {
    int completed[MAX] = {0}; 
    int first_time[MAX];

    for (int i = 0; i < n; i++) {
        first_time[i] = -1;
    }

    int current_time = 0;
    float total_wt = 0, total_tat = 0, total_rt = 0;
    int total_burst = 0;
    for (int i = 0; i < n; i++) total_burst += bt[i];

    int completed_count = 0;

    while (completed_count < n) {
        int next = -1;
        int high_prio = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!completed[i] && at[i] <= current_time && prio[i] < high_prio) {
                high_prio = prio[i];
                next = i;
            }
        }

        if (next == -1) {
            current_time++;
            continue;
        }

        completed[next] = 1;
        completed_count++;

        if (current_time < at[next])
            current_time = at[next];

        if (first_time[next] == -1)
            first_time[next] = current_time;

        int rt = first_time[next] - at[next];
        int wt = rt;
        int tat = wt + bt[next];

        total_rt += rt;
        total_wt += wt;
        total_tat += tat;
        current_time += bt[next];
    }

    int makespan = current_time;
    float avg_wt = total_wt / n;
    float avg_tat = total_tat / n;
    float avg_rt = total_rt / n;
    float throughput = (float)n / makespan;
    float cpu_util = (float)total_burst / makespan * 100.0;

    printf("\n=== PRIORITY SCHEDULING ===\n");
    printf("Avg Waiting Time     : %.2f\n", avg_wt);
    printf("Avg Turnaround Time  : %.2f\n", avg_tat);
    printf("Avg Response Time    : %.2f\n", avg_rt);
    printf("Throughput (proc/sec): %.2f\n", throughput);
    printf("CPU Utilization (%%)  : %.2f\n", cpu_util);
}
