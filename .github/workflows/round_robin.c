#include <stdio.h>

typedef struct rr
{
    int pid, at, bt, ct, tat, wt, rt, remaining;
} s;

int main()
{
    int n, tq,j;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    s p[n];

    printf("Enter the time quantum: ");
    scanf("%d", &tq);

    if (tq <= 0)
    {
        printf("Time quantum must be greater than 0.\n");
        return 0;
    }

    printf("\nEnter AT and BT:\n");

    int i;

    for (i = 0; i < n; i++)
    {
        p[i].pid = i + 1;

        scanf("%d%d", &p[i].at, &p[i].bt);

        p[i].remaining = p[i].bt;
        p[i].ct = 0;
        p[i].rt = -1;
        p[i].tat = 0;
        p[i].wt = 0;
    }

    /*
       Sort processes according to arrival time.
       If arrival time is same, PID order is maintained.
    */
    for (i = 0; i < n - 1; i++)
    {
        for ( j = i + 1; j < n; j++)
        {
            if (p[i].at > p[j].at)
            {
                s temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    /* Circular ready queue */
    int queue[n + 1];
    int front = 0;
    int rear = 0;

    int timer = 0;
    int complete = 0;
    int next = 0;
    int idle = 0;

    while (complete < n)
    {
        /*
           Add all processes that have arrived
           to the ready queue.
        */
        while (next < n && p[next].at <= timer)
        {
            queue[rear] = next;
            rear = (rear + 1) % (n + 1);
            next++;
        }

        /*
           If ready queue is empty,
           CPU is idle.
        */
        if (front == rear)
        {
            timer++;
            idle++;
            continue;
        }

        /* Take process from front */
        int index = queue[front];
        front = (front + 1) % (n + 1);

        /* First response */
        if (p[index].rt == -1)
        {
            p[index].rt = timer - p[index].at;
        }

        /*
           Execute for one time quantum
           or until process finishes.
        */
        int execution_time;

        if (p[index].remaining > tq)
            execution_time = tq;
        else
            execution_time = p[index].remaining;

        timer += execution_time;
        p[index].remaining -= execution_time;

        /*
           During this execution, new processes
           may have arrived.
        */
        while (next < n && p[next].at <= timer)
        {
            queue[rear] = next;
            rear = (rear + 1) % (n + 1);
            next++;
        }

        /*
           If process is not finished,
           put it at the BACK of the queue.
        */
        if (p[index].remaining > 0)
        {
            queue[rear] = index;
            rear = (rear + 1) % (n + 1);
        }
        else
        {
            p[index].ct = timer;

            p[index].tat = p[index].ct - p[index].at;

            p[index].wt = p[index].tat - p[index].bt;

            complete++;
        }
    }

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\tRT\n");

    float totalw = 0;
    float totalt = 0;

    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid,
               p[i].at,
               p[i].bt,
               p[i].ct,
               p[i].tat,
               p[i].wt,
               p[i].rt);

        totalw += p[i].wt;
        totalt += p[i].tat;
    }
    
    float cpu_utilization;
float throughput;

cpu_utilization = ((float)(timer - idle) / timer) * 100;
throughput = (float)n / timer;

printf("\nCPU Utilization = %.2f%", cpu_utilization);
printf("\nThroughput = %.2f processes/unit time\n", throughput);

    printf("\nAverage Waiting Time = %.2f", totalw / n);
    printf("\nAverage Turnaround Time = %.2f", totalt / n);

    printf("\nIdle Time = %d\n", idle);

    return 0;
    //programm end here
}
