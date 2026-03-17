# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ugbrouar <ugbrouar@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/02/10 14:40:38 by ugbrouar          #+#    #+#              #
#    Updated: 2026/03/10 13:29:09 by ugbrouar         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = ircserv
NAME_BONUS = ircserv_bonus

CC = c++
CFLAGS = -Wall -Werror -Wextra -g -std=c++98
INCLUD = -I./include
INCLUD_BONUS = -I./include_bonus

SRC =	\
		main.cpp \
		server.cpp \
		client.cpp \
		cmd_client.cpp \
		cmd_channel.cpp \
		cmd_channel_utils.cpp \
		channel.cpp \

SRC_BONUS = \
		main_bonus.cpp \
		server_bonus.cpp \
		client_bonus.cpp \
		cmd_client_bonus.cpp \
		cmd_channel_bonus.cpp \
		cmd_channel_utils_bonus.cpp \
		channel_bonus.cpp \

SRCS = $(addprefix src/, $(SRC))
SRCS_BONUS = $(addprefix src_bonus/, $(SRC_BONUS))

DIR_OBJ = obj/
DIR_OBJ_BONUS = obj_bonus/

OBJ = $(addprefix $(DIR_OBJ), $(SRC:%.cpp=%.o))
OBJ_BONUS = $(addprefix $(DIR_OBJ_BONUS), $(SRC_BONUS:%.cpp=%.o))

$(DIR_OBJ)%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
$(DIR_OBJ_BONUS)%.o: src_bonus/%.cpp
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)
bonus: $(NAME_BONUS)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(INCLUD) -o $(NAME)
$(NAME_BONUS): $(OBJ_BONUS)
	$(CC) $(CFLAGS) $(OBJ_BONUS) $(INCLUD_BONUS) -o $(NAME_BONUS)

clean:
		rm -rf $(DIR_OBJ)
		rm -rf $(DIR_OBJ_BONUS)
fclean:	clean
		rm -rf $(NAME)
		rm -rf $(NAME_BONUS)
re:		fclean all

.PHONY: all clean fclean re bonus
