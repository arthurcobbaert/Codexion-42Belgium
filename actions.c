#include "codexion.h"

void        get_dongles(t_coder *coders)
{
    if (coders->id % 2 != 0)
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
    pthread_mutex_lock(&coders->rules->simulation_lock);
    coders->last_compilation = get_time();
    pthread_mutex_unlock(&coders->rules->simulation_lock);
    write_status(coders, "is compiling");
    precise_sleep(coders->rules->time_to_compile, coders->rules);
    pthread_mutex_lock(&coders->rules->coder_lock);
    coders->compiles_done += 1;
    pthread_mutex_unlock(&coders->rules->coder_lock);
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