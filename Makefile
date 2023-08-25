# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ppoti <marvin@42.fr>                       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/08/19 16:44:16 by ppoti             #+#    #+#              #
#    Updated: 2023/08/25 12:20:40 by ppoti            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = pipex

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra
# CFLAGS = -Wall -Wextra -fsanitize=address
# CFLAGS = -Werror -Wall -Wextra -fsanitize=address

# Command for removing files/directories
RM = rm -rf

# Source files
SRCS_DIR = src
SRCS = pipex.c prepare_pipex.c init_av.c utils_free.c  execution.c

# Bonus source files
SRCS_BONUS_DIR = src_bonus
SRCS_BONUS = pipex_bonus.c utils_bonus.c

# Directory for object files
BUILD_DIR = build

# Object files
OBJS = $(addprefix $(BUILD_DIR)/,$(SRCS:.c=.o))
OBJS_BONUS = $(addprefix $(BUILD_DIR)/,$(SRCS_BONUS:.c=.o))

# Dependency: libft library
LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

# Main target: Build the main pipex program
$(NAME): $(OBJS)
	make all -C $(LIBFT_DIR)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LIBFT)

# Rule to build object files from source files
$(BUILD_DIR)/%.o: $(SRCS_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Rule to build bonus object files from bonus source files
$(BUILD_DIR)/%.o: $(SRCS_BONUS_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Target to create the build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Target: Build all
all: $(NAME)

# Target: Clean and remove generated files
clean:
	$(RM) $(BUILD_DIR)
	make clean -C $(LIBFT_DIR)

# Target: Clean, remove generated files, and executable
fclean: clean
	$(RM) $(NAME)
	make fclean -C $(LIBFT_DIR)

# Target: Clean, rebuild all
re: fclean all

# Target: Build the bonus version of pipex
bonus: $(OBJS_BONUS)
	make all -C $(LIBFT_DIR)
	$(CC) $(CFLAGS) $(OBJS_BONUS) -o $(NAME) $(LIBFT)

val:
	valgrind --trace-children=yes --track-fds=all --leak-check=full --track-origins=yes ./pipex

