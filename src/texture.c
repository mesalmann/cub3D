/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:22:52 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/*
** Yükleme başarısız olsa bile image burada bırakılmaz; texture
** cub->textures.wall içinde kaldığı için cub_destroy tarafından
** temizlenir. Texture mapping her pikseli 4 byte olarak okuyacağı
** için yalnızca TEXTURE_BPP derinliğindeki image'lar kabul edilir.
*/
static int	load_texture(void *mlx_ptr, t_img *texture, char *path)
{
	texture->img_ptr = mlx_xpm_file_to_image(mlx_ptr, path,
			&texture->width, &texture->height);
	if (texture->img_ptr != NULL)
		texture->addr = mlx_get_data_addr(texture->img_ptr, &texture->bpp,
				&texture->line_len, &texture->endian);
	if (texture->img_ptr == NULL || texture->addr == NULL
		|| texture->bpp != TEXTURE_BPP
		|| texture->width <= 0 || texture->height <= 0)
	{
		printf("Error\nInvalid or unsupported XPM texture: %s\n", path);
		return (1);
	}
	return (0);
}

/*
** wall[i] her zaman path[i]'den yüklenir; yön eşlemesi parser'ın
** t_direction ile kurduğu şekliyle korunur.
*/
int	load_textures(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < TEXTURE_COUNT)
	{
		if (load_texture(cub->mlx.mlx_ptr, &cub->textures.wall[i],
				cub->textures.path[i]))
			return (1);
		i++;
	}
	return (0);
}
