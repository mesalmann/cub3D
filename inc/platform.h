/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   platform.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 13:32:55 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLATFORM_H
# define PLATFORM_H

/* X11 event kodları; mask'lar Linux için zorunlu, mms yok sayar */
# define EV_KEY_PRESS		2
# define EV_KEY_RELEASE		3
# define EV_EXPOSE			12
# define EV_DESTROY			17
# define MASK_KEY_PRESS		1		/* 1L << 0  KeyPressMask */
# define MASK_KEY_RELEASE	2		/* 1L << 1  KeyReleaseMask */
# define MASK_EXPOSE		32768	/* 1L << 15 ExposureMask */
# define MASK_DESTROY		131072	/* 1L << 17 StructureNotifyMask */

# ifdef __APPLE__
#  define KEY_ESC	53
#  define KEY_W		13
#  define KEY_A		0
#  define KEY_S		1
#  define KEY_D		2
#  define KEY_LEFT	123
#  define KEY_RIGHT	124
# else
#  define KEY_ESC	65307
#  define KEY_W		119
#  define KEY_A		97
#  define KEY_S		115
#  define KEY_D		100
#  define KEY_LEFT	65361
#  define KEY_RIGHT	65363
# endif

void	release_display(void *mlx_ptr);

#endif
