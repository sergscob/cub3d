# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/03 16:57:37 by dgibrat           #+#    #+#              #
#    Updated: 2026/01/21 11:51:15 by dgibrat          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc

CFLAGS = -Wall -Wextra -Werror

NAME = libft.a

SRCPATH = src

SRCFILE = ft_isalpha.c ft_isdigit.c ft_bzero.c ft_isalnum.c ft_isascii.c ft_isprint.c ft_memcpy.c\
ft_memset.c ft_strlen.c ft_memmove.c ft_strlcpy.c ft_strlcat.c ft_toupper.c ft_tolower.c ft_strchr.c\
ft_strrchr.c ft_strncmp.c ft_memchr.c ft_memcmp.c ft_strnstr.c ft_atoi.c ft_strdup.c ft_calloc.c \
ft_substr.c ft_strjoin.c ft_strtrim.c ft_split.c ft_itoa.c ft_strmapi.c ft_striteri.c ft_putchar_fd.c\
ft_putstr_fd.c ft_putendl_fd.c ft_putnbr_fd.c ft_lstnew.c ft_lstadd_front.c ft_lstsize.c ft_malloc.c\
ft_lstlast.c ft_lstadd_back.c ft_lstdelone.c ft_lstclear.c ft_lstiter.c ft_lstmap.c get_next_line.c\
ft_printf.c ft_itoa_base.c ft_strdup_null.c ft_absf.c ft_min.c ft_max.c ft_swap.c ft_isspace.c\
ft_isnumber.c ft_isint.c ft_free_tab.c ft_malloc_utils.c ft_realloc.c ft_atof.c ft_abs.c\
prev_circular.c next_circular.c init_circular.c issorted_circular.c ft_strjoin_free.c ft_strtrim_free.c\
normalization.c ft_tab_len.c ft_cpy_tab.c ft_tab_to_lst.c ft_lst_to_tab.c ft_strn_alpha_cmp.c\
ft_str_to_lowercase.c ft_substr_free.c ft_ltoa.c ft_islong.c

SRC = $(addprefix $(SRCPATH)/, $(SRCFILE))

OBJPATH = obj

OBJFILE = $(SRCFILE:.c=.o)

OBJ = $(addprefix $(OBJPATH)/, $(OBJFILE))

all: $(OBJPATH) $(NAME)

$(NAME): $(OBJ)
	ar rcs $(NAME) $(OBJ)

$(OBJPATH):
	mkdir $(OBJPATH)

$(OBJPATH)/%.o : $(SRCPATH)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)
	rm -rf $(OBJPATH)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all bonus fclean clean re