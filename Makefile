# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: srikuto <srikuto@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/08 18:00:49 by srikuto           #+#    #+#              #
#    Updated: 2025/09/08 18:00:50 by srikuto          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC      = cc
CFLAGS  = -Wall -Wextra -Werror

NAME_S  = server
NAME_C  = client

SRCS_S  = server.c utils.c
SRCS_C  = client.c utils.c

OBJS_S  = $(SRCS_S:.c=.o)
OBJS_C  = $(SRCS_C:.c=.o)

all: $(NAME_S) $(NAME_C)

$(NAME_S): $(OBJS_S)
	$(CC) $(CFLAGS) -o $@ $(OBJS_S)

$(NAME_C): $(OBJS_C)
	$(CC) $(CFLAGS) -o $@ $(OBJS_C)

clean:
	rm -f $(OBJS_S) $(OBJS_C)

fclean: clean
	rm -f $(NAME_S) $(NAME_C)

re: fclean all

.PHONY: all clean fclean re
