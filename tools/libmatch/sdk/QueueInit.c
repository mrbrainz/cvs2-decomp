typedef struct {
    int max;
    int count;
    void *head;
    void *tail;
    int buf[1];
} Queue;

extern Queue D_003F3240;

Queue *QueueInit(int max) {
    Queue *q = &D_003F3240;
    q->max = max;
    q->count = 0;
    q->tail = q->buf;
    q->head = q->buf;
    return q;
}
