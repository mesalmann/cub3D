/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_texture.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

static int	skip_spaces(const char *line, int index)
{
	while (line[index] != '\0' && ft_isspace(line[index]))
		index++;
	return (index);
}

static int	get_texture_direction(const char *line, int index)
{
	int	direction;

	direction = -1;
	if (ft_strncmp(line + index, "NO", 2) == 0)
		direction = DIR_NORTH;
	else if (ft_strncmp(line + index, "SO", 2) == 0)
		direction = DIR_SOUTH;
	else if (ft_strncmp(line + index, "WE", 2) == 0)
		direction = DIR_WEST;
	else if (ft_strncmp(line + index, "EA", 2) == 0)
		direction = DIR_EAST;
	if (direction != -1 && line[index + 2] != '\0'
		&& !ft_isspace(line[index + 2]))
		return (-1);
	return (direction);
}

static int	extract_texture_path(const char *line, int index, char **path)
{
	int	start;

	index = skip_spaces(line, index);
	start = index;
	while (line[index] != '\0' && !ft_isspace(line[index]))
		index++;
	if (index == start)
		return (-1);
	*path = ft_substr(line, start, index - start);
	if (*path == NULL)
		return (-1);
	index = skip_spaces(line, index);
	if (line[index] != '\0')
	{
		free(*path);
		*path = NULL;
		return (-1);
	}
	return (0);
}

int	parse_texture_line(const char *line, t_parser *parser)
{
	char	*path;
	int		index;
	int		direction;

	if (line == NULL || parser == NULL)
		return (-1);
	index = skip_spaces(line, 0);
	direction = get_texture_direction(line, index);
	if (direction == -1)
		return (0);
	if (parser->found[direction])
		return (parser_error("Duplicate texture identifier"));
	path = NULL;
	if (extract_texture_path(line, index + 2, &path) == -1)
		return (parser_error("Invalid texture path"));
	parser->path[direction] = path;
	parser->found[direction] = 1;
	return (1);
}

int	parse_textures(t_parser *parser)
{
	int	index;
	int	result;

	index = 0;
	while (index < parser->line_count)
	{
		result = parse_texture_line(parser->raw_lines[index], parser);
		if (result == -1)
			return (-1);
		index++;
	}
	index = 0;
	while (index < 4)
	{
		if (!parser->found[index])
			return (parser_error("Missing texture identifier"));
		index++;
	}
	return (0);
}
