#include "codexion.h"

int	input_validator(char **argv)
{
	int	i;
	int	j;

	if (atoi(argv[1]) < 1)
	{
		printf("%s", "Number of coders cannot be less than one.\n");
		return (0);
	}
	if (!(strcmp(argv[8], "edf") == 0 || strcmp(argv[8], "fifo") == 0))
	{
		printf("%s", "Scheduler has to be 'fifo' or 'edf'.\n");
		return (0);
	}
	i = 1;
	while (i <= 7)
	{
		j = 0;
		while (argv[i][j])
		{
			if (!(argv[i][j] >= '0' && argv[i][j] <= '9'))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

void	write_status(t_coder *coder, char *msg)
{
	long		time;

	pthread_mutex_lock(&coder->rules->write_lock);
	if (sim_is_over(coder))
	{
		pthread_mutex_unlock(&coder->rules->write_lock);
		return ;
	}
	time = get_time() - coder->rules->start_time;
	printf("%ld %d %s\n", time, coder->id, msg);
	pthread_mutex_unlock(&coder->rules->write_lock);
}

bool	sim_is_over(t_coder *coder)
{
	bool	res;

	pthread_mutex_lock(&coder->rules->simulation_lock);
	res = coder->rules->simulation_finished;
	pthread_mutex_unlock(&coder->rules->simulation_lock);
	return res;
}

void	free_all(t_data *data)
{
	int			i;

	i = 0;
	while (i < data->number_of_coders)
	{
		pthread_mutex_destroy(&data->dongles[i].mtx);
		i++;
	}
	pthread_mutex_destroy(&data->simulation_lock);
	pthread_mutex_destroy(&data->coder_lock);
	pthread_mutex_destroy(&data->write_lock);
	free(data->coders);
	free(data->dongles);
	free(data);
}