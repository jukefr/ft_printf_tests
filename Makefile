SRCS := \
	ft_printf.test.c

all: libftprintf_make $(SRCS)

unity: unity.c unity.h unity_internals.h
	@cc -Wall -Wextra -Werror -c -o unity.o unity.c -D UNITY_OUTPUT_COLOR

%.test.c: unity
	cc -w $@ unity.o -g3 -L.. -lftprintf -o $(@:.test.c=).out
	./$(@:.test.c=.out)
	rm -f $(@:.test.c=.out)

libftprintf_make:
	@make -C ../

clean:
	@rm -f unity.o
	@make -C ../ clean

fclean: clean
	@make -C ../ fclean

re: fclean all

.PHONY: all unity clean fclean re libftprintf_make
