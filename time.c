#include "codexion.h"


void        precise_sleep(long duration)
{
    long        start_time;

    start_time = get_time();
    while ((get_time() - start_time) < duration)
    {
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