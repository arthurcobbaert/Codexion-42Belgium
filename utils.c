#include "codexion.h"


int     input_validator(char **argv)
{
    int     i;
    int     j;

    i = 1;
    while (i <= 7)
    {
        j = 0;
        while (argv[i][j])
        {
            if (!(argv[i][j] >= '0' && argv[i][j] <= '9'))
                return 0;
            j++;
        }
        i++;
    }
    return 1;
}


long    get_time(void)
{
    struct timeval      time;

    if (gettimeofday(&time, NULL) != 0)
        return 0;
    return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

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





void        write_status(t_coder *coder, char *msg)
{
    long        time;

    pthread_mutex_lock(&coder->rules->write_lock);
    if (coder->rules->simulation_finished)
    {
        pthread_mutex_unlock(&coder->rules->write_lock);
        return ;
    }
    time = get_time() - coder->rules->start_time;
    printf("%ld %d %s\n", time, coder->id, msg);
    pthread_mutex_unlock(&coder->rules->write_lock);
}