#include <stdio.h>

struct Process {
    int pid, arrival_time, burst_time, turnaround_time, waiting_time, response_time;
};

void fcfs(struct Process p[], int n) {
    int i, time = 0;
    float total_wt = 0, total_tat = 0, total_rt = 0;
    struct Process temp;
    for (i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (p[j].arrival_time > p[j + 1].arrival_time) {
                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
    printf("=== First Come First Served (FCFS) ===\nGantt Chart: ");
    for (i = 0; i < n; i++) {
        if (time < p[i].arrival_time) time = p[i].arrival_time;
        printf("| P%d ", p[i].pid);
        p[i].waiting_time = time - p[i].arrival_time;
        p[i].response_time = p[i].waiting_time;
        time += p[i].burst_time;
        p[i].turnaround_time = time - p[i].arrival_time;
        total_wt += p[i].waiting_time;
        total_tat += p[i].turnaround_time;
        total_rt += p[i].response_time;
    }
    printf("|\nPID\tAT\tBT\tWT\tTAT\tRT\n");
    for (i = 0; i < n; i++)
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival_time, p[i].burst_time,
               p[i].waiting_time, p[i].turnaround_time, p[i].response_time);
    printf("\nAverage Waiting Time: %.2f\nAverage Turnaround Time: %.2f\nAverage Response Time: %.2f\n",
           total_wt / n, total_tat / n, total_rt / n);
}

void sjf(struct Process p[], int n) {
    int completed = 0, time = 0, i, min_index;
    float total_wt = 0, total_tat = 0, total_rt = 0;
    int is_completed[n];
    for (i = 0; i < n; i++) is_completed[i] = 0;
    printf("=== Shortest Job First (SJF) ===\nGantt Chart: ");
    while (completed != n) {
        min_index = -1;
        int min_bt = 1e9;
        for (i = 0; i < n; i++)
            if (p[i].arrival_time <= time && !is_completed[i])
                if (p[i].burst_time < min_bt || (p[i].burst_time == min_bt && p[i].arrival_time < p[min_index].arrival_time)) {
                    min_bt = p[i].burst_time;
                    min_index = i;
                }
        if (min_index == -1) {
            time++;
            continue;
        }
        printf("| P%d ", p[min_index].pid);
        p[min_index].waiting_time = time - p[min_index].arrival_time;
        p[min_index].response_time = p[min_index].waiting_time;
        time += p[min_index].burst_time;
        p[min_index].turnaround_time = time - p[min_index].arrival_time;
        is_completed[min_index] = 1;
        completed++;
        total_wt += p[min_index].waiting_time;
        total_tat += p[min_index].turnaround_time;
        total_rt += p[min_index].response_time;
    }
    printf("|\nPID\tAT\tBT\tWT\tTAT\tRT\n");
    for (i = 0; i < n; i++)
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival_time, p[i].burst_time,
               p[i].waiting_time, p[i].turnaround_time, p[i].response_time);
    printf("\nAverage Waiting Time: %.2f\nAverage Turnaround Time: %.2f\nAverage Response Time: %.2f\n",
           total_wt / n, total_tat / n, total_rt / n);
}

int main() {
    int n;
    printf("Enter the number of processes: ");
    scanf("%d", &n);
    struct Process p[n];
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter the arrival time and burst time for process %d: ", i + 1);
        scanf("%d %d", &p[i].arrival_time, &p[i].burst_time);
    }
    fcfs(p, n);
    sjf(p, n);
    return 0;
}

