/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

static int	cell_is_closed(t_map *map, int row, int column)
{
	if (map_cell_at(map, row - 1, column) == ' '
		|| map_cell_at(map, row + 1, column) == ' '
		|| map_cell_at(map, row, column - 1) == ' '
		|| map_cell_at(map, row, column + 1) == ' ')
		return (0);
	return (1);
}

static int	validate_closed_cells(t_map *map)
{
	int	row;
	int	column;

	row = 0;
	while (row < map->height)
	{
		column = 0;
		while (column < map->row_len[row])
		{
			if (is_walkable_tile(map->grid[row][column])
				&& !cell_is_closed(map, row, column))
				return (parser_error("Map is not closed by walls"));
			column++;
		}
		row++;
	}
	return (0);
}

int	validate_map(t_map *map)
{
	int	players;

	if (map == NULL || map->grid == NULL)
		return (parser_error("Map is not initialized"));
	players = count_map_players(map);
	if (players == 0)
		return (parser_error("Map has no player"));
	if (players > 1)
		return (parser_error("Map has multiple players"));
	return (validate_closed_cells(map));
}
