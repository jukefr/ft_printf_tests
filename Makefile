SRCS := \
	ft_printf.test.c

BONUS :=

all: libftprintf_make $(SRCS)

bonus: libftprintf_make_bonus $(BONUS)

unity: unity.c unity.h unity_internals.h
	@cc -Wall -Wextra -Werror -c -o unity.o unity.c -D UNITY_OUTPUT_COLOR

mallocfail: mallocfail.c mallocfail.h
	@cc -Wall -Wextra -Werror -fPIC -c -o mallocfail.o mallocfail.c

%.test.c: mallocfail unity
	@cc -Wall -Wextra -Werror $@ mallocfail.o unity.o -g3 -L. -lftprintf -o $(@:.test.c=).out
	@#valgrind -q --leak-check=full --exit-on-first-error=yes --error-exitcode=1 ./$(@:.test.c=.out)
	@./$(@:.test.c=.out)
	@rm -f $(@:.test.c=.out)
	@rm -f testing

%_bonus.test.c: mallocfail unity
	@cc -Wall -Wextra -Werror $@ mallocfail.o unity.o -g3 -L. -lftprintnf -o $(@:.test.c=).out
	@#valgrind -q --leak-check=full --exit-on-first-error=yes --error-exitcode=1 ./$(@:.test.c=.out)
	@./$(@:.test.c=.out)
	@rm -f $(@:.test.c=.out)

libftprintf_make:
	@make -C ../
	@make -C ../ clean
	@cp ../libftprintf.a .

libftprintf_make_bonus:
	@make -C ../ bonus
	@make -C ../ clean
	@cp ../libftprintf.a .

clean:
	@rm -f unity.o
	@rm -f mallocfail.o

fclean: clean
	@rm -f libftprintf.a

re: fclean all

.PHONY: all unity clean fclean re libftprintf_make libftprintf_make_bonus mallocfail
