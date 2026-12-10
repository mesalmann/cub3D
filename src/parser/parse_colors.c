/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_colors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

int	parse_colors(t_parser *parser)
{
	int	index;
	int	result;

	if (parser == NULL)
		return (parser_error("Parser is not initialized"));
	index = 0;
	while (index < parser->line_count)
	{
		result = parse_color_line(parser->raw_lines[index], parser);
		if (result == -1)
			return (-1);
		index++;
	}
	if (!parser->found_floor)
		return (parser_error("Missing floor color"));
	if (!parser->found_ceiling)
		return (parser_error("Missing ceiling color"));
	return (0);
}
