#include "cub3d.h"
#include <errno.h>
#include <string.h>

static int	has_cub_extension(const char *path)
{
	size_t	length;

	length = ft_strlen(path);
	if (length < 4)
		return (0);
	return (ft_strncmp(path + length - 4, ".cub", 5) == 0);
}

static int	is_file_dir(const char *path)
{
	int	fd;

	fd = open(path, O_DIRECTORY);
	if (fd == -1)
		return (0);
	close(fd);
	return (1);
}

int	open_cub_fil(const char *arg)
{
	int	fd;
	int	error_number;

	if (arg == NULL || !has_cub_extension(arg))
		return (parser_error("Invalid file extension: expected .cub"));
	if (is_file_dir(arg))
		return (parser_error("Path is a directory"));
	fd = open(arg, O_RDONLY);
	if (fd == -1)
	{
		error_number = errno;
		printf("Error\n%s: %s\n", arg, strerror(error_number));
		return (-1);
	}
	return (fd);
}
