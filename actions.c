#include "codexion.h"

void        get_dongles(t_coder *coders)
{
    if (coders->rules->number_of_coders == 1)
    {
        pthread_mutex_lock(&coders->left_dongle->mtx);
        write_status(coders, "has taken a dongle");
        pthread_mutex_unlock(&coders->left_dongle->mtx);
        pthread_mutex_lock(&coders->rules->simulation_lock);
        coders->rules->simulation_finished = true;
        pthread_mutex_unlock(&coders->rules->simulation_lock);
        return ;
    }
    if (coders->id % 2 != 0)
    {
        // goes for left dongle first
        
        lock_dongle(coders->left_dongle);
        write_status(coders, "has taken a dongle");
        // then go for right dongle
        lock_dongle(coders->right_dongle);
        write_status(coders, "has taken a dongle");

    }
    else            // THEY EXECUTE THE OPPOSITE ORDERS DEPENDING ON CODER ID
    {
        // goes for right dongle first
        lock_dongle(coders->right_dongle);
        write_status(coders, "has taken a dongle");
        // then for left dongle
        lock_dongle(coders->left_dongle);
        write_status(coders, "has taken a dongle");
    }
}

void        compile(t_coder *coders)
{
    pthread_mutex_lock(&coders->rules->coder_lock);
    coders->last_compilation = get_time();
    pthread_mutex_unlock(&coders->rules->coder_lock);
    write_status(coders, "is compiling");
    precise_sleep(coders->rules->time_to_compile);
    pthread_mutex_lock(&coders->rules->coder_lock);
    coders->compiles_done += 1;
    coders->rules->total_compiled += 1;
    pthread_mutex_unlock(&coders->rules->coder_lock);
}

void        debug(t_coder *coders)
{
    write_status(coders, "is debugging");
    precise_sleep(coders->rules->time_to_debug);
}

void        refactor(t_coder *coders)
{
    write_status(coders, "is refactoring");
    precise_sleep(coders->rules->time_to_refactor);
}

void        release_dongles(t_coder *coders)
{
    coders->left_dongle->available_at = get_time() + coders->rules->dongle_cooldown;
    pthread_mutex_unlock(&coders->left_dongle->mtx);
    coders->right_dongle->available_at = get_time() + coders->rules->dongle_cooldown;
    pthread_mutex_unlock(&coders->right_dongle->mtx);
}