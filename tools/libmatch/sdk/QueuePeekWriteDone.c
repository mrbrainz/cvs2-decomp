/* queueinit/QueuePeekWriteDone — ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int max; int count; char *head; char *tail; char buf[1]; } Queue;
void QueuePeekWriteDone(Queue *q) {
    q->count++;
    q->tail++;
    if (q->tail == q->buf + q->max) q->tail = q->buf;
}
