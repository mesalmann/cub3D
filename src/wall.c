/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 20:22:44 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/*
** Sonuç, çarpılan duvar yüzeyinin baktığı yöndür; yüzey her zaman
** ray'in geldiği tarafa bakar. hit_side 0 dikey bir grid çizgisinde,
** 1 yatay bir grid çizgisinde çarpma demektir. Harita y ekseni aşağı
** doğru büyüdüğü için step_y > 0 güneye giden ray'dir ve kuzeye bakan
** yüzeye çarpar.
*/
t_direction	wall_direction(t_ray *ray)
{
	if (ray->hit_side == 0)
	{
		if (ray->step_x > 0)
			return (DIR_WEST);
		return (DIR_EAST);
	}
	if (ray->step_y > 0)
		return (DIR_NORTH);
	return (DIR_SOUTH);
}

/*
** Çarpma noktasının yüzey üzerindeki kesirli konumu texture sütununa
** çevrilir. NORTH ve EAST yüzeylerine bakan kişi için dünya koordinatı
** ekranın sağına doğru azalır; texture ayna görüntüsü olmasın diye bu
** iki yüzeyde sütun ters çevrilir.
*/
static int	texture_x(t_cub *cub, t_ray *ray, t_img *texture,
		t_direction face)
{
	double	wall_x;
	int		column;

	if (ray->hit_side == 0)
		wall_x = cub->player.pos_y + ray->perp_dist * ray->dir_y;
	else
		wall_x = cub->player.pos_x + ray->perp_dist * ray->dir_x;
	wall_x -= floor(wall_x);
	column = (int)(wall_x * texture->width);
	if (face == DIR_NORTH || face == DIR_EAST)
		column = texture->width - 1 - column;
	return (column);
}

/*
** Texture belleğine erişilen tek yer: koordinatlar image sınırlarına
** çekilir, satır adresi line_len ile hesaplanır.
*/
static unsigned int	texture_pixel(t_img *texture, int x, int y)
{
	if (x < 0)
		x = 0;
	if (x >= texture->width)
		x = texture->width - 1;
	if (y < 0)
		y = 0;
	if (y >= texture->height)
		y = texture->height - 1;
	return (*(unsigned int *)(texture->addr + y * texture->line_len
		+ x * (texture->bpp / 8)));
}

/*
** Ekran satırı, duvarın kırpılmamış üst kenarına olan uzaklığıyla
** texture satırına eşlenir; böylece ekrandan taşan duvarlarda da
** texture'ın görünen kısmı doğru kalır.
*/
void	draw_wall_column(t_cub *cub, t_ray *ray, int x)
{
	t_direction	face;
	t_img		*texture;
	int			column;
	double		scale;
	int			y;

	face = wall_direction(ray);
	texture = &cub->textures.wall[face];
	column = texture_x(cub, ray, texture, face);
	scale = (double)texture->height / fmax(ray->line_height, 1);
	y = ray->draw_start;
	while (y <= ray->draw_end)
	{
		put_pixel(&cub->mlx.frame, x, y, texture_pixel(texture, column,
				(int)((y - WIN_HEIGHT / 2 + ray->line_height / 2) * scale)));
		y++;
	}
}
