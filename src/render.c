#include "../inc/cub3d.h"

# define KEY_ESC 53

static void	render_column(t_cub *cub, int x)
{
	t_ray	ray;
	int		color;

	init_ray(&ray, &cub->player, x);
	init_dda(&ray, &cub->player);
	perform_dda(&ray, &cub->map);
	calc_wall_dist(&ray, &cub->player);
	color = 0xFFFFFF;
	if (ray.hit_side == 1)
		color = 0xAAAAAA;
	draw_vertical_line(&cub->mlx.frame, x, &ray, color);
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

static int	handle_close(t_cub *cub)
{
	mlx_destroy_window(cub->mlx.mlx_ptr, cub->mlx.win_ptr);
	free_cub_data(cub);
	exit(0);
	return (0);
}

static int	handle_keypress(int keycode, t_cub *cub)
{
	if (keycode == KEY_ESC)
		return (handle_close(cub));
	return (0);
}

void	start_render(t_cub *cub)
{
	render_frame(cub);
	mlx_hook(cub->mlx.win_ptr, 2, 0, handle_keypress, cub);
	mlx_hook(cub->mlx.win_ptr, 17, 0, handle_close, cub);
	mlx_loop(cub->mlx.mlx_ptr);
}
