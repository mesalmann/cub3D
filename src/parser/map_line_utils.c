/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_line_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

int	map_line_length(const char *line)
{
	int	length;

	length = (int)ft_strlen(line);
	if (length > 0 && line[length - 1] == '\n')
		length--;
	if (length > 0 && line[length - 1] == '\r')
		length--;
	return (length);
}

int	is_valid_map_line(const char *line, int length)
{
	int	index;
	int	has_tile;

	if (length <= 0)
		return (0);
	index = 0;
	has_tile = 0;
	while (index < length)
	{
		if (ft_strchr("01NSEW ", line[index]) == NULL)
			return (0);
		if (line[index] != ' ')
			has_tile = 1;
		index++;
	}
	return (has_tile);
}

int	is_config_line(const char *line)
{
	int	index;

	index = 0;
	while (line[index] != '\0' && ft_isspace(line[index]))
		index++;
	if ((ft_strncmp(line + index, "NO", 2) == 0
			|| ft_strncmp(line + index, "SO", 2) == 0
			|| ft_strncmp(line + index, "WE", 2) == 0
			|| ft_strncmp(line + index, "EA", 2) == 0)
		&& (line[index + 2] == '\0' || ft_isspace(line[index + 2])))
		return (1);
	if ((line[index] == 'F' || line[index] == 'C')
		&& (line[index + 1] == '\0' || ft_isspace(line[index + 1])))
		return (1);
	return (0);
}

int	is_blank_line(const char *line)
{
	int	index;

	index = 0;
	while (line[index] != '\0' && ft_isspace(line[index]))
		index++;
	return (line[index] == '\0');
}
