/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collision.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:17:06 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

static int	is_blocked(t_map *map, double x, double y)
{
	return (!is_walkable_tile(map_cell_at(map, (int)floor(y),
				(int)floor(x))));
}

/*
** Oyuncu, yarı genişliği COLLISION_RADIUS olan bir kare olarak ele alınır.
** Yarıçap 0.5'ten küçük olduğundan kare en fazla 2x2 hücreye değer;
** dört köşeyi kontrol etmek bu hücrelerin hepsini kapsar ve duvar
** köşelerinden çapraz geçişi engeller.
*/
int	collides(t_map *map, double x, double y)
{
	return (is_blocked(map, x - COLLISION_RADIUS, y - COLLISION_RADIUS)
		|| is_blocked(map, x + COLLISION_RADIUS, y - COLLISION_RADIUS)
		|| is_blocked(map, x - COLLISION_RADIUS, y + COLLISION_RADIUS)
		|| is_blocked(map, x + COLLISION_RADIUS, y + COLLISION_RADIUS));
}

/*
** Engellenen adım yerine oyuncu, kutusu duvara CONTACT_GAP kadar
** yaklaşacak noktaya yerleştirilir. Adım COLLISION_RADIUS'tan kısa
** olduğundan engel, kutunun ön kenarının girdiği hücredir. Böylece
** durma mesafesi frame süresinden bağımsızdır ve duvara yaslanmışken
** küçük adımlar sürünme ile gereksiz çizim üretmez.
*/
double	contact_position(double pos, double step)
{
	double	wall_edge;

	if (step > 0.0)
	{
		wall_edge = floor(pos + COLLISION_RADIUS + step);
		return (fmax(pos, wall_edge - COLLISION_RADIUS - CONTACT_GAP));
	}
	wall_edge = floor(pos - COLLISION_RADIUS + step) + 1.0;
	return (fmin(pos, wall_edge + COLLISION_RADIUS + CONTACT_GAP));
}
