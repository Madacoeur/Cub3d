NAME        = cub3D
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -std=gnu17

# Chemins et flags pour ta minilibx locale
MLX_DIR     = ./minilibx-linux
MLX_LIB     = $(MLX_DIR)/libmlx_Linux.a
MLX_FLAGS   = -L$(MLX_DIR) -lmlx_Linux -lXext -lX11 -lm
MLX_INC     = -I $(MLX_DIR)

# libft de la binome (ft_bzero, ft_strlen, ft_strdup...)
LIBFT_DIR   = ./libft
LIBFT       = $(LIBFT_DIR)/libft.a
LIBFT_INC   = -I $(LIBFT_DIR)

# get_next_line de la binome (lecture du .cub ligne par ligne)
GNL_DIR     = ./get_next_line
GNL_INC     = -I $(GNL_DIR)

HEADER      = cub3d.h
SRCS        = main.c \
              free_game.c \
              draw.c \
              render.c \
              player.c \
              raycast.c \
              textures.c \
              keys.c \
              move.c \
              errors_check.c \
              floodfill.c \
              floodfill_utils.c \
              free.c \
              map_texture.c \
              map_texture_utils.c \
              parse_rgb.c \
              textures_colors.c \
              $(GNL_DIR)/get_next_line.c \
              $(GNL_DIR)/get_next_line_utils.c
OBJS        = $(SRCS:.c=.o)

all: $(NAME)

# Compile les .c en .o en incluant le bon chemin pour mlx.h, libft.h
# et get_next_line.h
# (recompile aussi si cub3d.h change)
%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) $(MLX_INC) $(LIBFT_INC) $(GNL_INC) -c $< -o $@

# Appelle toujours le Makefile de la libft (exige par le sujet) :
# si rien n'a change, libft.a garde sa date et cub3D n'est pas relinke
$(LIBFT): FORCE
	make -C $(LIBFT_DIR)

FORCE:

# Compile la minilibx seulement si l'archive n'existe pas encore
$(MLX_LIB):
	make -C $(MLX_DIR) CC="cc -std=gnu17"

# Lie l'executable seulement si un .o ou la minilibx a change (pas de relink)
$(NAME): $(MLX_LIB) $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_FLAGS) -o $(NAME)

bonus: all

clean:
	rm -f $(OBJS)
	-make -C $(MLX_DIR) clean
	-make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	-make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all bonus clean fclean re FORCE
