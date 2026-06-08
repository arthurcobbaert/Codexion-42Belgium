#include "codexion.h"


int	main(int argc, char**argv)
{
	t_data		*data;

	if (argc != 9)
	{
		printf("%s", "ERROR: You should provide valid arguments!!!\n");
		return 0;
	}
	// parsing
	if (!input_validator(argv))
	{
		printf("%s", "ERROR: You should provide valid arguments!!!\n");
		return 0;
	}
	// initializing the data
	data = initialize(argv);
	test(data);

	// start the actual simulation
	start_threads(data);
	pthread_mutex_lock(&data->write_lock);
    printf("Total of compilations: %ld\n", data->total_compiled);
    pthread_mutex_unlock(&data->write_lock);
	/*free_all();*/
}









void	test(t_data *data)
{
    printf("Number of Coders:     %d\n", data->number_of_coders);
    printf("Time to Burnout:      %ld ms\n", data->time_to_burnout);
    printf("Time to Compile:      %ld ms\n", data->time_to_compile);
    printf("Time to Debug:        %ld ms\n", data->time_to_debug);
    printf("Time to Refactor:     %ld ms\n", data->time_to_refactor);
    printf("Compiles Required:    %ld\n", data->number_of_compiles_required);
    printf("Dongle Cooldown:      %ld ms\n", data->dongle_cooldown);
}