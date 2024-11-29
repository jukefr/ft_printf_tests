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
		printf("Something went terribly wrong, pipe creation failed");
		exit(EXIT_FAILURE);
	}
	original = dup(STDOUT_FILENO);
	if (original == -1)
	{
		printf("Something went terribly wrong, duping stdout failed");
		exit(EXIT_FAILURE);
	}
	if (dup2(pipe_fds[1], STDOUT_FILENO) == -1)
	{
		printf("Something went terribly wrong, dup2ing redirect failed");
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
		printf("Something went terribly wrong, reading failed");
		exit(EXIT_FAILURE);
	}
	buf[bytes_read] = 0;
	close(pipe_fds[0]);
	if (dup2(original, STDOUT_FILENO) == -1)
	{
		printf("Something went terribly wrong, dup2ing restore failed");
		exit(EXIT_FAILURE);
	}
	close(original);
}

void	test_with_zero(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	char	testing_value;

	testing_string = 0;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_null(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	char	testing_value;

	testing_string = NULL;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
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
	char	testing_value;

	testing_string = "character: '%c'\n";
	testing_value = 'a';
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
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
	char	testing_value;

	testing_string = "character: '%c'\n";
	testing_value = 0;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_string(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	char	*testing_value;

	testing_string = "string: '%s'\n";
	testing_value = "hello world";
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_string_null(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	char	*testing_value;

	testing_string = "string: '%s'\n";
	testing_value = (char *)0;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_pointer(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	char	*testing_value;

	testing_string = "pointer: '%p'\n";
	testing_value = "hello world";
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_pointer_null(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	void	*testing_value;

	testing_string = "pointer: '%p'\n";
	testing_value = NULL;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_decimal(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	int		testing_value;

	testing_string = "decimal: '%d'\n";
	testing_value = -1312;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_integer(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	int		testing_value;

	testing_string = "integer: '%i'\n";
	testing_value = -1312;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_unsigned_decimal(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	int		testing_value;

	testing_string = "unsigned decimal: '%u'\n";
	testing_value = -1312;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_lower_hexadecimal(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	int		testing_value;

	testing_string = "lower hexadecimal: '%x'\n";
	testing_value = -1312;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_lower_hexadecimal_zero(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	int		testing_value;

	testing_string = "lower hexadecimal: '%x'\n";
	testing_value = 0;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_upper_hexadecimal(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	int		testing_value;

	testing_string = "upper hexadecimal: '%X'\n";
	testing_value = -1312;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_upper_hexadecimal_zero(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	int		testing_value;

	testing_string = "upper hexadecimal: '%X'\n";
	testing_value = 0;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_percent_sign(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	int		testing_value;

	testing_string = "percent sign: '%%'\n";
	testing_value = 0;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
}

void	test_with_mix(void)
{
	int		actual;
	int		expected;
	char	actual_output[SIZE] = {0};
	char	expected_output[SIZE] = {0};
	int		original;
	int		pipe_fds[2];
	char	*testing_string;
	char	testing_value_char;
	char	*testing_value_string;
	int		testing_value_number;

	testing_string = "char: '%c' string: '%s' pointer: '%p' decimal: '%d' integer: '%i' unsigned decimal: '%u' lower hex: '%x' upper hex: '%X' percent sign: '%%'\n";
	testing_value_char = 'a';
	testing_value_string = "hello world";
	testing_value_number = -1312;
	original = stdout_redirect_start(pipe_fds);
	actual = ft_printf(testing_string, testing_value_char, testing_value_string,
			testing_value_string, testing_value_number, testing_value_number,
			testing_value_number, testing_value_number, testing_value_number);
	stdout_redirect_end(original, pipe_fds, actual_output);
	expected = sprintf(expected_output, testing_string, testing_value_char,
			testing_value_string, testing_value_string, testing_value_number,
			testing_value_number, testing_value_number, testing_value_number,
			testing_value_number);
	TEST_ASSERT_EQUAL_INT(expected, actual);
	TEST_ASSERT_EQUAL_STRING(expected_output, actual_output);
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
	RUN_TEST(test_with_mix);

	// These aren't really tested by the moulinette
	// RUN_TEST(test_with_zero);
	// RUN_TEST(test_with_null);
	return (UNITY_END());
}
