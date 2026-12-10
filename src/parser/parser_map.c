/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

static int	find_map_start(t_parser *parser)
{
	int	line_index;
	int	column;

	line_index = 0;
	while (line_index < parser->line_count)
	{
		column = 0;
		while (parser->raw_lines[line_index][column] != '\0'
			&& ft_isspace(parser->raw_lines[line_index][column]))
			column++;
		if (parser->raw_lines[line_index][column] == '\0'
			|| is_config_line(parser->raw_lines[line_index]))
			line_index++;
		else if (ft_strchr("01NSEW",
				parser->raw_lines[line_index][column]) != NULL)
			return (line_index);
		else
			return (-2);
	}
	return (-1);
}

static int	find_map_end(t_parser *parser, int start)
{
	int	end;

	end = parser->line_count;
	while (end > start && is_blank_line(parser->raw_lines[end - 1]))
		end--;
	return (end);
}

static int	allocate_map(t_map *map, int height)
{
	map->height = height;
	map->grid = ft_calloc((size_t)height + 1, sizeof(char *));
	map->row_len = ft_calloc((size_t)height, sizeof(int));
	if (map->grid == NULL || map->row_len == NULL)
		return (parser_error("Could not allocate map"));
	return (0);
}

static int	copy_map_rows(t_parser *parser, t_map *map, int start)
{
	int	row;
	int	length;

	if (allocate_map(map, find_map_end(parser, start) - start) == -1)
		return (-1);
	row = 0;
	while (row < map->height)
	{
		length = map_line_length(parser->raw_lines[start + row]);
		if (!is_valid_map_line(parser->raw_lines[start + row], length))
			return (parser_error("Invalid line inside map"));
		map->grid[row] = ft_substr(parser->raw_lines[start + row], 0, length);
		if (map->grid[row] == NULL)
			return (parser_error("Could not copy map line"));
		map->row_len[row] = length;
		if (length > map->width)
			map->width = length;
		row++;
	}
	return (0);
}

int	parse_map(t_parser *parser, t_map *map)
{
	int	start;

	if (parser == NULL || map == NULL)
		return (parser_error("Parser or map is not initialized"));
	start = find_map_start(parser);
	if (start == -2)
		return (parser_error("Unknown element before map"));
	if (start == -1)
		return (parser_error("Missing map"));
	if (copy_map_rows(parser, map, start) == -1)
	{
		free_map(map);
		return (-1);
	}
	return (0);
}
