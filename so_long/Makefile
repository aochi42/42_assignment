NAME = so_long
CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude -Iminilibx-linux

MLX_DIR = minilibx-linux
MLX_LIB = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

SRC = src/main.c \
	src/utils_mem.c \
	src/utils_str.c \
	src/utils_io.c \
	src/error.c \
	src/cleanup.c \
	src/map_read.c \
	src/map_validate.c \
	src/map_path.c \
	src/init.c \
	src/render.c \
	src/input.c \
	src/move.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(MLX_DIR)/libmlx.a:
	$(MAKE) -C $(MLX_DIR)

$(NAME): $(MLX_DIR)/libmlx.a $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(MLX_LIB) -o $(NAME)

clean:
	$(MAKE) -C $(MLX_DIR) clean
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
