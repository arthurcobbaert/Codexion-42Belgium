#include "codexion.h"

void        assign_data(t_data *data, char **argv)
{
    data->number_of_coders = atoi(argv[1]);
    data->time_to_burnout = (long long)atoi(argv[2]);
    data->time_to_compile = (long long)atoi(argv[3]);
    data->time_to_debug = (long long)atoi(argv[4]);
    data->time_to_refactor = (long long)atoi(argv[5]);
    data->number_of_compiles_required = atoi(argv[6]);
    data->dongle_cooldown = atoi(argv[7]);
    if (strcmp(argv[8], "fifo") == 0)
        data->scheduler = FIFO;
    else
        data->scheduler = EDF;
    data->start_time = get_time();
    data->simulation_finished = false;
    assign_mutex(&data->write_lock, 1);
    assign_mutex(&data->coder_lock, 1);
    assign_mutex(&data->simulation_lock, 1);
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

void        assign_coders(t_data *data, t_coder *coder)
{
    int         i;

    i = 0;
    while (i < data->number_of_coders)
    {
        coder[i].id = i + 1;
        coder[i].compiles_done = 0;
        coder[i].last_compilation = data->start_time;
        coder[i].rules = data;
        coder[i].right_dongle = &data->dongles[i];
        if (i == data->number_of_coders - 1)
            coder[i].left_dongle = &data->dongles[0];
        else
            coder[i].left_dongle = &data->dongles[i + 1];
        i++;
    }
}

t_data        *initialize(char **argv)
{
    t_data         *data;
    int             i;

    data = malloc(sizeof(t_data));
    if (!data)
        return NULL;
    assign_data(data, argv);
    data->dongles = malloc(sizeof(t_dongle) * data->number_of_coders);
    if (!data->dongles)
        return (free(data), NULL);
    i = 0;
    while (i < data->number_of_coders)
    {
        data->dongles[i].in_use = 0;
        data->dongles[i].available_at = 0;
        data->dongles[i].queue_head = NULL;
        data->dongles[i].queue_tail = NULL;
        pthread_mutex_init(&data->dongles[i].mtx, NULL);
        i++;
    }
    data->coders = malloc(sizeof(t_coder) * data->number_of_coders);
    if (!data->coders)
        return(free(data), free(data->dongles), NULL);
    assign_coders(data, data->coders);
    return (data);
}