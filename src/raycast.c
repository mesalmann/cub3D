#include "../inc/cub3d.h"

/*
camera_x, image buffer’daki sütunun ekranda nerede olduğunu söylüyor.
 Yani x sütun numarasını -1 ... +1 aralığına çeviriyor.
  -1 sol, 0 orta, +1 sağ gibi düşün.
   Bu henüz oyun dünyasında bir yön değil.
player->dir, oyuncunun oyun haritasında nereye baktığını söylüyor.
 Mesela N için (0,-1), E için (1,0).
 Bu değerler parser sonunda set_player_direction() içinde başlangıç yönüne göre atanıyor.
 player->plane ise oyuncunun baktığı yöne dik olan sağ-sol doğrultu.
  Senin kafanda bunu, görüş üçgeninin karşı kenarı gibi tutabilirsin.
   camera_x = -1...+1 de o plane’in solundan sağına hangi kısmı hedeflediğimizi temsil ediyor. 
   Ama camera_x tek başına yetmiyor; çünkü “sol”un haritada hangi yön olduğu oyuncunun baktığı yöne göre değişiyor.
*/

void	init_ray(t_ray *ray, t_player *player, int x)
{
	//x -> image bufferdaki hangi sütunu çiziyoruz
	//camera_x o sütun kamera düzleminde nereye denk geliyor
	ray->camera_x = -1 + (2.0 / WIN_WIDTH) * x;

	//dir_x ray'in x eksenindeki hareket miktarı, dir_y y eksenindeki hareket miktarı. 
	//İkisi birlikte ray'in tam yönünü belirliyor.
	ray->dir_x = player->dir_x
		+ player->plane_x * ray->camera_x;

	ray->dir_y = player->dir_y
		+ player->plane_y * ray->camera_x;
}

void	init_dda(t_ray *ray, t_player *player)
{
	//map_x ve map_y ray'in hangi karede olduğunu belirliyor.
	//playerın pozisyonunu tam sayıya çevirerek, ray'in hangi karede başladığını buluyoruz.
	ray->map_x = (int)player->pos_x;
	ray->map_y = (int)player->pos_y;

	//deltalarla rayin bir kareden diğerine geçerken ne kadar mesafe kat edeceğini hesaplıyoruz.
	//
	ray->delta_dist_x = fabs(1.0 / ray->dir_x);
	ray->delta_dist_y = fabs(1.0 / ray->dir_y);

	if (ray->dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (player->pos_x - ray->map_x)
			* ray->delta_dist_x;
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
		ray->side_dist_y = (player->pos_y - ray->map_y)
			* ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1.0 - player->pos_y)
			* ray->delta_dist_y;
	}
}

int	is_wall(t_map *map, int x, int y)
{
	//verilen (x, y) grid dışına taşıyorsa duvar say, oyun alanının dışına ray sızmasın.
	if (y < 0 || y >= map->height)
		return (1);
	if (x < 0 || x >= map->row_len[y])
		return (1);
	//grid içindeyse asıl kontrol: o karede '1' var mı yani gerçek bir duvar mı.
	return (map->grid[y][x] == '1');
}

void	perform_dda(t_ray *ray, t_map *map)
{
	int	hit;

	hit = 0;
	while (!hit)
	{
		//x ve y yönündeki bir sonraki grid çizgisine olan mesafeleri karşılaştır,
		//hangisi daha yakınsa ray o yönde tek hücre ilerlesin.
		if (ray->side_dist_x < ray->side_dist_y)
		{
			//x yönünde bir hücre atla, bir sonraki x çizgisine olan mesafeyi güncelle.
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->hit_side = 0;
		}
		else
		{
			//aynısı y yönü için: hücre atla, mesafeyi güncelle.
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->hit_side = 1;
		}
		//yeni girilen kare duvarsa döngü durur, değilse bir adım daha atılır.
		hit = is_wall(map, ray->map_x, ray->map_y);
	}
}

void	calc_wall_dist(t_ray *ray, t_player *player)
{
	//çarpılan noktanın oyuncuya öklid değil, dik (perpendicular) mesafesini bul.
	//böylece kenar sütunlar açılı gittiği için oluşan "fisheye" bozulması engellenir.
	if (ray->hit_side == 0)
		ray->perp_dist = (ray->map_x - player->pos_x
				+ (1 - ray->step_x) / 2) / ray->dir_x;
	else
		ray->perp_dist = (ray->map_y - player->pos_y
				+ (1 - ray->step_y) / 2) / ray->dir_y;
	//duvar ne kadar yakınsa şerit o kadar uzun olsun diye mesafeyle ters orantılı yükseklik.
	ray->line_height = (int)(WIN_HEIGHT / ray->perp_dist);
	//şeridi ekranın dikeyde ortasına (ufuk çizgisine) göre ortala.
	ray->draw_start = -ray->line_height / 2 + WIN_HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = ray->line_height / 2 + WIN_HEIGHT / 2;
	//yakın bir duvarda şerit ekran sınırlarını taşabileceğinden clamp'le.
	if (ray->draw_end >= WIN_HEIGHT)
		ray->draw_end = WIN_HEIGHT - 1;
}