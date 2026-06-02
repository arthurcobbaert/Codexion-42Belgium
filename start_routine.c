#include "codexion.h"


void        start_threads(t_data *data)
{
    int     i;
    pthread_t   monitor;

    if (data->number_of_compiles_required == 0)
        return ;
    i = 0;
    while (i < data->number_of_coders)
    {
        if (pthread_create(&data->coders[i].thread_id, NULL, &routine, &data->coders[i]) != 0)
            return (free(data), free(data->coders));
        i++;
    }
    if (pthread_create(&monitor, NULL, &monitor_routine, data) != 0)
        return (free(data), free(data->coders));
    i = 0;
    while (i < data->number_of_coders)
    {
        if (pthread_join(data->coders[i].thread_id, NULL) != 0)
            return (free(data), free(data->coders));
        i++;
    }
    if (pthread_join(monitor, NULL) != 0)
        return (free(data), free(data->coders));
}

void        *routine(void *arg)
{
    t_coder     *coder;

    coder = (t_coder *)arg;

    if (coder->rules->number_of_compiles_required == 0)
        return NULL;
    while (!coder->rules->simulation_finished)
    {
        enqueue(&coder->rules->fifo, coder->id);
        dequeue(&coder->rules->fifo, coder->rules->number_of_coders);
        get_dongles(coder);
        //compile -> acquire the dongles, and start compiling
        compile(coder);
        release_dongles(coder);
        pthread_mutex_lock(&coder->rules->coder_lock);
        if (coder->compiles_done == coder->rules->number_of_compiles_required)
        {
            pthread_mutex_unlock(&coder->rules->coder_lock);
            return 0;
        }
        pthread_mutex_unlock(&coder->rules->coder_lock);
        // after the dongles are used, implement a spinlock so that the cooldown is present

        //debug -> figure out an usleep (time_to_debug)
        debug(coder);
        //refactor -> figure out usleep (time_to_refactor)
        refactor(coder);
    }
    return 0;
}