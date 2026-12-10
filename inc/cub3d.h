/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <math.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include "libft.h"
# include "mlx.h"

# define WIN_WIDTH 1200
# define WIN_HEIGHT 800
# define WIN_TITLE "Cub Seker"

typedef enum e_direction
{
	DIR_NORTH,
	DIR_SOUTH,
	DIR_EAST,
	DIR_WEST
}	t_direction;

typedef struct s_color
{
	int	r;
	int	g;
	int	b;
}	t_color;

typedef struct s_color_slot
{
	t_color	*target;
	int		*found;
}	t_color_slot;

typedef struct s_img
{
	void	*img_ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_textures
{
	char	*path[4];
	t_img	wall[4];
}	t_textures;

typedef struct s_map
{
	char	**grid;
	int		*row_len;
	int		height;
	int		width;
}	t_map;

typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_spawn
{
	int		row;
	int		column;
	char	direction;
}	t_spawn;

typedef struct s_keys
{
	int	move_forward;
	int	move_backward;
	int	move_left;
	int	move_right;
	int	turn_left;
	int	turn_right;
}	t_keys;

typedef struct s_ray
{
	double	camera_x;
	double	dir_x;
	double	dir_y;
	int		map_x;
	int		map_y;
	double	side_dist_x;
	double	side_dist_y;
	double	delta_dist_x;
	double	delta_dist_y;
	int		step_x;
	int		step_y;
	int		hit_side;
	double	perp_dist;
	int		line_height;
	int		draw_start;
	int		draw_end;
}	t_ray;

typedef struct s_parser
{
	char	*path[4];
	int		found[4];
	t_color	floor;
	t_color	ceiling;
	int		found_floor;
	int		found_ceiling;
	char	**raw_lines;
	int		line_capacity;
	int		line_count;
}	t_parser;

typedef struct s_mlx
{
	void	*mlx_ptr;
	void	*win_ptr;
	t_img	frame;
}	t_mlx;

typedef struct s_cub
{
	t_mlx		mlx;
	t_map		map;
	t_player	player;
	t_keys		keys;
	t_textures	textures;
	t_color		floor_color;
	t_color		ceiling_color;
}	t_cub;

/* render (render-init branch) */
int		cub_init(t_cub *cub);
int		mlx_sys_init(t_cub *cub);
int		image_init(t_cub *cub);
void	put_pixel(t_img *img, int x, int y, int color);
void	init_ray(t_ray *ray, t_player *player, int x);
void	init_dda(t_ray *ray, t_player *player);
int		is_wall(t_map *map, int x, int y);
void	perform_dda(t_ray *ray, t_map *map);
void	calc_wall_dist(t_ray *ray, t_player *player);
void	render_frame(t_cub *cub);
void	start_render(t_cub *cub);

/* parser (main branch) */
void	init_parser(t_parser *parser);
void	init_map(t_map *map);
void	init_cub(t_cub *cub);
int		parser_error(const char *message);
int		parser_errno_error(const char *subject);
int		parse_cub(const char *path, t_cub *cub);
int		open_cub_fil(const char *arg);
int		read_cub_lines(int fd, t_parser *parser);
int		parse_texture_line(const char *line, t_parser *parser);
int		parse_textures(t_parser *parser);
int		validate_texture_files(t_parser *parser);
int		parse_color_line(const char *line, t_parser *parser);
int		parse_colors(t_parser *parser);
int		map_line_length(const char *line);
int		is_valid_map_line(const char *line, int length);
int		is_config_line(const char *line);
int		is_blank_line(const char *line);
int		parse_map(t_parser *parser, t_map *map);
char	map_cell_at(t_map *map, int row, int column);
int		is_walkable_tile(char tile);
int		count_map_players(t_map *map);
int		validate_map(t_map *map);
int		transfer_parser_to_cub(t_parser *parser, t_map *map, t_cub *cub);
void	free_raw_lines(t_parser *parser);
void	free_texture_paths(t_parser *parser);
void	free_map(t_map *map);
void	free_cub_data(t_cub *cub);

#endif
