#include "codexion.h"


void        start_simulation(t_data *data)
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

int        assign_mutex(pthread_mutex_t *mtx, int amount)
{
    int        i;

    i = 0;
    while (i < amount)
    {
        if (pthread_mutex_init(&mtx[i], NULL) != 0)
            return 1;
        i++;
    }
    return 0;
}

void        *monitor_routine(void *arg)
{
    int         i;
    t_data      *data;

    data = (t_data *)arg;
    i = 0;
    while (1)
    {
        i = 0;
        while (i < data->number_of_coders)
        {
            if (get_time() - data->coders[i].last_compilation >= data->time_to_burnout - 10 || data->coders[i].compiles_done == data->number_of_compiles_required)
            {
                data->simulation_finished = true;
                return NULL;
            }
            i++;
        }
        usleep(1000);
    }
    return NULL;
}


void        *routine(void *arg)
{
    t_coder     *coder;

    coder = (t_coder *)arg;

    //wait for threads

    while (!coder->rules->simulation_finished)
    {
        if (coder->compiles_done >= coder->rules->number_of_compiles_required)
            return 0;
        
        get_dongles(coder);
        //compile -> acquire the dongles, and start compiling
        compile(coder);
        release_dongles(coder);
        //debug -> figure out an usleep (time_to_debug)
        debug(coder);
        //refactor -> figure out usleep (time_to_refactor)
        refactor(coder);
    }
    return 0;
}