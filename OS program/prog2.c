
#include <stdio.h>

int main()
{
    int n, i, j, tq;
    int bt[20], wt[20], tat[20], p[20];
    int rem[20], time = 0, temp;
    float avgwt, avgtat;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        p[i] = i + 1;
        printf("Enter burst time of P%d: ", p[i]);
        scanf("%d", &bt[i]);
    }

    // FCFS
    printf("\nFCFS Scheduling\n");
    wt[0] = 0;

    for(i = 1; i < n; i++)
        wt[i] = wt[i-1] + bt[i-1];

    avgwt = avgtat = 0;

    for(i = 0; i < n; i++)
    {
        tat[i] = wt[i] + bt[i];
        avgwt += wt[i];
        avgtat += tat[i];
        printf("P%d WT=%d TAT=%d\n", p[i], wt[i], tat[i]);
    }

    printf("Average WT=%.2f\n", avgwt/n);
    printf("Average TAT=%.2f\n", avgtat/n);

    // SJF (Non-preemptive)
    printf("\nSJF Scheduling\n");

    for(i = 0; i < n; i++)
        p[i] = i + 1;

    for(i = 0; i < n-1; i++)
        for(j = i+1; j < n; j++)
            if(bt[i] > bt[j])
            {
                temp = bt[i]; bt[i] = bt[j]; bt[j] = temp;
                temp = p[i]; p[i] = p[j]; p[j] = temp;
            }

    wt[0] = 0;
    for(i = 1; i < n; i++)
        wt[i] = wt[i-1] + bt[i-1];

    avgwt = avgtat = 0;

    for(i = 0; i < n; i++)
    {
        tat[i] = wt[i] + bt[i];
        avgwt += wt[i];
        avgtat += tat[i];
        printf("P%d WT=%d TAT=%d\n", p[i], wt[i], tat[i]);
    }

    printf("Average WT=%.2f\n", avgwt/n);
    printf("Average TAT=%.2f\n", avgtat/n);

    // Round Robin
    printf("\nRound Robin Scheduling\n");
    printf("Enter time quantum: ");
    scanf("%d", &tq);

    for(i = 0; i < n; i++)
        rem[i] = bt[i];

    time = 0;

    while(1)
    {
        int done = 1;

        for(i = 0; i < n; i++)
        {
            if(rem[i] > 0)
            {
                done = 0;

                if(rem[i] > tq)
                {
                    time += tq;
                    rem[i] -= tq;
                }
                else
                {
                    time += rem[i];
                    wt[i] = time - bt[i];
                    rem[i] = 0;
                }
            }
        }

        if(done)
            break;
    }

    avgwt = avgtat = 0;

    for(i = 0; i < n; i++)
    {
        tat[i] = wt[i] + bt[i];
        avgwt += wt[i];
        avgtat += tat[i];
        printf("P%d WT=%d TAT=%d\n", i+1, wt[i], tat[i]);
    }

    printf("Average WT=%.2f\n", avgwt/n);
    printf("Average TAT=%.2f\n", avgtat/n);

    return 0;
}
