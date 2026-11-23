/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/22 11:55:08 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "platform.h"
#include "executor.h"

static void	render_column(t_cub *cub, int x)
{
	t_ray	ray;

	init_ray(&ray, &cub->player, x);
	init_dda(&ray, &cub->player);
	perform_dda(&ray, &cub->map);
	calc_wall_dist(&ray, &cub->player);
	draw_ceiling_floor(cub, &ray, x);
	draw_wall_column(cub, &ray, x);
}

void	render_frame(t_cub *cub)
{
	int	x;

	x = 0;
	while (x < WIN_WIDTH)
	{
		render_column(cub, x);
		x++;
	}
	mlx_put_image_to_window(cub->mlx.mlx_ptr, cub->mlx.win_ptr,
		cub->mlx.frame.img_ptr, 0, 0);
}

static int	game_loop(t_cub *cub)
{
	if (update_player(cub, frame_delta()))
		render_frame(cub);
	return (0);
}

static int	handle_expose(t_cub *cub)
{
	mlx_put_image_to_window(cub->mlx.mlx_ptr, cub->mlx.win_ptr,
		cub->mlx.frame.img_ptr, 0, 0);
	return (0);
}

void	start_render(t_cub *cub)
{
	void	*win;

	win = cub->mlx.win_ptr;
	render_frame(cub);
	mlx_hook(win, EV_KEY_PRESS, MASK_KEY_PRESS, handle_key_press, cub);
	mlx_hook(win, EV_KEY_RELEASE, MASK_KEY_RELEASE, handle_key_release, cub);
	mlx_hook(win, EV_DESTROY, MASK_DESTROY, handle_close, cub);
	mlx_hook(win, EV_EXPOSE, MASK_EXPOSE, handle_expose, cub);
	mlx_loop_hook(cub->mlx.mlx_ptr, game_loop, cub);
	mlx_loop(cub->mlx.mlx_ptr);
}
