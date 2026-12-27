# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: vkist-si <vkist-si@student.42sp.org.br>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2022/11/12 20:31:52 by tkomeno           #+#    #+#              #
#    Updated: 2022/12/13 00:03:28 by vkist-si         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
LIBFT_PATH = ./libraries/libft
LIBFT = $(LIBFT_PATH)/libft.a
CC = cc

# Linux uses the system GNU Readline development package;
# macOS can locate the Homebrew installation automatically.
READLINE_PREFIX ?= $(shell if [ "$$(uname -s)" = Darwin ]; then brew --prefix readline 2>/dev/null; fi)
CPPFLAGS += -I includes -I $(LIBFT_PATH)/includes
CFLAGS = -Wall -Wextra -Werror -MMD -MP
ifneq ($(strip $(READLINE_PREFIX)),)
CPPFLAGS += -I $(READLINE_PREFIX)/include
LDFLAGS += -L$(READLINE_PREFIX)/lib
endif
LDLIBS = $(LIBFT) -lreadline

FILES = main.c \
    environment/prepare_env_lst.c \
    environment/free_env_lst.c \
    environment/print_env_lst.c \
    environment/get_paths.c \
    environment/free_paths.c \
    environment/print_paths.c \
    environment/recreate_envp.c \
    environment/env_value.c \
    line_handling/read_line.c \
    commands/parse_words.c \
    commands/run_command.c \
    utils/join_three.c \
    linked_list/env_cdll_lstadd_back.c \
    linked_list/env_cdll_lstadd_first.c \
    linked_list/env_cdll_lstadd_front.c \
    linked_list/env_cdll_lstclear.c \
    linked_list/env_cdll_lstinit.c \
    linked_list/env_cdll_lstnew.c \
    linked_list/env_cdll_lstsize.c

SRCS = $(addprefix sources/,$(FILES))
OBJS = $(SRCS:.c=.o)
TEST_OBJS = $(filter-out sources/main.o,$(OBJS))

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

$(LIBFT): $(wildcard $(LIBFT_PATH)/sources/*.c $(LIBFT_PATH)/includes/*.h) $(LIBFT_PATH)/Makefile
	$(MAKE) -C $(LIBFT_PATH) --no-print-directory

test: $(NAME)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) tests/test_env.c $(TEST_OBJS) $(LDLIBS) -o tests/test_env
	./tests/test_env
	sh tests/test_shell.sh

clean:
	$(RM) $(OBJS) $(OBJS:.o=.d) tests/test_env tests/test_env.d
	$(MAKE) clean -C $(LIBFT_PATH) --no-print-directory

fclean: clean
	$(RM) $(NAME)
	$(MAKE) fclean -C $(LIBFT_PATH) --no-print-directory

re: fclean
	$(MAKE) all

-include $(OBJS:.o=.d)
.PHONY: all clean fclean re test
