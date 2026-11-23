/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:11:22 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

/*
** forward ve strafe -1, 0 veya 1'dir. Vektör uzunluklarına bölünür ki
** çapraz hareket tek yöndeki hareketten hızlı olmasın.
** Sağ yön, dir'in saat yönünde 90 derece döndürülmüş hâlidir.
*/
static int	movement_vector(t_cub *cub, double delta, double *dx, double *dy)
{
	int		forward;
	int		strafe;
	double	scale;

	forward = cub->keys.move_forward - cub->keys.move_backward;
	strafe = cub->keys.move_right - cub->keys.move_left;
	if ((forward == 0 && strafe == 0) || delta <= 0.0)
		return (0);
	scale = MOVE_SPEED * delta / sqrt(forward * forward + strafe * strafe);
	*dx = (forward * cub->player.dir_x - strafe * cub->player.dir_y) * scale;
	*dy = (forward * cub->player.dir_y + strafe * cub->player.dir_x) * scale;
	return (1);
}

/*
** X ve Y ayrı denenir; engellenmeyen eksende duvar boyunca kayılır.
** Adımlar COLLISION_RADIUS'u aşmayacak şekilde bölünür; böylece
** yüksek hız veya büyük delta oyuncuyu duvarın öbür yanına atlatamaz.
*/
static void	slide_player(t_cub *cub, double dx, double dy)
{
	t_player	*player;
	int			steps;
	int			i;
	double		step_x;
	double		step_y;

	player = &cub->player;
	steps = (int)ceil(fmax(fabs(dx), fabs(dy)) / COLLISION_RADIUS);
	step_x = dx / steps;
	step_y = dy / steps;
	i = 0;
	while (i < steps)
	{
		if (collides(&cub->map, player->pos_x + step_x, player->pos_y))
			player->pos_x = contact_position(player->pos_x, step_x);
		else
			player->pos_x += step_x;
		if (collides(&cub->map, player->pos_x, player->pos_y + step_y))
			player->pos_y = contact_position(player->pos_y, step_y);
		else
			player->pos_y += step_y;
		i++;
	}
}

int	move_player(t_cub *cub, double delta)
{
	double	dx;
	double	dy;
	double	old_x;
	double	old_y;

	if (!movement_vector(cub, delta, &dx, &dy))
		return (0);
	old_x = cub->player.pos_x;
	old_y = cub->player.pos_y;
	slide_player(cub, dx, dy);
	return (cub->player.pos_x != old_x || cub->player.pos_y != old_y);
}
