#include <stdio.h>
#include <assert.h>
#include "queue.h"

void test_InitializeQueue() {
    Queue q;
    InitializeQueue(&q);
    assert(q.front == NULL);
    assert(q.rear == NULL);
    assert(q.items == 0);
}

void test_QueueIsFull_and_QueueIsEmpty() {
    Queue q;
    InitializeQueue(&q);
    assert(QueueIsEmpty(&q));
    assert(!QueueIsFull(&q));
    for (int i = 0; i < MAXQUEUE; ++i) {
        Item it = {i, i};
        assert(EnQueue(it, &q));
    }
    assert(QueueIsFull(&q));
    assert(!QueueIsEmpty(&q));
}

void test_QueueItemCount() {
    Queue q;
    InitializeQueue(&q);
    assert(QueueItemCount(&q) == 0);
    for (int i = 0; i < 3; ++i) {
        Item it = {i, i};
        EnQueue(it, &q);
    }
    assert(QueueItemCount(&q) == 3);
}

void test_EnQueue_DeQueue() {
    Queue q;
    InitializeQueue(&q);
    Item in = {123, 456};
    assert(EnQueue(in, &q));
    Item out;
    assert(DeQueue(&out, &q));
    assert(out.arrive == 123 && out.processtime == 456);
    assert(QueueIsEmpty(&q));
}

void test_EmptyTheQueue() {
    Queue q;
    InitializeQueue(&q);
    for (int i = 0; i < 5; ++i) {
        Item it = {i, i};
        EnQueue(it, &q);
    }
    EmptyTheQueue(&q);
    assert(QueueIsEmpty(&q));
    assert(q.front == NULL && q.rear == NULL);
}
/*
int main() {
    test_InitializeQueue();
    test_QueueIsFull_and_QueueIsEmpty();
    test_QueueItemCount();
    test_EnQueue_DeQueue();
    test_EmptyTheQueue();
    printf("All queue tests passed!\n");
    return 0;
}
*/