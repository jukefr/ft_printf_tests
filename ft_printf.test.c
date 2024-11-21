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
#include <stdlib.h>
#include <unistd.h>

#define SIZE 2048

void	setUp(void)
{
}

void	tearDown(void)
{
}

void	reset(void)
{
}

int	stdout_redirect_start(int *pipe_fds)
{
	int	original;

	if (pipe(pipe_fds) == -1)
	{
		printf("Something whent terribly wrong, pipe creation failed");
		exit(EXIT_FAILURE);
	}
	original = dup(STDOUT_FILENO);
	if (original == -1)
	{
		printf("Something whent terribly wrong, duping stdout failed");
		exit(EXIT_FAILURE);
	}
	if (dup2(pipe_fds[1], STDOUT_FILENO) == -1)
	{
		printf("Something whent terribly wrong, dup2ing redirect failed");
		exit(EXIT_FAILURE);
	}
	close(pipe_fds[1]);
	return (original);
}

void	stdout_redirect_end(int original, int *pipe_fds, char *buf)
{
	ssize_t	bytes_read;

	bytes_read = read(pipe_fds[0], buf, SIZE - 1);
	if (bytes_read == -1)
	{
		printf("Something whent terribly wrong, reading failed");
		exit(EXIT_FAILURE);
	}
	buf[bytes_read] = 0;
	close(pipe_fds[0]);
	if (dup2(original, STDOUT_FILENO) == -1)
	{
		printf("Something whent terribly wrong, dup2ing restore failed");
		exit(EXIT_FAILURE);
	}
	close(original);
}

void	test_with_character(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;

	testing_string = "character: '%c'\n";
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, 'a');
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, 'a');
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_character_zero(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;

	actual = ft_printf("character: '%c'\n", 0);
	expected = printf("character: '%c'\n", 0);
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

void	test_with_string_null(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("string: '%s'\n", (char *)0);
	expected = printf("string: '%s'\n", (char *)0);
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

void	test_with_pointer_null(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("pointer: '%p'\n", (void *)0);
	expected = printf("pointer: '%p'\n", (void *)0);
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

void	test_with_lower_hexadecimal_zero(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("lower hexadecimal: '%x'\n", 0);
	expected = printf("lower hexadecimal: '%x'\n", 0);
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

void	test_with_upper_hexadecimal_zero(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("upper hexadecimal: '%X'\n", 0);
	expected = printf("upper hexadecimal: '%X'\n", 0);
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

void	test_with_mix(void)
{
	int	actual;
	int	expected;

	actual = ft_printf("");
	expected = printf("");
	TEST_ASSERT_EQUAL_INT(expected, actual);
}

int	main(void)
{
	UNITY_BEGIN();
	RUN_TEST(test_with_character);
	RUN_TEST(test_with_character_zero);
	RUN_TEST(test_with_string);
	RUN_TEST(test_with_string_null);
	RUN_TEST(test_with_pointer);
	RUN_TEST(test_with_pointer_null);
	RUN_TEST(test_with_decimal);
	RUN_TEST(test_with_integer);
	RUN_TEST(test_with_unsigned_decimal);
	RUN_TEST(test_with_lower_hexadecimal);
	RUN_TEST(test_with_lower_hexadecimal_zero);
	RUN_TEST(test_with_upper_hexadecimal);
	RUN_TEST(test_with_upper_hexadecimal_zero);
	RUN_TEST(test_with_percent_sign);
	return (UNITY_END());
}
