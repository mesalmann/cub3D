/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_color.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

static int	skip_color_spaces(const char *line, int index)
{
	while (line[index] != '\0' && ft_isspace(line[index]))
		index++;
	return (index);
}

static int	parse_rgb_component(const char *line, int *index, int *value)
{
	int	number;
	int	i;

	i = skip_color_spaces(line, *index);
	if (!ft_isdigit(line[i]))
		return (-1);
	number = 0;
	while (ft_isdigit(line[i]))
	{
		number = number * 10 + (line[i] - '0');
		if (number > 255)
			return (-1);
		i++;
	}
	*index = skip_color_spaces(line, i);
	*value = number;
	return (0);
}

static int	parse_rgb(const char *line, int index, t_color *color)
{
	if (parse_rgb_component(line, &index, &color->r) == -1)
		return (-1);
	if (line[index] != ',')
		return (-1);
	index++;
	if (parse_rgb_component(line, &index, &color->g) == -1)
		return (-1);
	if (line[index] != ',')
		return (-1);
	index++;
	if (parse_rgb_component(line, &index, &color->b) == -1)
		return (-1);
	if (line[index] != '\0')
		return (-1);
	return (0);
}

static int	select_color_slot(const char *line, int index,
		t_parser *parser, t_color_slot *slot)
{
	if (line[index] != 'F' && line[index] != 'C')
		return (0);
	if (line[index + 1] != '\0' && !ft_isspace(line[index + 1]))
		return (0);
	if (line[index] == 'F')
	{
		slot->target = &parser->floor;
		slot->found = &parser->found_floor;
	}
	else
	{
		slot->target = &parser->ceiling;
		slot->found = &parser->found_ceiling;
	}
	return (1);
}

int	parse_color_line(const char *line, t_parser *parser)
{
	t_color			color;
	t_color_slot	slot;
	int				index;

	if (line == NULL || parser == NULL)
		return (-1);
	index = skip_color_spaces(line, 0);
	if (!select_color_slot(line, index, parser, &slot))
		return (0);
	if (*slot.found)
		return (parser_error("Duplicate color identifier"));
	if (parse_rgb(line, index + 1, &color) == -1)
		return (parser_error("Invalid RGB color"));
	*slot.target = color;
	*slot.found = 1;
	return (1);
}
