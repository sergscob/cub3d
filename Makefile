# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/22 12:35:08 by dgibrat           #+#    #+#              #
#    Updated: 2026/03/29 18:06:31 by dgibrat          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3d

HEADERS = include/cub3d.h include/game.h include/hook.h include/map.h \
		include/parser.h include/player.h include/rendering.h

CC = cc

FLAGS = -Wall -Wextra -Werror

SRCPATH = src

SRCFILE = main.c \
game/fps.c game/gaming_loop.c game/init.c game/close_game.c game/door.c \
game/monster.c game/trig_utils.c game/rand.c game/init_mlx.c game/monster_utils.c\
hook/key_hook.c map/map.c \
player/player.c player/move_player.c player/move_vision.c \
rendering/rendering.c rendering/rendering_utils.c rendering/minimap.c rendering/animation.c \
parser/parse_map.c parser/parse_utils.c parser/parser.c parser/validate.c \
rendering/texture.c rendering/load_textures.c rendering/player_view.c rendering/raycast.c rendering/monster_draw.c

SRC = $(addprefix $(SRCPATH)/, $(SRCFILE))

OBJPATH = obj

OBJFILE = $(SRCFILE:.c=.o)

OBJ = $(addprefix $(OBJPATH)/, $(OBJFILE))

LIBFTPATH = libft

LIBFT = $(addprefix $(LIBFTPATH)/, libft.a)

LIBXPATH = minilibx-linux

LIBX = $(addprefix $(LIBXPATH)/, libmlx_Linux.a)

all: $(LIBFT) $(LIBX) $(NAME)

$(NAME): $(OBJPATH) $(LIBFT) $(LIBX) $(OBJ) $(HEADERS)
	$(CC) $(FLAGS) $(OBJ) -o $(NAME) -L$(LIBFTPATH) -I$(LIBFTPATH)/include -lft -lm -L$(LIBXPATH) -lmlx -L/usr/lib -lXext -lX11

$(LIBX):
	$(MAKE) -C $(LIBXPATH)

$(LIBFT):
	$(MAKE) -C $(LIBFTPATH)

$(OBJPATH):
	mkdir $(OBJPATH)
	mkdir $(OBJPATH)/game
	mkdir $(OBJPATH)/hook
	mkdir $(OBJPATH)/map
	mkdir $(OBJPATH)/parser
	mkdir $(OBJPATH)/player
	mkdir $(OBJPATH)/rendering

$(OBJPATH)/%.o: $(SRCPATH)/%.c $(HEADERS)
	$(CC) $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)
	rm -rf $(OBJPATH)
	$(MAKE) -C $(LIBXPATH) clean
	$(MAKE) -C $(LIBFTPATH) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFTPATH) fclean

re: fclean all

run: re
	./$(NAME)
	
.PHONY: all clean fclean run re