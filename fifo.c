#include "codexion.h"

void        enqueue(t_fifo *fifo, int id)
{
    pthread_mutex_lock(&fifo->lock);
    
    while(fifo->turn != id)
        pthread_cond_wait(&fifo->cond, &fifo->lock);
    pthread_mutex_unlock(&fifo->lock);
}

void        dequeue(t_fifo *fifo, int num_coders)
{
    pthread_mutex_lock(&fifo->lock);
    fifo->turn = (fifo->turn % num_coders) + 1;
    pthread_cond_broadcast(&fifo->cond);
    pthread_mutex_unlock(&fifo->lock);
}