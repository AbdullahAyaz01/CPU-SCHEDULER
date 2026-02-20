#include <stdio.h>
#include <string.h>

void round_robin(int n, int at[], int bt[], int tq) {
    int rem_bt[n];
    int completed[n];
    int first_time[n];

    for (int i = 0; i < n; i++) {
        rem_bt[i] = bt[i];
        completed[i] = 0;
        first_time[i] = -1;
    }

    int current_time = 0;
    int completed_count = 0;
    float total_wt = 0, total_tat = 0, total_rt = 0;
    int total_burst = 0;
    for (int i = 0; i < n; i++) total_burst += bt[i];

    while (completed_count < n) {
        int executed = 0;
        for (int i = 0; i < n; i++) {
            if (!completed[i] && at[i] <= current_time) {
                if (first_time[i] == -1)
                    first_time[i] = current_time;
                executed = 1;
                int exec = (rem_bt[i] > tq) ? tq : rem_bt[i];
                rem_bt[i] -= exec;
                current_time += exec;
                if (rem_bt[i] == 0) {
                    completed[i] = 1;
                    completed_count++;
                    int tat = current_time - at[i];
                    int wt = tat - bt[i];
                    int rt = first_time[i] - at[i];
                    total_tat += tat;
                    total_wt += wt;
                    total_rt += rt;
                }
            }
        }
        if (!executed) current_time++;
    }

    int makespan = current_time;
    float avg_wt = total_wt / n;
    float avg_tat = total_tat / n;
    float avg_rt = total_rt / n;
    float throughput = (float)n / makespan;
    float cpu_util = (float)total_burst / makespan * 100.0;

    printf("\n=== ROUND ROBIN (Quantum = %d) ===\n", tq);
    printf("Avg Waiting Time     : %.2f\n", avg_wt);
    printf("Avg Turnaround Time  : %.2f\n", avg_tat);
    printf("Avg Response Time    : %.2f\n", avg_rt);
    printf("Throughput (proc/sec): %.2f\n", throughput);
    printf("CPU Utilization (%%)  : %.2f\n", cpu_util);
}
