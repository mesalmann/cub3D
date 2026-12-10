/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

char	map_cell_at(t_map *map, int row, int column)
{
	if (row < 0 || row >= map->height)
		return (' ');
	if (column < 0 || column >= map->row_len[row])
		return (' ');
	return (map->grid[row][column]);
}

int	is_walkable_tile(char tile)
{
	if (tile == '0' || ft_strchr("NSEW", tile) != NULL)
		return (1);
	return (0);
}

int	count_map_players(t_map *map)
{
	int	row;
	int	column;
	int	players;

	players = 0;
	row = 0;
	while (row < map->height)
	{
		column = 0;
		while (column < map->row_len[row])
		{
			if (ft_strchr("NSEW", map->grid[row][column]) != NULL)
				players++;
			column++;
		}
		row++;
	}
	return (players);
}
