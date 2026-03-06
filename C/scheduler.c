#include <stdio.h>

int main() {
    int n, i, j, pos, temp;
    char choice, again;

    printf("\n!!!Welcome to Scheduler.C!!!\n\n");
    printf("Please Enter the number of jobs: ");
    scanf("%d", &n);

    int at[n], bt[n];

    for (i = 0; i < n; i++) {
        printf("\nJob [%d]\n", i + 1);
        printf("Enter Arrival Time: ");
        scanf("%d", &at[i]);
        printf("Enter Burst Time: ");
        scanf("%d", &bt[i]);
    }

    do {
        printf("\nChoose Scheduling Algorithm\n");
        printf("1. First Come First Serve (FCFS)\n");
        printf("2. Shortest Job First (SJF)\n");
        printf("3. Round Robin\n");
        printf("Enter choice: ");
        scanf(" %c", &choice);

        //FCFS
        if (choice == '1') {
            int current_time = 0;
            float total_tat = 0, total_wt = 0;
            float avg_tat = 0, avg_wt = 0;
            int wt[n], tat[n];

            printf("\n--Welcome to First Come First Serve (FCFS) CPU Scheduler!--\n");

            for (i = 0; i < n; i++) {
                wt[i] = current_time;
                tat[i] = bt[i] + wt[i];
                current_time = current_time + bt[i];

                total_tat += tat[i];
                total_wt += wt[i];
            }

            avg_tat = total_tat / n;
            avg_wt = total_wt / n;

            printf("\nAT = Arrival time\nBT = Burst time\nWT = Waiting time\nTAT = Turnaround time\n");
            printf("\nID\tAT\tBT\tWT\tTAT\n");
            for (i = 0; i < n; i++) {
                printf("P%d\t%d\t%d\t%d\t%d\n", i + 1, at[i], bt[i], wt[i], tat[i]);
            }

            printf("\nAverage Turnaround Time: %.2f", avg_tat);
            printf("\nAverage Waiting Time: %.2f\n", avg_wt);
        }

        //SJF
        else if (choice == '2') {
            int at2[n], bt2[n], wt[n], tat[n], p[n];
            int total_wt = 0, total_tat = 0;
            float avg_wt = 0, avg_tat = 0;

            printf("\n-- Shortest Job First (SJF) CPU Scheduler --\n");

            for (i = 0; i < n; i++) {
                at2[i] = at[i];
                bt2[i] = bt[i];
                p[i] = i + 1;
            }

            for (i = 0; i < n; i++) {
                pos = i;
                for (j = i + 1; j < n; j++) {
                    if (bt2[j] < bt2[pos])
                        pos = j;
                }

                temp = bt2[i];
                bt2[i] = bt2[pos];
                bt2[pos] = temp;

                temp = at2[i];
                at2[i] = at2[pos];
                at2[pos] = temp;

                temp = p[i];
                p[i] = p[pos];
                p[pos] = temp;
            }

            wt[0] = 0;
            for (i = 1; i < n; i++) {
                wt[i] = 0;
                for (j = 0; j < i; j++) {
                    wt[i] += bt2[j];
                }
                total_wt += wt[i];
            }

            printf("\nAT = Arrival time\nBT = Burst time\nWT = Waiting time\nTAT = Turnaround time\n");
            printf("\nID\tAT\tBT\tWT\tTAT\n");

            for (i = 0; i < n; i++) {
                tat[i] = bt2[i] + wt[i];
                total_tat += tat[i];
                printf("P%d\t%d\t%d\t%d\t%d\n", p[i], at2[i], bt2[i], wt[i], tat[i]);
            }

            avg_tat = (float) total_tat / n;
            avg_wt = (float) total_wt / n;

            printf("\nAverage Turnaround Time: %.2f", avg_tat);
            printf("\nAverage Waiting Time: %.2f\n", avg_wt);
        }

        //rr
        else if (choice == '3') {
            int quantum;
            printf("\n--Welcome to Round Robin CPU Scheduler!--\n");
            printf("Enter Time Quantum: ");
            scanf("%d", &quantum);

            int rt[n], wt[n], tat[n], ct[n];
            int time = 0, completed = 0;
            int queue[100], front = 0, back = 0;
            int visited[n];

            for (i = 0; i < n; i++) {
                rt[i] = bt[i];
                wt[i] = 0;
                visited[i] = 0;
            }

            for (i = 0; i < n; i++) {
                if (at[i] == 0) {
                    queue[back++] = i;
                    visited[i] = 1;
                }
            }

            while (completed < n) {
                if (front == back) {
                    time++;
                    for (i = 0; i < n; i++) {
                        if (at[i] == time && visited[i] == 0) {
                            queue[back++] = i;
                            visited[i] = 1;
                        }
                    }
                    continue;
                }

                int p = queue[front++];
                int exec = (rt[p] < quantum) ? rt[p] : quantum;

                for (i = 0; i < exec; i++) {
                    time++;
                    rt[p]--;

                    for (j = 0; j < n; j++) {
                        if (at[j] == time && visited[j] == 0) {
                            queue[back++] = j;
                            visited[j] = 1;
                        }
                    }

                    if (rt[p] == 0)
                        break;
                }

                if (rt[p] == 0) {
                    ct[p] = time;
                    tat[p] = ct[p] - at[p];
                    wt[p] = tat[p] - bt[p];
                    completed++;
                } else {
                    queue[back++] = p;
                }
            }

            float avg_wt = 0, avg_tat = 0;
            for (i = 0; i < n; i++) {
                avg_wt += wt[i];
                avg_tat += tat[i];
            }

            avg_wt /= n;
            avg_tat /= n;

            printf("\nID\tAT\tBT\tWT\tTAT\n");
            for (i = 0; i < n; i++) {
                printf("P%d\t%d\t%d\t%d\t%d\n", i + 1, at[i], bt[i], wt[i], tat[i]);
            }

            printf("\nAverage Waiting Time: %.2f", avg_wt);
            printf("\nAverage Turnaround Time: %.2f\n", avg_tat);
        }

        else {
            printf("\nInvalid choice!\n");
        }

        printf("\nDo you want to try another scheduling? (y/n): ");
        scanf(" %c", &again);

    } while (again == 'y' || again == 'Y');

    printf("\nThank you for using Scheduler.C!\n");
    return 0;
}
