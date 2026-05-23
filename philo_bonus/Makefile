MAKEFLAGS += --no-print-directory

CC     = cc
CFLAGS = -Wall -Wextra -Werror -MMD -MP
NAME   = philo_bonus

SRC = main.c       \
			setup.c      \
			init.c       \
			mem.c        \
			print.c      \
			time.c       \
			philo.c      \
			ft_atoi.c    \
			ft_itoa.c    \
			actions.c    \
			ft_strings.c

OBJDIR = obj
OBJ    = $(SRC:%.c=$(OBJDIR)/%.o)
DEP    = $(OBJ:.o=.d)

all: $(NAME)

$(NAME): $(OBJ)
	@echo "Linking $@"
	@$(CC) $(OBJ) -o $@

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) -c $(CFLAGS) $< -o $@

clean:
	@echo "Removing objects"
	@rm -rf $(OBJDIR)

fclean: clean
	@echo "Removing binary"
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

-include $(DEP)
