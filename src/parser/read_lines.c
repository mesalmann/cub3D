/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_lines.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

static int	grow_raw_lines(t_parser *parser)
{
	char	**new_lines;
	int		new_capacity;
	int		i;

	new_capacity = parser->line_capacity * 2;
	if (new_capacity == 0)
		new_capacity = 8;
	new_lines = malloc(sizeof(char *) * (new_capacity + 1));
	if (new_lines == NULL)
		return (-1);
	i = 0;
	while (i < parser->line_count)
	{
		new_lines[i] = parser->raw_lines[i];
		i++;
	}
	free(parser->raw_lines);
	parser->raw_lines = new_lines;
	parser->line_capacity = new_capacity;
	return (0);
}

static int	store_raw_line(t_parser *parser, char *line)
{
	if (parser->line_count == parser->line_capacity
		&& grow_raw_lines(parser) == -1)
		return (-1);
	parser->raw_lines[parser->line_count] = line;
	parser->line_count++;
	parser->raw_lines[parser->line_count] = NULL;
	return (0);
}

int	read_cub_lines(int fd, t_parser *parser)
{
	char	*line;

	if (fd < 0 || parser == NULL)
		return (-1);
	line = get_next_line(fd);
	while (line != NULL)
	{
		if (store_raw_line(parser, line) == -1)
		{
			free(line);
			return (parser_error("Could not store file lines"));
		}
		line = get_next_line(fd);
	}
	return (0);
}
