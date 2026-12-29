#include <stdio.h>

#define MAX_P 50
#define MAX_Q (MAX_P * 4)

typedef struct {
    int id;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int in_queue;
} Process;

typedef struct {
    int data[MAX_Q];
    int front;
    int rear;
    int count;
} CircularQueue;

void init_queue(CircularQueue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

int is_empty(const CircularQueue *q) {
    return q->count == 0;
}

int is_full(const CircularQueue *q) {
    return q->count == MAX_Q;
}

void enqueue(CircularQueue *q, int val) {
    if (is_full(q)) {
        return;
    }
    q->rear = (q->rear + 1) % MAX_Q;
    q->data[q->rear] = val;
    q->count++;
}

int dequeue(CircularQueue *q) {
    int val = q->data[q->front];
    q->front = (q->front + 1) % MAX_Q;
    q->count--;
    return val;
}

void enqueue_arrivals(Process p[], int n, int current_time, CircularQueue *q) {
    for (int i = 0; i < n; i++) {
        if (!p[i].in_queue && p[i].remaining > 0 && p[i].arrival <= current_time) {
            enqueue(q, i);
            p[i].in_queue = 1;
        }
    }
}

int main(void) {
    int n = 3;
    int quantum = 2;

    Process p[MAX_P] = {
        {1, 0, 5, 5, 0, 0},
        {2, 1, 3, 3, 0, 0},
        {3, 2, 8, 8, 0, 0}
    };

    CircularQueue q;
    init_queue(&q);

    int time = 0;
    int completed = 0;

    enqueue_arrivals(p, n, time, &q);

    printf("Gantt order: ");
    while (completed < n) {
        if (is_empty(&q)) {
            int next_arrival = -1;
            for (int i = 0; i < n; i++) {
                if (p[i].remaining > 0 && (next_arrival == -1 || p[i].arrival < next_arrival)) {
                    next_arrival = p[i].arrival;
                }
            }
            if (next_arrival != -1 && next_arrival > time) {
                time = next_arrival;
            }
            enqueue_arrivals(p, n, time, &q);
            continue;
        }

        int idx = dequeue(&q);
        int run_for = (p[idx].remaining < quantum) ? p[idx].remaining : quantum;
        int start = time;
        time += run_for;
        p[idx].remaining -= run_for;

        printf("P%d[%d-%d] ", p[idx].id, start, time);

        /* Enqueue newly arrived processes before re-queueing the active one */
        enqueue_arrivals(p, n, time, &q);

        if (p[idx].remaining > 0) {
            enqueue(&q, idx);
        } else {
            p[idx].completion = time;
            completed++;
        }
    }

    double total_tat = 0.0, total_wt = 0.0;
    printf("\\n\\nPID\\tAT\\tBT\\tCT\\tTAT\\tWT\\n");
    for (int i = 0; i < n; i++) {
        int tat = p[i].completion - p[i].arrival;
        int wt = tat - p[i].burst;
        total_tat += tat;
        total_wt += wt;
        printf("P%d\\t%d\\t%d\\t%d\\t%d\\t%d\\n",
               p[i].id, p[i].arrival, p[i].burst, p[i].completion, tat, wt);
    }

    printf("\\nAverage TAT: %.2f\\n", total_tat / n);
    printf("Average WT:  %.2f\\n", total_wt / n);

    return 0;
}
