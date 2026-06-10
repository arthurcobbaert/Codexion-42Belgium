#include "codexion.h"

static void	enqueue_edf(t_dongle *dongle, t_request *req)
{
	t_request	**current;

	current = &dongle->queue_head;
	while (*current)
	{
		if ((*current)->deadline > req->deadline)
			break ;
		if ((*current)->deadline == req->deadline
			&& (*current)->timestamp > req->timestamp)
			break ;
		current = &(*current)->next;
	}
	req->next = *current;
	*current = req;
	if (!req->next)
		dongle->queue_tail = req;
}

static t_request	*dequeue(t_dongle *dongle)
{
	t_request	*req;

	req = dongle->queue_head;
	if (!req)
		return (NULL);
	dongle->queue_head = req->next;
	if (!dongle->queue_head)
		dongle->queue_tail = NULL;
	req->next = NULL;
	return (req);
}

void	get_dongles_edf(t_coder *coder)
{
	if (coder->rules->number_of_coders == 1)
	{
		pthread_mutex_lock(&coder->right_dongle->mtx);
		write_status(coder, "has taken a dongle");
		pthread_mutex_unlock(&coder->right_dongle->mtx);
		pthread_mutex_lock(&coder->rules->simulation_lock);
		coder->rules->simulation_finished = true;
		pthread_mutex_unlock(&coder->rules->simulation_lock);
		return ;
	}
	if (coder->id % 2 != 0)
	{
		lock_dongle_edf(coder->left_dongle, coder);
		write_status(coder, "has taken a dongle");
		lock_dongle_edf(coder->right_dongle, coder);
		write_status(coder, "has taken a dongle");
	}
	else
	{
		lock_dongle_edf(coder->right_dongle, coder);
		write_status(coder, "has taken a dongle");
		lock_dongle_edf(coder->left_dongle, coder);
		write_status(coder, "has taken a dongle");
	}
}

void	lock_dongle_edf(t_dongle *dongle, t_coder *coder)
{
	t_request	req;
	long long	wait_us;

	pthread_mutex_lock(&coder->rules->coder_lock);
	req.deadline = coder->last_compilation + coder->rules->time_to_burnout;
	req.timestamp = get_time();
	pthread_mutex_unlock(&coder->rules->coder_lock);
	req.granted = 0;
	req.next = NULL;
	pthread_mutex_lock(&dongle->mtx);
	enqueue_edf(dongle, &req);
	while (dongle->queue_head != &req || get_time() < dongle->available_at
		|| dongle->in_use)
	{
		wait_us = dongle->available_at - get_time();
		pthread_mutex_unlock(&dongle->mtx);
		if (wait_us > 0)
			precise_sleep(wait_us);
		else
			usleep(100);
		pthread_mutex_lock(&dongle->mtx);
	}
	dongle->in_use = 1;
	dequeue(dongle);
	pthread_mutex_unlock(&dongle->mtx);
}
