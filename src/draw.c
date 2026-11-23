/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 20:23:07 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/*
** (x, y) pikselinin buffer içindeki byte konumunu bulup color'ı oraya
** yazar.
** offset = y * line_len (kaç satır aşağı)
**        + x * (bpp / 8) (satır içinde kaç byte sağa)
** dst = addr + offset: char* çünkü offset byte cinsinden ve pointer
** 1 byte'lık adımlarla ilerliyor.
** unsigned int*'a cast: color 4 byte'lık tek blok, tek seferde
** yazabilmek için.
*/
void	put_pixel(t_img *img, int x, int y, int color)
{
	int		offset;
	char	*dst;

	if (x < 0 || x >= img->width || y < 0 || y >= img->height)
		return ;
	offset = (y * img->line_len) + (x * (img->bpp / 8));
	dst = img->addr + offset;
	*(unsigned int *)dst = color;
}

static int	color_to_int(t_color color)
{
	return ((color.r << 16) | (color.g << 8) | color.b);
}

/*
** Duvar şeridinin üstünü tavan, altını zemin rengiyle doldurur.
** draw_wall_column ile birlikte sütunun her pikseli frame başına
** tam bir kez yazılır; bu yüzden frame'i ayrıca temizlemeye gerek yok.
*/
void	draw_ceiling_floor(t_cub *cub, t_ray *ray, int x)
{
	int	ceiling_rgb;
	int	floor_rgb;
	int	y;

	ceiling_rgb = color_to_int(cub->ceiling_color);
	floor_rgb = color_to_int(cub->floor_color);
	y = 0;
	while (y < ray->draw_start)
	{
		put_pixel(&cub->mlx.frame, x, y, ceiling_rgb);
		y++;
	}
	y = ray->draw_end + 1;
	while (y < WIN_HEIGHT)
	{
		put_pixel(&cub->mlx.frame, x, y, floor_rgb);
		y++;
	}
}
