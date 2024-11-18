#include "../libftprintf.h"
#include "unity.h"
#include "unity_internals.h"

void	setUp(void)
{
}

void	tearDown(void)
{
}

void	reset(void)
{
}

void	test(void)
{
	ft_printf("hello %c %s world\n", 'a', "big");
}

int	main(void)
{
	UNITY_BEGIN();
	RUN_TEST(test);
	return (UNITY_END());
}
