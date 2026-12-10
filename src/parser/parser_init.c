/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

void	init_parser(t_parser *parser)
{
	if (parser == NULL)
		return ;
	ft_bzero(parser, sizeof(t_parser));
	parser->floor.r = -1;
	parser->floor.g = -1;
	parser->floor.b = -1;
	parser->ceiling.r = -1;
	parser->ceiling.g = -1;
	parser->ceiling.b = -1;
}

void	init_map(t_map *map)
{
	if (map == NULL)
		return ;
	map->grid = NULL;
	map->row_len = NULL;
	map->height = 0;
	map->width = 0;
}

void	init_cub(t_cub *cub)
{
	if (cub == NULL)
		return ;
	ft_bzero(cub, sizeof(t_cub));
}
