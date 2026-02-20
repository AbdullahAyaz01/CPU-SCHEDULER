#include <stdio.h>
#include <limits.h>

#define MAX 100

void multi_level_feedback_queue(int n, int at[], int bt[], int prio[], int cat[]) {
    int queue_level[MAX];
    int remaining_bt[MAX];
    int completed[MAX] = {0};
    int first_time[MAX];
    int total_burst = 0;

    for (int i = 0; i < n; i++) {
        queue_level[i] = 0;
        remaining_bt[i] = bt[i];
        first_time[i] = -1;
        total_burst += bt[i];
    }

    int current_time = 0;
    int completed_count = 0;
    float total_wt = 0, total_tat = 0, total_rt = 0;

    while (completed_count < n) {
        int executed = 0;

        // Queue 1: Round Robin (quantum => 2)
        for (int i = 0; i < n; i++) {
            if (!completed[i] && queue_level[i] == 0 && at[i] <= current_time) {
                if (first_time[i] == -1) first_time[i] = current_time;
                executed = 1;
                int exec = (remaining_bt[i] > 2) ? 2 : remaining_bt[i];
                remaining_bt[i] -= exec;
                current_time += exec;
                if (remaining_bt[i] == 0) {
                    completed[i] = 1;
                    completed_count++;
                    int ct = current_time;
                    int tat = ct - at[i];
                    int wt = tat - bt[i];
                    int rt = first_time[i] - at[i];
                    total_wt += wt;
                    total_tat += tat;
                    total_rt += rt;
                } else {
                    queue_level[i] = 1;
                }
            }
        }

        // Queue 2: Round Robin (quantum => 4)
        if (!executed) {
            for (int i = 0; i < n; i++) {
                if (!completed[i] && queue_level[i] == 1 && at[i] <= current_time) {
                    if (first_time[i] == -1) first_time[i] = current_time;
                    executed = 1;
                    int exec = (remaining_bt[i] > 4) ? 4 : remaining_bt[i];
                    remaining_bt[i] -= exec;
                    current_time += exec;
                    if (remaining_bt[i] == 0) {
                        completed[i] = 1;
                        completed_count++;
                        int ct = current_time;
                        int tat = ct - at[i];
                        int wt = tat - bt[i];
                        int rt = first_time[i] - at[i];
                        total_wt += wt;
                        total_tat += tat;
                        total_rt += rt;
                    } else {
                        queue_level[i] = 2;
                    }
                }
            }
        }

        // Queue 3: First Come First Serve
        if (!executed) {
            for (int i = 0; i < n; i++) {
                if (!completed[i] && queue_level[i] == 2 && at[i] <= current_time) {
                    if (first_time[i] == -1) first_time[i] = current_time;
                    executed = 1;
                    current_time += remaining_bt[i];
                    completed[i] = 1;
                    completed_count++;
                    int ct = current_time;
                    int tat = ct - at[i];
                    int wt = tat - bt[i];
                    int rt = first_time[i] - at[i];
                    total_wt += wt;
                    total_tat += tat;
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

    printf("\n=== MULTI-LEVEL FEEDBACK QUEUE ===\n");
    printf("Avg Waiting Time     : %.2f\n", avg_wt);
    printf("Avg Turnaround Time  : %.2f\n", avg_tat);
    printf("Avg Response Time    : %.2f\n", avg_rt);
    printf("Throughput (proc/sec): %.2f\n", throughput);
    printf("CPU Utilization (%%)  : %.2f\n", cpu_util);
}
