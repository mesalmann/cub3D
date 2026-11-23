/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 15:07:43 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"

static void	rotate_vector(double *x, double *y, double cos_a, double sin_a)
{
	double	old_x;

	old_x = *x;
	*x = old_x * cos_a - *y * sin_a;
	*y = old_x * sin_a + *y * cos_a;
}

/*
** Harita y ekseni aşağı baktığı için pozitif açı sağa dönüştür.
** dir ve plane aynı matrisle döndüğünden FOV ve diklik korunur.
*/
static void	rotate_player(t_player *player, double angle)
{
	double	cos_a;
	double	sin_a;

	cos_a = cos(angle);
	sin_a = sin(angle);
	rotate_vector(&player->dir_x, &player->dir_y, cos_a, sin_a);
	rotate_vector(&player->plane_x, &player->plane_y, cos_a, sin_a);
}

static int	turn_player(t_cub *cub, double delta)
{
	int	turn;

	turn = cub->keys.turn_right - cub->keys.turn_left;
	if (turn == 0 || delta <= 0.0)
		return (0);
	rotate_player(&cub->player, turn * ROTATION_SPEED * delta);
	return (1);
}

int	update_player(t_cub *cub, double delta)
{
	int	turned;
	int	moved;

	turned = turn_player(cub, delta);
	moved = move_player(cub, delta);
	return (turned || moved);
}
