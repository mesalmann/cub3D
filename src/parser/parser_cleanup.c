/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_cleanup.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

void	free_raw_lines(t_parser *parser)
{
	int	i;

	if (parser == NULL)
		return ;
	i = 0;
	while (i < parser->line_count)
	{
		free(parser->raw_lines[i]);
		i++;
	}
	free(parser->raw_lines);
	parser->raw_lines = NULL;
	parser->line_count = 0;
	parser->line_capacity = 0;
}

void	free_texture_paths(t_parser *parser)
{
	int	direction;

	if (parser == NULL)
		return ;
	direction = 0;
	while (direction < 4)
	{
		free(parser->path[direction]);
		parser->path[direction] = NULL;
		parser->found[direction] = 0;
		direction++;
	}
}

void	free_map(t_map *map)
{
	int	row;

	if (map == NULL)
		return ;
	row = 0;
	while (map->grid != NULL && row < map->height)
	{
		free(map->grid[row]);
		row++;
	}
	free(map->grid);
	free(map->row_len);
	init_map(map);
}

void	free_cub_data(t_cub *cub)
{
	int	direction;

	if (cub == NULL)
		return ;
	free_map(&cub->map);
	direction = 0;
	while (direction < 4)
	{
		free(cub->textures.path[direction]);
		cub->textures.path[direction] = NULL;
		direction++;
	}
}
