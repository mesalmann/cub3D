NAME = cub3D

CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Iinc -Ilibft

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_FILES = $(filter-out $(wildcard $(LIBFT_DIR)/ft_lst*.c), \
	$(wildcard $(LIBFT_DIR)/*.c)) $(LIBFT_DIR)/libft.h $(LIBFT_DIR)/Makefile

SRCS = src/main.c \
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

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT): $(LIBFT_FILES)
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c inc/cub3d.h libft/libft.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean:
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(OBJS)
	rm -f $(NAME)

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus
