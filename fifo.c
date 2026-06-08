#include "codexion.h"

static void enqueue(t_dongle *dongle, t_request *req)
{
    req->next = NULL;
    if (dongle->queue_tail)
        dongle->queue_tail->next = req;
    else
        dongle->queue_head = req;
    dongle->queue_tail = req;
}

static t_request *dequeue(t_dongle *dongle)
{
    t_request *req;

    req = dongle->queue_head;
    if (!req)
        return NULL;
    dongle->queue_head = req->next;
    if (!dongle->queue_head)
        dongle->queue_tail = NULL;
    req->next = NULL;
    return req;
}

void        get_dongles_fifo(t_coder *coder)
{
    if (coder->rules->number_of_coders == 1)
    {
        pthread_mutex_lock(&coder->right_dongle->mtx);
        write_status(coder, "has taken a dongle");
        pthread_mutex_unlock(&coder->right_dongle->mtx);
        pthread_mutex_lock(&coder->rules->simulation_lock);
        coder->rules->simulation_finished = true;
        pthread_mutex_unlock(&coder->rules->simulation_lock);
        return ;
    }
    if (coder->id % 2 != 0)
    {
        // goes for left dongle first
        lock_dongle_fifo(coder->left_dongle);
        write_status(coder, "has taken a dongle");
        // then go for right dongle
        lock_dongle_fifo(coder->right_dongle);
        write_status(coder, "has taken a dongle");
    }
    else            // THEY EXECUTE THE OPPOSITE ORDERS DEPENDING ON CODER ID
    {
        // goes for right dongle first
        lock_dongle_fifo(coder->right_dongle);
        write_status(coder, "has taken a dongle");
        // then for left dongle
        lock_dongle_fifo(coder->left_dongle);
        write_status(coder, "has taken a dongle");
    }
}

void    lock_dongle_fifo(t_dongle *dongle)
{
    t_request req;

    // Build the request on the stack — no malloc needed
    req.timestamp = get_time();
    req.granted   = 0;
    req.next      = NULL;
    assign_mutex(&req.mtx, 1);
    pthread_cond_init(&req.cond, NULL);

    pthread_mutex_lock(&dongle->mtx);
    enqueue(dongle, &req);

    // Wake loop: we are at the head AND cooldown has passed
    while (dongle->queue_head != &req
           || get_time() < dongle->available_at
            || dongle->in_use)
    {
        // How long until we might be grantable?
        long long wait_us = (dongle->available_at - get_time());
        pthread_mutex_unlock(&dongle->mtx);
        if (wait_us > 0)
            precise_sleep(wait_us);
        else
            usleep(100);
        pthread_mutex_lock(&dongle->mtx);
    }
    dongle->in_use = 1;
    // We are head of queue and cooldown is over — take it
    dequeue(dongle);
    pthread_mutex_unlock(&dongle->mtx);
    pthread_mutex_destroy(&req.mtx);
    pthread_cond_destroy(&req.cond);
}

void    unlock_dongle_fifo(t_dongle *dongle, long long cooldown_ms)
{
    pthread_mutex_lock(&dongle->mtx);
    dongle->in_use = 0;
    dongle->available_at = get_time() + cooldown_ms;
    pthread_mutex_unlock(&dongle->mtx);
}