#include "codexion.h"


void        precise_sleep(long duration, t_data *data)
{
    long        start_time;

    start_time = get_time();
    while ((get_time() - start_time) < duration)
    {
        pthread_mutex_lock(&data->write_lock);
        if (data->simulation_finished)
        {
            pthread_mutex_unlock(&data->write_lock);
            break;
        }
        pthread_mutex_unlock(&data->write_lock);
        usleep(500);
    }
}

long    get_time(void)
{
    struct timeval      time;

    if (gettimeofday(&time, NULL) != 0)
        return 0;
    return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}