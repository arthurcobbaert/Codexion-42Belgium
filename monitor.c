#include "codexion.h"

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
            if (data->coders[i].compiles_done == data->number_of_compiles_required)
                return NULL;
            if (get_time() - data->coders[i].last_compilation >= data->time_to_burnout)
            {
                pthread_mutex_lock(&data->simulation_lock);
                data->simulation_finished = true;
                pthread_mutex_unlock(&data->simulation_lock);
                pthread_mutex_lock(&data->write_lock);
                printf("%ld %d burned out\n", get_time() - data->start_time, data->coders[i].id);
                pthread_mutex_unlock(&data->write_lock);
                return NULL;
            }
            pthread_mutex_unlock(&data->simulation_lock);
            i++;
        }
        usleep(500);
    }
    return NULL;
}