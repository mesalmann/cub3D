/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 20:23:07 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** camera_x, image buffer'daki sütunun ekranda nerede olduğunu söylüyor:
** x sütun numarasını -1 ... +1 aralığına çeviriyor (-1 sol, 0 orta,
** +1 sağ). Bu henüz oyun dünyasında bir yön değil.
** player->dir, oyuncunun haritada nereye baktığını söylüyor; örneğin N
** için (0,-1), E için (1,0). Bu değerler parser sonunda
** set_player_direction() içinde başlangıç yönüne göre atanıyor.
** player->plane ise oyuncunun baktığı yöne dik olan sağ-sol doğrultu;
** bunu görüş üçgeninin karşı kenarı gibi düşünebilirsin. camera_x,
** o plane'in solundan sağına hangi kısmı hedeflediğimizi temsil ediyor.
** Ama camera_x tek başına yetmiyor; çünkü "sol"un haritada hangi yön
** olduğu oyuncunun baktığı yöne göre değişiyor.
** dir_x ray'in x eksenindeki, dir_y y eksenindeki hareket miktarı;
** ikisi birlikte ray'in tam yönünü belirliyor. delta_dist, ray'in bir
** kareden diğerine geçerken kat edeceği mesafe ve yalnızca bu yöne bağlı.
*/
void	init_ray(t_ray *ray, t_player *player, int x)
{
	ray->camera_x = -1 + (2.0 / WIN_WIDTH) * x;
	ray->dir_x = player->dir_x + player->plane_x * ray->camera_x;
	ray->dir_y = player->dir_y + player->plane_y * ray->camera_x;
	ray->delta_dist_x = fabs(1.0 / ray->dir_x);
	ray->delta_dist_y = fabs(1.0 / ray->dir_y);
}

/*
** map_x ve map_y ray'in hangi karede olduğunu belirliyor: oyuncunun
** pozisyonu tam sayıya çevrilerek ray'in başladığı kare bulunuyor.
** step, ray'in her eksende hangi yöne ilerleyeceği; side_dist, ray'in
** başlangıçtan ilk x ve y grid çizgisine kadar kat edeceği mesafe.
*/
void	init_dda(t_ray *ray, t_player *player)
{
	ray->map_x = (int)player->pos_x;
	ray->map_y = (int)player->pos_y;
	if (ray->dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (player->pos_x - ray->map_x) * ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1.0 - player->pos_x)
			* ray->delta_dist_x;
	}
	if (ray->dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (player->pos_y - ray->map_y) * ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1.0 - player->pos_y)
			* ray->delta_dist_y;
	}
}

/*
** Verilen (x, y) grid dışına taşıyorsa duvar sayılır; böylece ray oyun
** alanının dışına sızmaz. Grid içindeyse asıl kontrol, o karede '1'
** yani gerçek bir duvar olup olmadığıdır.
*/
int	is_wall(t_map *map, int x, int y)
{
	if (y < 0 || y >= map->height)
		return (1);
	if (x < 0 || x >= map->row_len[y])
		return (1);
	return (map->grid[y][x] == '1');
}

/*
** Her adımda x ve y yönündeki bir sonraki grid çizgisine olan mesafeler
** karşılaştırılır; hangisi daha yakınsa ray o yönde tek hücre ilerler ve
** o eksenin bir sonraki çizgiye olan mesafesi güncellenir. Yeni girilen
** kare duvarsa döngü durur, değilse bir adım daha atılır.
*/
void	perform_dda(t_ray *ray, t_map *map)
{
	int	hit;

	hit = 0;
	while (!hit)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->hit_side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->hit_side = 1;
		}
		hit = is_wall(map, ray->map_x, ray->map_y);
	}
}

/*
** Çarpılan noktanın oyuncuya öklid değil, dik (perpendicular) mesafesi
** bulunur; böylece kenar sütunlar açılı gittiği için oluşan "fisheye"
** bozulması engellenir. Duvar ne kadar yakınsa şerit o kadar uzun
** olsun diye yükseklik mesafeyle ters orantılıdır. Şerit ekranın dikey
** ortasına (ufuk çizgisine) göre ortalanır ve tam line_height satır
** kaplar; yakın bir duvarda ekran sınırlarını taşabileceği için kırpılır.
*/
void	calc_wall_dist(t_ray *ray, t_player *player)
{
	if (ray->hit_side == 0)
		ray->perp_dist = (ray->map_x - player->pos_x
				+ (1 - ray->step_x) / 2) / ray->dir_x;
	else
		ray->perp_dist = (ray->map_y - player->pos_y
				+ (1 - ray->step_y) / 2) / ray->dir_y;
	ray->line_height = (int)(WIN_HEIGHT / ray->perp_dist);
	ray->draw_start = -ray->line_height / 2 + WIN_HEIGHT / 2;
	ray->draw_end = ray->draw_start + ray->line_height - 1;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	if (ray->draw_end >= WIN_HEIGHT)
		ray->draw_end = WIN_HEIGHT - 1;
}
