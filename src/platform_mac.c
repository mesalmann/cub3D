/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   platform_mac.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 14:50:03 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "platform.h"

/*
** minilibx_mms display'i kapatacak bir API sunmuyor ve mlx_ptr C'nin
** malloc'u ile ayrılmadığı için free edilmemeli; bu yüzden gövde boş.
*/
void	release_display(void *mlx_ptr)
{
	(void)mlx_ptr;
}
