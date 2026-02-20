#include <stdio.h>
#include <limits.h>

void shortest_job_first(int n, int at[], int bt[]) {
    int completed[n];
    for (int i = 0; i < n; i++) completed[i] = 0;

    int current_time = 0;
    float total_wt = 0, total_tat = 0, total_rt = 0;
    int total_burst = 0;
    for (int i = 0; i < n; i++) total_burst += bt[i];

    int completed_count = 0;
    int first_time[n];
    for (int i = 0; i < n; i++){
      first_time[i] = -1;}
      
    while (completed_count < n) {
        int shortest = -1;
        int min_bt = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!completed[i] && at[i] <= current_time && bt[i] < min_bt) {
                min_bt = bt[i];
                shortest = i;
            }
        }

        if (shortest == -1) {
            current_time++;
            continue;
        }

        completed[shortest] = 1;
        completed_count++;

        if (current_time < at[shortest])
            current_time = at[shortest];

        if (first_time[shortest] == -1)
            first_time[shortest] = current_time;

        int rt = first_time[shortest] - at[shortest];
        int wt = rt;
        int tat = wt + bt[shortest];

        total_rt += rt;
        total_wt += wt;
        total_tat += tat;
        current_time += bt[shortest];
    }

    int makespan = current_time;
    float avg_wt = total_wt / n;
    float avg_tat = total_tat / n;
    float avg_rt = total_rt / n;
    float throughput = (float)n / makespan;
    float cpu_util = (float)total_burst / makespan * 100.0;

    printf("\n=== SHORTEST JOB FIRST ===\n");
    printf("Avg Waiting Time     : %.2f\n", avg_wt);
    printf("Avg Turnaround Time  : %.2f\n", avg_tat);
    printf("Avg Response Time    : %.2f\n", avg_rt);
    printf("Throughput (proc/sec): %.2f\n", throughput);
    printf("CPU Utilization (%%)  : %.2f\n", cpu_util);
}
