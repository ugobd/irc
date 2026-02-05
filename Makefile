# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/02/10 14:40:38 by ugbrouar          #+#    #+#              #
#    Updated: 2026/02/05 14:44:20 by ugbrouar         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = ircserv

CC = c++
CFLAGS = -Wall -Werror -Wextra -g -std=c++98
INCLUD = -I./include

SRC =	main.cpp \
		server.cpp \
		client.cpp \

SRCS = $(addprefix src/, $(SRC))
DIR_OBJ = obj/

OBJ = $(addprefix $(DIR_OBJ), $(SRC:%.cpp=%.o))

$(DIR_OBJ)%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(INCLUD) -o $(NAME)

clean:
		rm -rf $(DIR_OBJ)
fclean:	clean
		rm -rf $(NAME)
re:		fclean all

.PHONY: all clean fclean re
