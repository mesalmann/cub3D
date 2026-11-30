NAME = cub3D

CC = cc
CFLAGS = -Wall -Wextra -Werror

UNAME_S := $(shell uname -s)

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_FILES = $(filter-out $(wildcard $(LIBFT_DIR)/ft_lst*.c), \
	$(wildcard $(LIBFT_DIR)/*.c)) $(LIBFT_DIR)/libft.h $(LIBFT_DIR)/Makefile

ifeq ($(UNAME_S),Darwin)
MLX_DIR = minilibx_mms
MLX_LIB = $(MLX_DIR)/libmlx.dylib
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lz -Wl,-rpath,@executable_path/$(MLX_DIR)
PLATFORM_SRC = src/platform_mac.c
else ifeq ($(UNAME_S),Linux)
MLX_DIR = minilibx-linux
MLX_LIB = $(MLX_DIR)/libmlx.a
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11
PLATFORM_SRC = src/platform_linux.c
else
$(error Unsupported OS: $(UNAME_S))
endif

ifeq ($(filter clean fclean,$(MAKECMDGOALS)),)
ifeq ($(wildcard $(MLX_DIR)/Makefile),)
$(error MiniLibX not found: $(MLX_DIR)/ is missing)
endif
endif

CPPFLAGS = -Iinc -I$(LIBFT_DIR) -I$(MLX_DIR)
LDFLAGS = $(MLX_FLAGS) -lm

SRCS = src/main.c \
	src/mlx.c \
	src/draw.c \
	src/raycast.c \
	src/render.c \
	src/cleanup.c \
	src/input.c \
	src/player.c \
	src/movement.c \
	src/collision.c \
	src/texture.c \
	src/wall.c \
	src/timing.c \
	$(PLATFORM_SRC) \
	src/parser/map_line_utils.c \
	src/parser/map_validation_utils.c \
	src/parser/parse_colors.c \
	src/parser/parse_file.c \
	src/parser/parser.c \
	src/parser/parser_cleanup.c \
	src/parser/parser_color.c \
	src/parser/parser_error.c \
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

%.o: %.c inc/cub3d.h inc/platform.h inc/executor.h libft/libft.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean:
	$(MAKE) -C $(LIBFT_DIR) fclean
	@if [ -f $(MLX_LIB) ]; then $(MAKE) -C $(MLX_DIR) clean; fi
	rm -f $(OBJS)
	rm -f $(NAME)

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus
