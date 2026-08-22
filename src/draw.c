#include "../inc/cub3d.h"

void render_test(t_img *img, int color)
{
    int y;
    int x;

    y = 0;
    while (y < img->height)
    {
        x = 0;
        while (x < img->width)
        {
            put_pixel(img, x, y, color);
            x++;
        }
        y++;
    }
}

/*
** (x, y) pikselinin buffer içindeki byte konumunu bulup color'ı oraya yazar.
** offset = y * line_len (kaç satır aşağı) + x * (bpp / 8) (satır içinde kaç byte sağa)
** dst = addr + offset -> char* çünkü offset byte cinsinden, pointer 1 byte adımlarla ilerliyor
** unsigned int*'a cast: color 4 byte'lık tek blok, tek seferde yazabilmek için
*/

void put_pixel(t_img *img, int x, int y, int color)
{
    int offset;
    char *dst;

     if (x < 0 || x >= img->width || y < 0 || y >= img->height)
        return ;

    offset = (y * img->line_len) + (x * (img->bpp / 8));
    dst = img->addr + offset;
    *(unsigned int *)dst = color;
}

/*
** Bir sütun (x) için tavan/duvar/zemin renklerini
** draw_start ve draw_end aralığına göre yazar.
*/
void draw_vertical_line(t_img *img, int x, t_ray *ray, int color)
{
    int y;

    y = ray->draw_start;
    while (y <= ray->draw_end)
    {
        put_pixel(img, x, y, color);
        y++;
    }
}