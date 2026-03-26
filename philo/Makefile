NAME := philo
SRCS := init.c\
		philo.c\
		thread.c\
		acting.c\
		utils.c
CFLAGS := cc -g -Wall -Wextra -Werror

OBJS := $(SRCS:%.c=%.o)

all : $(NAME)

%.o : %.c 
		@$(CFLAGS) -c $< -o $@

$(NAME): $(OBJS)
		@$(CFLAGS) -o $(NAME) $(OBJS) -lreadline

clean :
		@rm -f $(OBJS)

fclean : clean
		@rm -f $(NAME)

re : fclean all 

ac : all clean

.PHONY : all clean fclean re ac
