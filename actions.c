#include "codexion.h"

void        compile(t_coder *coder)
{
    pthread_mutex_lock(&coder->rules->coder_lock);
    coder->last_compilation = get_time();
    pthread_mutex_unlock(&coder->rules->coder_lock);
    write_status(coder, "is compiling");
    precise_sleep(coder->rules->time_to_compile);
    pthread_mutex_lock(&coder->rules->coder_lock);
    coder->compiles_done += 1;
    coder->rules->total_compiled += 1;
    pthread_mutex_unlock(&coder->rules->coder_lock);
}

void        debug(t_coder *coder)
{
    write_status(coder, "is debugging");
    precise_sleep(coder->rules->time_to_debug);
}

void        refactor(t_coder *coder)
{
    write_status(coder, "is refactoring");
    precise_sleep(coder->rules->time_to_refactor);
}

void        release_dongles(t_coder *coder)
{
    unlock_dongle_fifo(coder->left_dongle, coder->rules->dongle_cooldown);
    unlock_dongle_fifo(coder->right_dongle, coder->rules->dongle_cooldown);
}