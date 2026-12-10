/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   transfer_to_cub.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

static int	find_player(t_map *map, t_spawn *spawn)
{
	int	row;
	int	column;

	row = 0;
	while (row < map->height)
	{
		column = 0;
		while (column < map->row_len[row])
		{
			if (ft_strchr("NSEW", map->grid[row][column]) != NULL)
			{
				spawn->row = row;
				spawn->column = column;
				spawn->direction = map->grid[row][column];
				return (0);
			}
			column++;
		}
		row++;
	}
	return (-1);
}

static void	set_player_direction(t_player *player, char direction)
{
	player->dir_x = 0.0;
	player->dir_y = 0.0;
	player->plane_x = 0.0;
	player->plane_y = 0.0;
	if (direction == 'N')
	{
		player->dir_y = -1.0;
		player->plane_x = 0.66;
	}
	else if (direction == 'S')
	{
		player->dir_y = 1.0;
		player->plane_x = -0.66;
	}
	else if (direction == 'E')
	{
		player->dir_x = 1.0;
		player->plane_y = 0.66;
	}
	else if (direction == 'W')
	{
		player->dir_x = -1.0;
		player->plane_y = -0.66;
	}
}

static int	init_player_from_map(t_map *map, t_player *player)
{
	t_spawn	spawn;

	if (find_player(map, &spawn) == -1)
		return (parser_error("Could not transfer player"));
	player->pos_x = spawn.column + 0.5;
	player->pos_y = spawn.row + 0.5;
	set_player_direction(player, spawn.direction);
	map->grid[spawn.row][spawn.column] = '0';
	return (0);
}

static void	move_texture_paths(t_parser *parser, t_cub *cub)
{
	int	direction;

	direction = 0;
	while (direction < 4)
	{
		cub->textures.path[direction] = parser->path[direction];
		parser->path[direction] = NULL;
		parser->found[direction] = 0;
		direction++;
	}
}

int	transfer_parser_to_cub(t_parser *parser, t_map *map, t_cub *cub)
{
	if (parser == NULL || map == NULL || cub == NULL)
		return (parser_error("Cannot transfer parser data"));
	if (init_player_from_map(map, &cub->player) == -1)
		return (-1);
	cub->floor_color = parser->floor;
	cub->ceiling_color = parser->ceiling;
	cub->map = *map;
	init_map(map);
	move_texture_paths(parser, cub);
	return (0);
}
