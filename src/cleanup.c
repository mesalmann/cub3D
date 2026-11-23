/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 14:50:01 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "platform.h"
#include "executor.h"

static void	image_destroy(void *mlx_ptr, t_img *img)
{
	if (img->img_ptr == NULL)
		return ;
	mlx_destroy_image(mlx_ptr, img->img_ptr);
	img->img_ptr = NULL;
	img->addr = NULL;
}

/*
** cub_init'in karşılığı: init_cub sonrası her çıkış buradan geçer.
** Kaynaklar oluşturulma sırasının tersine bırakılır ve her pointer
** NULL'a çekilir; böylece yarım kalmış başlatmada ve tekrar
** çağrıldığında yalnızca hâlâ sahip olunan kaynaklar bırakılır.
*/
void	cub_destroy(t_cub *cub)
{
	int	direction;

	if (cub->mlx.mlx_ptr != NULL)
	{
		direction = 0;
		while (direction < TEXTURE_COUNT)
		{
			image_destroy(cub->mlx.mlx_ptr, &cub->textures.wall[direction]);
			direction++;
		}
		image_destroy(cub->mlx.mlx_ptr, &cub->mlx.frame);
		if (cub->mlx.win_ptr != NULL)
			mlx_destroy_window(cub->mlx.mlx_ptr, cub->mlx.win_ptr);
		cub->mlx.win_ptr = NULL;
		release_display(cub->mlx.mlx_ptr);
		cub->mlx.mlx_ptr = NULL;
	}
	free_cub_data(cub);
}

int	handle_close(t_cub *cub)
{
	cub_destroy(cub);
	exit(0);
	return (0);
}
