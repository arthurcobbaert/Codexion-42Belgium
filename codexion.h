#ifndef CODEXION_H
# define CODEXION_H

#include <stdlib.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdbool.h>

typedef struct s_coder t_coder;

typedef enum scheduler {
	FIFO,
	EDF
}	t_scheduler;

typedef struct s_request
{
    int                 coder_id;
    long long           timestamp;   // when request was enqueued
    int                 granted;
    pthread_mutex_t     mtx;
    pthread_cond_t      cond;
    struct s_request    *next;
}   t_request;


typedef struct s_dongle
{
    pthread_mutex_t     mtx;
    t_request			*queue_head;
	t_request			*queue_tail;
    long long           available_at;
	int					in_use;
}           t_dongle;


typedef struct s_data
{
	int		number_of_coders;
	long		time_to_burnout;
	long		time_to_compile;
	long		time_to_debug;
	long		time_to_refactor;
	long		number_of_compiles_required;
	long		dongle_cooldown;
	long		start_time;
    bool        simulation_finished;
	t_scheduler	scheduler;
    pthread_mutex_t simulation_lock;
    pthread_mutex_t coder_lock;
    pthread_mutex_t write_lock;
    t_dongle	*dongles;
	t_coder			*coders;
    long            total_compiled;
}			t_data;

typedef struct s_coder
{
	int			id;
	int			compiles_done;
	long long	last_compilation;
	pthread_t	thread_id;
	t_data		*rules;
	t_dongle	*left_dongle;
	t_dongle	*right_dongle;
}			t_coder;

// UTILS

int		input_validator(char **argv);
long    get_time(void);
void        write_status(t_coder *coder, char *msg);
void        precise_sleep(long duration);


// INITIALIZER

void        start_threads(t_data *data);
void       assign_data(t_data *data, char **argv);
void        assign_coders(t_data *data, t_coder *coder);
int        assign_mutex(pthread_mutex_t *mtx, int amount);
t_data        *initialize(char **argv);
void        *routine(void *arg);
void        start_threads(t_data *data);
void        *monitor_routine(void *arg);

// ACTIONS

void	debug(t_coder *coder);
void        get_dongles_fifo(t_coder *coder);
void        compile(t_coder *coder);
void        refactor(t_coder *coder);
void        release_dongles(t_coder *coder);


// TEST

void    test(t_data *data);


void    lock_dongle_fifo(t_dongle *dongle);
void    unlock_dongle_fifo(t_dongle *dongle, long long cooldown_ms);


#endif