#ifndef QUEUE_H
#define QUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct qnode {
    size_t value;
    struct qnode *next;
} qnode;

typedef struct {
    qnode *head;
    qnode *tail;
    size_t size;
} Queue;

static bool queue_status;

// Create a new Queue
static inline Queue *queue_create(void)
{
    Queue *q = (Queue *)malloc(sizeof(Queue));
    if (q == NULL) {
        perror("Failed to allocate memory in queue_create().");
        exit(EXIT_FAILURE);
    }

    q->head = NULL;
    q->tail = NULL;
    q->size = 0;

    return q;
}

// Returns the current size of the Queue
static inline size_t queue_size(const Queue *q)
{
    return q->size;
}

// Returns true if the queue is empty, else false
static inline bool queue_empty(const Queue *q)
{
    return (q->size == 0 || q == NULL);
}

// Returns the value pointed to by qnode *head in the queue.
// If the queue is empty, the parameter status will be set to false
// If the queue is not empty and a meaningful result is returned,
// the status parameter will be set to true.
static inline size_t queue_peek(const Queue *q, bool *status)
{
    if (queue_empty(q)) {
        if (status != NULL) {
            *status = false;
        }
        return 0;
    }
    if (status != NULL) {
        *status = true;
    }
    return q->head->value;
}

// Enqueue value to queue.
static bool queue_push(Queue *q, size_t value)
{
    if (q == NULL) {
        return false;
    }

    qnode *new_node = (qnode *)malloc(sizeof(qnode));
    if (new_node == NULL) {
        perror("Failed to allocate memory for new value in queue_enqueue().");
        return false;
    }
    new_node->value = value;
    new_node->next = NULL;

    if (queue_empty(q)) {
        q->head = new_node;
        q->tail = new_node;
    } else {
        q->tail->next = new_node;
        q->tail = new_node;
    }

    q->size++;
    return true;
}

// Dequeue the current head of the queue and return that
// value. If the queue is empty, the status parameter will
// be set to false.
static size_t queue_pop(Queue *q, bool *status)
{
    if (queue_empty(q)) {
        *status = false;
        return 0;
    }

    *status = true;
    size_t value = q->head->value;
    qnode *old = q->head;

    if (q->size == 1) {
        q->head = NULL;
        q->tail = NULL;
    } else {
        q->head = q->head->next;
    }
    free(old);
    q->size--;

    return value;
}

// free memory allocated for the Queue pointed to by queue
static void queue_free(Queue *q)
{
    qnode *current = q->head;
    while (current != NULL) {
        qnode *old = current;
        current = current->next;
        free(old);
    }
    free(q);
}
#endif // QUEUE_H
