/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_textures.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"

static int	has_xpm_extension(const char *path)
{
	size_t	length;

	length = ft_strlen(path);
	if (length < 4)
		return (0);
	return (ft_strncmp(path + length - 4, ".xpm", 5) == 0);
}

static int	is_texture_directory(const char *path)
{
	int	fd;

	fd = open(path, O_DIRECTORY);
	if (fd == -1)
		return (0);
	close(fd);
	return (1);
}

static int	check_texture_file(const char *path)
{
	int	fd;

	if (!has_xpm_extension(path))
		return (parser_error("Texture file must have .xpm extension"));
	if (is_texture_directory(path))
		return (parser_error("Texture path is a directory"));
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (parser_errno_error(path));
	close(fd);
	return (0);
}

int	validate_texture_files(t_parser *parser)
{
	int	direction;

	direction = 0;
	while (direction < 4)
	{
		if (check_texture_file(parser->path[direction]) == -1)
			return (-1);
		direction++;
	}
	return (0);
}
