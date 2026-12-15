NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -I includes -I libft

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

SRCS		= srcs/main.c \
			  srcs/parsing/parse_numbers.c \
			  srcs/parsing/parse_args.c \
			  srcs/parsing/check_errors.c \
			  srcs/stack/stack_utils.c \
			  srcs/stack/index.c \
			  srcs/operations/op_swap.c \
			  srcs/operations/op_push.c \
			  srcs/operations/op_rotate.c \
			  srcs/operations/op_rrotate.c \
			  srcs/algo/sort_small.c \
			  srcs/algo/disorder.c \
			  srcs/bench/bench.c \
			  srcs/algo/dispatch.c \
			  srcs/algo/sort_simple.c \
			  srcs/algo/sort_medium.c \
			  srcs/algo/sort_complex.c \

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c includes/push_swap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
