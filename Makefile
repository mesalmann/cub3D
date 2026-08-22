NAME = cub3D

CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Iinc -Ilibft -Iminilibx_mms

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_FILES = $(filter-out $(wildcard $(LIBFT_DIR)/ft_lst*.c), \
	$(wildcard $(LIBFT_DIR)/*.c)) $(LIBFT_DIR)/libft.h $(LIBFT_DIR)/Makefile

MLX_DIR = minilibx_mms
MLX_LIB = $(MLX_DIR)/libmlx.dylib
LDFLAGS = -L$(MLX_DIR) -lmlx -lz -Wl,-rpath,@executable_path/$(MLX_DIR)

SRCS = src/main.c \
	src/mlx.c \
	src/draw.c \
	src/raycast.c \
	src/render.c \
	src/parser/map_line_utils.c \
	src/parser/map_validation_utils.c \
	src/parser/parse_colors.c \
	src/parser/parse_file.c \
	src/parser/parser.c \
	src/parser/parser_cleanup.c \
	src/parser/parser_color.c \
	src/parser/parser_init.c \
	src/parser/parser_map.c \
	src/parser/parser_texture.c \
	src/parser/read_lines.c \
	src/parser/transfer_to_cub.c \
	src/parser/validate_map.c \
	src/parser/validate_textures.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(MLX_LIB)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LDFLAGS) -o $(NAME)

$(LIBFT): $(LIBFT_FILES)
	$(MAKE) -C $(LIBFT_DIR)

$(MLX_LIB):
	$(MAKE) -C $(MLX_DIR)

%.o: %.c inc/cub3d.h libft/libft.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean:
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(MLX_DIR) clean
	rm -f $(OBJS)
	rm -f $(NAME)

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus
