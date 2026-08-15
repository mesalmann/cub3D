/* ************************************************************************** */
/*                                                                            */
/*   cub3d_structs.h                                                         */
/*   Data structures for the cub3D raycasting engine.                       */
/*   This is a starting skeleton, not a finished header: field names,       */
/*   groupings and comments are meant to be understood, questioned and      */
/*   adapted while you write the actual implementation.                     */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_STRUCTS_H
# define CUB3D_STRUCTS_H

# include "../minilibx_mms/mlx.h"
# include <stdlib.h>
# include <stdio.h>

# define WIN_WIDTH 1200
# define WIN_HEIGHT 800
# define WIN_TITLE "Cub Seker"

/*
** ============================================================================
** DIRECTION
** Shared vocabulary: which map char the player spawned on, which side of a
** wall a ray hit, and which texture to pull from - all four use the same
** four values, so one enum instead of three separate sets of magic numbers.
** ============================================================================
*/
typedef enum e_direction
{
	DIR_NORTH,
	DIR_SOUTH,
	DIR_EAST,
	DIR_WEST
}	t_direction;

/*
** ============================================================================
** COLOR
** One RGB triplet. Reused as-is for both floor_color and ceiling_color.
** ============================================================================
*/
typedef struct s_color
{
	int	r;
	int	g;
	int	b;
}	t_color;

/*
** ============================================================================
** IMG
** Wrapper around one mlx image buffer. The exact same shape is used both
** for the window frame you draw pixels INTO every tick, and for each wall
** texture you read pixels FROM - so one struct covers both cases.
** ============================================================================
*/
typedef struct s_img
{
	void	*img_ptr;
	char	*addr;
	int		bpp;			/* bits per pixel */
	int		line_len;		/* bytes per row */
	int		endian;
	int		width;
	int		height;
}	t_img;

/*
** ============================================================================
** TEXTURES
** wall[DIR_NORTH], wall[DIR_SOUTH], wall[DIR_EAST], wall[DIR_WEST].
** An array indexed by t_direction instead of four named fields - the
** rendering code just does textures.wall[hit_side], no branching needed.
** ============================================================================
*/
typedef struct s_textures
{
	t_img	wall[4];
}	t_textures;

/*
** ============================================================================
** MAP
** The grid, kept exactly as it looks in the .cub file.
** Rows are NOT assumed to share one width: spaces are valid map content,
** so each row keeps its own length instead of being padded to a fixed size.
** ============================================================================
*/
typedef struct s_map
{
	char	**grid;			/* grid[row] = one raw line of the map */
	int		*row_len;		/* row_len[row] = length of that specific row */
	int		height;			/* number of rows */
	int		width;			/* length of the LONGEST row (bounding box only) */
}	t_map;

/*
** ============================================================================
** PLAYER
** Position + orientation stored as vectors, not an angle.
** dir_x / dir_y     : unit vector, where the player currently faces.
** plane_x / plane_y : camera plane, perpendicular to dir, controls the FOV.
** Turning is a matrix rotation applied to both vectors - no trig call
** needed on every single frame.
** ============================================================================
*/
typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

/*
** ============================================================================
** KEYS
** Current input state, deliberately separate from t_player.
** t_player answers "where is the player right now" (physical state).
** t_keys answers "what is the user pressing right now" (input state).
** The main loop reads this each tick and updates the player accordingly.
** ============================================================================
*/
typedef struct s_keys
{
	int	move_forward;
	int	move_backward;
	int	move_left;
	int	move_right;
	int	turn_left;
	int	turn_right;
}	t_keys;

/*
** ============================================================================
** RAY
** Everything needed to trace ONE screen column.
** Rebuilt from scratch for every column, every frame - it never outlives a
** single render pass and never needs to be freed.
** ============================================================================
*/
typedef struct s_ray
{
	double	camera_x;		/* x in camera space, range [-1, 1] */
	double	dir_x;
	double	dir_y;

	int		map_x;			/* current grid cell the ray is standing in */
	int		map_y;

	double	side_dist_x;	/* distance to the first x / y grid line */
	double	side_dist_y;

	double	delta_dist_x;	/* distance between two consecutive x / y lines */
	double	delta_dist_y;

	int		step_x;			/* +1 or -1 */
	int		step_y;

	int		hit_side;		/* 0 = hit a vertical (x) wall, 1 = horizontal (y) */
	double	perp_dist;		/* perpendicular distance - avoids the fisheye effect */

	int		line_height;
	int		draw_start;
	int		draw_end;
}	t_ray;

/*
** ============================================================================
** PARSER
** Scratch space used only while reading the .cub file.
** It never touches the render loop, and can be discarded completely once
** the scene has been validated and copied into t_cub. Keeping it separate
** stops leftover parsing state from leaking into the running game.
** ============================================================================
*/
typedef struct s_parser
{
	char	*path[4];		/* indexed by t_direction: texture file paths */
	int		found[4];		/* indexed by t_direction: duplicate detection */

	t_color	floor;
	t_color	ceiling;
	int		found_floor;
	int		found_ceiling;

	char	**raw_lines;	/* every line read from the file, unmodified */
	int		line_count;
}	t_parser;

/*
** ============================================================================
** MLX
** The connection to the window/X server, plus the frame buffer that gets
** redrawn every tick before being pushed to the window.
** ============================================================================
*/
typedef struct s_mlx
{
	void	*mlx_ptr;
	void	*win_ptr;
	t_img	frame;
}	t_mlx;

/*
** ============================================================================
** CUB
** The single source of truth for the running game.
** One instance lives on the stack in main(). Its address is the ONE void*
** passed through every mlx hook (key, loop, close...); each hook casts it
** back to (t_cub *) and reads/writes through it. Nothing lives in a
** global variable.
** ============================================================================
*/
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

void	init_ray(t_ray *ray, t_player *player, int x);
void	init_dda(t_ray *ray, t_player *player);
int		is_wall(t_map *map, int x, int y);
void	perform_dda(t_ray *ray, t_map *map);

#endif