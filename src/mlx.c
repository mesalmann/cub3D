/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/05 18:57:26 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** MLX bağlantısını ve pencereyi oluşturur, ardından image buffer'ını
** hazırlar.
*/
int	cub_init(t_cub *cub)
{
	if (mlx_sys_init(cub))
		return (1);
	if (image_init(cub))
		return (1);
	return (0);
}

/*
** mlx_init, MLX'i kullanabilmek için gerekli grafik ortamını hazırlar ve
** bu ortamı temsil eden pointer'ı döndürür; pointer mlx_ptr'de saklanır.
** mlx_new_window, verilen parametrelerle mlx_ptr'nin işaret ettiği
** ortamda bir pencere oluşturur.
*/
int	mlx_sys_init(t_cub *cub)
{
	cub->mlx.mlx_ptr = mlx_init();
	if (cub->mlx.mlx_ptr == NULL)
	{
		printf("Error\nMiniLibX initialization failed\n");
		return (1);
	}
	cub->mlx.win_ptr = mlx_new_window(cub->mlx.mlx_ptr, WIN_WIDTH,
			WIN_HEIGHT, WIN_TITLE);
	if (cub->mlx.win_ptr == NULL)
	{
		printf("Error\nWindow creation failed\n");
		return (1);
	}
	return (0);
}

/*
** Frame yapısının bilgileri girilir ve MLX bellekte boş bir image
** oluşturur.
** img_ptr ile addr farkı:
**   img_ptr: bellekte oluşturulan boş image buffer'ının pointer'ı.
**   addr: buffer bir ızgara olarak düşünülürse (0,0) pikselinin adresi;
**   piksel bilgileri bu adresten başlayarak buffer'a yazılır.
*/
int	image_init(t_cub *cub)
{
	t_img	*frame;

	frame = &cub->mlx.frame;
	frame->width = WIN_WIDTH;
	frame->height = WIN_HEIGHT;
	frame->img_ptr = mlx_new_image(cub->mlx.mlx_ptr, frame->width,
			frame->height);
	if (frame->img_ptr == NULL)
	{
		printf("Error\nImage creation failed\n");
		return (1);
	}
	frame->addr = mlx_get_data_addr(frame->img_ptr, &frame->bpp,
			&frame->line_len, &frame->endian);
	if (frame->addr == NULL)
	{
		printf("Error\nImage buffer access failed\n");
		mlx_destroy_image(cub->mlx.mlx_ptr, frame->img_ptr);
		frame->img_ptr = NULL;
		return (1);
	}
	return (0);
}
