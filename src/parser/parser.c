/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

static void	cleanup_parse_context(t_parser *parser, t_map *map)
{
	free_map(map);
	free_texture_paths(parser);
	free_raw_lines(parser);
}

static int	read_scene_file(const char *path, t_parser *parser)
{
	int	fd;
	int	result;

	fd = open_cub_fil(path);
	if (fd == -1)
		return (-1);
	result = read_cub_lines(fd, parser);
	if (close(fd) == -1 && result == 0)
		return (parser_error("Could not close scene file"));
	return (result);
}

static int	parse_scene_data(t_parser *parser, t_map *map)
{
	if (parse_textures(parser) == -1)
		return (-1);
	if (validate_texture_files(parser) == -1)
		return (-1);
	if (parse_colors(parser) == -1)
		return (-1);
	if (parse_map(parser, map) == -1)
		return (-1);
	return (validate_map(map));
}

int	parse_cub(const char *path, t_cub *cub)
{
	t_parser	parser;
	t_map		map;
	int			result;

	init_parser(&parser);
	init_map(&map);
	result = read_scene_file(path, &parser);
	if (result == 0)
		result = parse_scene_data(&parser, &map);
	if (result == 0)
		result = transfer_parser_to_cub(&parser, &map, cub);
	cleanup_parse_context(&parser, &map);
	return (result);
}
