# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: radahman <radahman@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/06 18:22:59 by radahman          #+#    #+#              #
#    Updated: 2025/09/16 14:08:53 by radahman         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo

CC = gcc 
CFLAGS = -Wall -Wextra -Werror -pthread -g -I.

# Source and object files
SRC = src/init_data.c \
      src/init_philos.c \
      src/utils.c \
      src/cleanup.c \
      src/routine.c \
	  src/action.c \
	  src/monitor.c \
	  src/error.c \
      src/main.c
OBJ = $(patsubst %.c,build/%.o,$(SRC))

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

# Compile .c into build/%.o preserving directory structure
build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build

fclean: clean
	rm -f $(NAME)

re: fclean all
