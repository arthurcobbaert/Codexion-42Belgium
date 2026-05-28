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