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
