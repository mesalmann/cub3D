#include "../inc/cub3d.h"

int cub_init(t_cub *cub)
{
	//mlx bağlantısı ve pencere oluşturur
    if (mlx_sys_init(cub))
        return (1);
	//image bufferı oluşturuyor
    if (image_init(cub))
        return (1);
    return (0);
}

int mlx_sys_init(t_cub *cub)
{
	//mlx_init -> mlx i kullanabilmem için gerekli grafik ortamını hazırlar 
	//ve bu ortamı temsil eden pointerı döndürür.
	//döndürdüğü pointer ı mlx_ptr de saklıyorum
    cub->mlx.mlx_ptr = mlx_init();
    if(cub->mlx.mlx_ptr == NULL)
    {
        printf("Error\nMiniLibX initialization failed\n");
		return (1);
    }
	// girilen parametrelerde, mlx_ptr in işaret ettiği ortamda bir pencere oluşturur.
    cub->mlx.win_ptr = mlx_new_window(
        cub->mlx.mlx_ptr,
        WIN_WIDTH,
        WIN_HEIGHT,
        WIN_TITLE);
    if(cub->mlx.win_ptr == NULL)
    {
        printf("Error\nWindow creation failed\n");
		return (1);
    }
    return(0);
}

int	image_init(t_cub *cub)
{
	t_img	*frame;

    //frame yapısınınn bilgileri girilir.
	frame = &cub->mlx.frame;
	frame->width = WIN_WIDTH;
	frame->height = WIN_HEIGHT;
    //mlx bellekte boş bir image oluşturur.
	frame->img_ptr = mlx_new_image(
			cub->mlx.mlx_ptr,
			frame->width,
			frame->height);
	if (frame->img_ptr == NULL)
	{
		printf("Error\nImage creation failed\n");
		return (1);
	}

    //img_ptr ve addr farkı nedir?
    //img_ptr = bellekte oluşturulan boş image bufferının pointerıdır.
    //addr = bu image bufferını bir ızgara düşünürsek 0,0 pixelinin adresidir. Yani bu adresten başlayarak image bufferına pixel bilgileri yazılır.
	frame->addr = mlx_get_data_addr(
			frame->img_ptr,
			&frame->bpp,
			&frame->line_len,
			&frame->endian);
	if (frame->addr == NULL)
	{
		printf("Error\nImage buffer access failed\n");
		mlx_destroy_image(cub->mlx.mlx_ptr, frame->img_ptr);
		frame->img_ptr = NULL;
		return (1);
	}
	return (0);
}