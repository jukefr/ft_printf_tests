/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.test.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 02:45:56 by kjullien          #+#    #+#             */
/*   Updated: 2024/11/19 02:45:56 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

void	test_with_character(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("character: '%c'\n", 'a');
	expected = printf("character: '%c'\n", 'a');
	TEST_ASSERT_EQUAL_INT(expected, actual);
}

void	test_with_string(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("string: '%s'\n", "hello world");
	expected = printf("string: '%s'\n", "hello world");
	TEST_ASSERT_EQUAL_INT(expected, actual);
}

void	test_with_pointer(void)
{
	const char	*str = "hello world";
	int			actual;
	int			expected;

	actual = ft_printf("pointer: '%p'\n", str);
	expected = printf("pointer: '%p'\n", str);
	TEST_ASSERT_EQUAL_INT(expected, actual);
}

void	test_with_decimal(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("decimal: '%d'\n", -1312);
	expected = printf("decimal: '%d'\n", -1312);
	TEST_ASSERT_EQUAL_INT(expected, actual);
}

void	test_with_integer(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("integer: '%i'\n", -1312);
	expected = printf("integer: '%i'\n", -1312);
	TEST_ASSERT_EQUAL_INT(expected, actual);
}

void	test_with_unsigned_decimal(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("unsigned decimal: '%u'\n", -1312);
	expected = printf("unsigned decimal: '%u'\n", -1312);
	TEST_ASSERT_EQUAL_INT(expected, actual);
}

void	test_with_lower_hexadecimal(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("lower hexadecimal: '%x'\n", -1312);
	expected = printf("lower hexadecimal: '%x'\n", -1312);
	TEST_ASSERT_EQUAL_INT(expected, actual);
}

void	test_with_upper_hexadecimal(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("upper hexadecimal: '%X'\n", -1312);
	expected = printf("upper hexadecimal: '%X'\n", -1312);
	TEST_ASSERT_EQUAL_INT(expected, actual);
}

void	test_with_percent_sign(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("percent sign: '%%'\n");
	expected = printf("percent sign: '%%'\n");
	TEST_ASSERT_EQUAL_INT(expected, actual);
}

int	main(void)
{
	UNITY_BEGIN();
	RUN_TEST(test_with_character);
	RUN_TEST(test_with_string);
	RUN_TEST(test_with_pointer);
	RUN_TEST(test_with_decimal);
	RUN_TEST(test_with_integer);
	RUN_TEST(test_with_unsigned_decimal);
	RUN_TEST(test_with_lower_hexadecimal);
	RUN_TEST(test_with_upper_hexadecimal);
	RUN_TEST(test_with_percent_sign);
	return (UNITY_END());
}
