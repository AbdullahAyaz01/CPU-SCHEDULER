#include <stdio.h>

#define MAX 100

void multi_level_queue(int n, int at[], int bt[], int category[]) {
    int q0[MAX], q1[MAX], q2[MAX];
    int n0 = 0, n1 = 0, n2 = 0;

    for (int i = 0; i < n; i++) {
        if (category[i] == 0) q0[n0++] = i;
        else if (category[i] == 1) q1[n1++] = i;
        else q2[n2++] = i;
    }

    int current_time = 0;
    float total_wt = 0, total_tat = 0, total_rt = 0;
    int total_burst = 0;
    int first_time[MAX]; 
    for (int i = 0; i < n; i++) {
        first_time[i] = -1;
        total_burst += bt[i];
    }

    // Queue 1: First Come First Serve
    for (int idx = 0; idx < n0; idx++) {
        int i = q0[idx];
        if (current_time < at[i]) current_time = at[i];
        if (first_time[i] == -1) first_time[i] = current_time;
        int ct = current_time + bt[i];
        int tat = ct - at[i];
        int wt = tat - bt[i];
        int rt = first_time[i] - at[i];
        total_wt += wt;
        total_tat += tat;
        total_rt += rt;
        current_time = ct;
    }

    // Queue 2: Round Robin (quantum = 2)
    if (n1 > 0) {
        int rem_bt[MAX];
        int completed[MAX] = {0};
        for (int j = 0; j < n1; j++) {
            int i = q1[j];
            rem_bt[j] = bt[i];
            completed[j] = 0;
        }

        int completed_count = 0;
        while (completed_count < n1) {
            int executed = 0;
            for (int j = 0; j < n1; j++) {
                int i = q1[j];
                if (!completed[j] && at[i] <= current_time) {
                    if (first_time[i] == -1) {
                        first_time[i] = current_time;
                    }
                    executed = 1;
                    int exec = (rem_bt[j] > 2) ? 2 : rem_bt[j];
                    rem_bt[j] -= exec;
                    current_time += exec;
                    if (rem_bt[j] == 0) {
                        completed[j] = 1;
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
    }

    // Queue 3: First Come First Serve
    for (int idx = 0; idx < n2; idx++) {
        int i = q2[idx];
        if (current_time < at[i]) current_time = at[i];
        if (first_time[i] == -1) first_time[i] = current_time;
        int ct = current_time + bt[i];
        int tat = ct - at[i];
        int wt = tat - bt[i];
        int rt = first_time[i] - at[i];
        total_wt += wt;
        total_tat += tat;
        total_rt += rt;
        current_time = ct;
    }

    int makespan = current_time;
    float avg_wt = total_wt / n;
    float avg_tat = total_tat / n;
    float avg_rt = total_rt / n;
    float throughput = (float)n / makespan;
    float cpu_util = (float)total_burst / makespan * 100.0;

    printf("\n=== MULTI-LEVEL QUEUE ===\n");
    printf("Avg Waiting Time     : %.2f\n", avg_wt);
    printf("Avg Turnaround Time  : %.2f\n", avg_tat);
    printf("Avg Response Time    : %.2f\n", avg_rt);
    printf("Throughput (proc/sec): %.2f\n", throughput);
    printf("CPU Utilization (%%)  : %.2f\n", cpu_util);
}
