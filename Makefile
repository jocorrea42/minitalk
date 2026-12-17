# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jocorrea <jocorrea@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/05/05 10:23:35 by jocorrea          #+#    #+#              #
#    Updated: 2023/08/08 11:57:23 by jocorrea         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME = server
CLIENT = client
BONUS_SERVER = server_bonus
BONUS_CLIENT = client_bonus

CC = cc
CFLAGS = -Wall -Wextra -Werror
LIBFT = ./libft/libft.a
RM = rm -f

all: $(NAME) $(CLIENT)

$(LIBFT):
	@make -C ./libft

$(NAME): server.c minitalk.h $(LIBFT)
	$(CC) $(CFLAGS) server.c -o $(NAME) $(LIBFT)

$(CLIENT): client.c minitalk.h $(LIBFT)
	$(CC) $(CFLAGS) client.c -o $(CLIENT) $(LIBFT)

bonus: $(BONUS_SERVER) $(BONUS_CLIENT)

$(BONUS_SERVER): server_bonus.c minitalk.h $(LIBFT)
	$(CC) $(CFLAGS) server_bonus.c -o $(BONUS_SERVER) $(LIBFT)

$(BONUS_CLIENT): client_bonus.c minitalk.h $(LIBFT)
	$(CC) $(CFLAGS) client_bonus.c -o $(BONUS_CLIENT) $(LIBFT)

clean:
	@make clean -C ./libft

fclean: clean
	@make fclean -C ./libft
	$(RM) $(NAME) $(CLIENT) $(BONUS_SERVER) $(BONUS_CLIENT)

re: fclean all

.PHONY: all bonus clean fclean re
