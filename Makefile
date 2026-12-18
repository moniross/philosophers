# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/04 11:39:29 by mofouzi           #+#    #+#              #
#    Updated: 2025/07/14 16:07:04 by mofouzi          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo
SRC_FILES = main.c ft_atoi.c ft_time.c init.c init_mutex.c create_threads.c \
	philo_routine.c monitor_routine.c eat.c ft_cleanup.c forks.c
OBJ_FILES = $(SRC_FILES:.c=.o)
FLAGS = -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(OBJ_FILES) $(SRC_FILES)
				cc $(FLAGS) $(OBJ_FILES) -o $(NAME)

%.o: %.c philo.h
	cc $(FLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_FILES)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: clean fclean re all
