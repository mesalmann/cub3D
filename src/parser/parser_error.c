/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mesalman <mesalman@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:00:00 by mesalman          #+#    #+#             */
/*   Updated: 2026/10/17 20:59:34 by mesalman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "cub3d.h"
#include <errno.h>
#include <string.h>

int	parser_error(const char *message)
{
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd((char *)message, 2);
	ft_putstr_fd("\n", 2);
	return (-1);
}

int	parser_errno_error(const char *subject)
{
	char	*detail;

	detail = strerror(errno);
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd((char *)subject, 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd(detail, 2);
	ft_putstr_fd("\n", 2);
	return (-1);
}
