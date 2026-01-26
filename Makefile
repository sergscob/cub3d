# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/22 12:35:08 by dgibrat           #+#    #+#              #
#    Updated: 2026/01/22 14:12:11 by dgibrat          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3d

HEADERS = include/cub3d.h

CC = cc

FLAGS = -Wall -Wextra -Werror -g

SRCPATH = src

SRCFILE = main.c 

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