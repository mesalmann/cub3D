/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "executor.h"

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
		cub_destroy(&cub);
		return (1);
	}
	if (cub_init(&cub) == 1 || load_textures(&cub) == 1)
	{
		cub_destroy(&cub);
		return (1);
	}
	start_render(&cub);
	cub_destroy(&cub);
	return (0);
}
