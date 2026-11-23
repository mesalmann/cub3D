/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 14:26:46 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTOR_H
# define EXECUTOR_H

# include "cub3d.h"

# define ROTATION_SPEED		2.5
# define MOVE_SPEED			3.0
# define COLLISION_RADIUS	0.2
# define CONTACT_GAP		1e-9
# define MAX_FRAME_DELTA	0.05
# define TEXTURE_COUNT		4
# define TEXTURE_BPP		32

void		draw_ceiling_floor(t_cub *cub, t_ray *ray, int x);
void		cub_destroy(t_cub *cub);
int			handle_close(t_cub *cub);
int			handle_key_press(int keycode, t_cub *cub);
int			handle_key_release(int keycode, t_cub *cub);
int			update_player(t_cub *cub, double delta);
int			move_player(t_cub *cub, double delta);
int			collides(t_map *map, double x, double y);
double		contact_position(double pos, double step);
int			load_textures(t_cub *cub);
t_direction	wall_direction(t_ray *ray);
void		draw_wall_column(t_cub *cub, t_ray *ray, int x);
double		frame_delta(void);

#endif
