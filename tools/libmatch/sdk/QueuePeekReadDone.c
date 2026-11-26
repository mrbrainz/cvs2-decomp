/* queueinit/QueuePeekReadDone — ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int max; int count; char *head; char *tail; char buf[1]; } Queue;
void QueuePeekReadDone(Queue *q) {
    q->count--;
    q->head++;
    if (q->head == q->buf + q->max) q->head = q->buf;
}
