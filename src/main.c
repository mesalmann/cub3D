#include "cub3d.h"

int	main(int ac, char **av)
{
	t_cub	cub;

	if (ac != 2)
	{
		parser_error("Usage: ./cub3D <map.cub>");
		return (1);
	}
	init_cub(&cub);
	if (parse_cub(av[1], &cub) == -1)
	{
		free_cub_data(&cub);
		return (1);
	}
	if (cub_init(&cub) == 1)
	{
		free_cub_data(&cub);
		return (1);
	}
	start_render(&cub);
	free_cub_data(&cub);
	return (0);
}
