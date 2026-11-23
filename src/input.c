/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 14:57:59 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "platform.h"
#include "executor.h"

static int	*key_flag(t_keys *keys, int keycode)
{
	if (keycode == KEY_W)
		return (&keys->move_forward);
	if (keycode == KEY_S)
		return (&keys->move_backward);
	if (keycode == KEY_A)
		return (&keys->move_left);
	if (keycode == KEY_D)
		return (&keys->move_right);
	if (keycode == KEY_LEFT)
		return (&keys->turn_left);
	if (keycode == KEY_RIGHT)
		return (&keys->turn_right);
	return (NULL);
}

int	handle_key_press(int keycode, t_cub *cub)
{
	int	*flag;

	if (keycode == KEY_ESC)
		return (handle_close(cub));
	flag = key_flag(&cub->keys, keycode);
	if (flag != NULL)
		*flag = 1;
	return (0);
}

int	handle_key_release(int keycode, t_cub *cub)
{
	int	*flag;

	flag = key_flag(&cub->keys, keycode);
	if (flag != NULL)
		*flag = 0;
	return (0);
}
