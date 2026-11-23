/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timing.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 15:07:46 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/time.h>
#include "executor.h"

/*
** Bir önceki çağrıdan bu yana geçen süreyi saniye olarak döndürür.
** Önceki zaman cub3d.h'ye alan eklenmeden tutulabilsin diye static.
** İlk çağrı 0 döner; duraklamalar (pencere sürükleme, küçültme) ani
** sıçrama yaratmasın diye sonuç MAX_FRAME_DELTA ile sınırlanır.
** gettimeofday monotonik olmadığından geri giden saat 0 sayılır.
*/
double	frame_delta(void)
{
	static double	last;
	struct timeval	now;
	double			current;
	double			delta;

	if (gettimeofday(&now, NULL) == -1)
		return (0.0);
	current = now.tv_sec + now.tv_usec / 1000000.0;
	delta = 0.0;
	if (last > 0.0)
		delta = current - last;
	last = current;
	if (delta < 0.0)
		delta = 0.0;
	if (delta > MAX_FRAME_DELTA)
		delta = MAX_FRAME_DELTA;
	return (delta);
}
