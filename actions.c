#include "codexion.h"

void        get_dongles(t_coder *coders)
{
    if (coders->left_dongle < coders->right_dongle)
    {
        // goes for left dongle first
        pthread_mutex_lock(coders->left_dongle);
        write_status(coders, "has taken a dongle");
        // then go for right dongle
        pthread_mutex_lock(coders->right_dongle);
        write_status(coders, "has taken a dongle");

    }
    else            // THEY EXECUTE THE OPPOSITE
    {
        // goes for right dongle first
        pthread_mutex_lock(coders->right_dongle);
        write_status(coders, "has taken a dongle");
        // then for left dongle
        pthread_mutex_lock(coders->left_dongle);
        write_status(coders, "has taken a dongle");
    }
}

void        compile(t_coder *coders)
{
    write_status(coders, "is compiling");
    coders->last_compilation = get_time();
    precise_sleep(coders->rules->time_to_compile, coders->rules);
    coders->compiles_done += 1;
    //if (coders->compiles_done >= coders->rules->number_of_compiles_required)
        //pthread_mutex_destroy(coders);
}

void        debug(t_coder *coders)
{
    write_status(coders, "is debugging");
    precise_sleep(coders->rules->time_to_debug, coders->rules);
}

void        refactor(t_coder *coders)
{
    write_status(coders, "is refactoring");
    precise_sleep(coders->rules->time_to_refactor, coders->rules);
}

void        release_dongles(t_coder *coders)
{
    pthread_mutex_unlock(coders->left_dongle);
    pthread_mutex_unlock(coders->right_dongle);
}