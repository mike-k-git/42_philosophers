MAKEFLAGS += --no-print-directory

CC     = cc
CFLAGS = -Wall -Wextra -Werror -MMD -MP 
NAME   = philo

SRC = main.c    \
			setup.c   \
			init.c    \
			mem.c     \
			print.c   \
			sim.c     \
			time.c    \
			philo.c   \
			ft_atoi.c \
			actions.c

OBJDIR = obj
OBJ    = $(SRC:%.c=$(OBJDIR)/%.o)
DEP    = $(OBJ:.o=.d)

LDFLAGS = -pthread

all: $(NAME)

$(NAME): $(OBJ)
	@echo "Linking $@"
	@$(CC) $(OBJ) $(LDFLAGS) -o $@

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
