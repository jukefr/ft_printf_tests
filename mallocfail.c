/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mallocfail.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 05:07:29 by kjullien          #+#    #+#             */
/*   Updated: 2024/11/15 15:48:36 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <dlfcn.h>
#include <stdlib.h>

static int	malloc_fail = 0;
static int	malloc_fail_count = 0;
static int	malloc_fail_current_count = 0;

void	enable_malloc_fail(void)
{
	malloc_fail = 1;
}

void	count_malloc_fail(size_t count)
{
	malloc_fail_count = count;
	malloc_fail_current_count = 0;
}

void	disable_malloc_fail(void)
{
	malloc_fail = 0;
	malloc_fail_count = 0;
	malloc_fail_current_count = 0;
}

void	*malloc(size_t size)
{
	static void *(*real_malloc)(size_t) = NULL;

	if (!real_malloc)
	{
		real_malloc = (void *(*)(size_t))dlsym(RTLD_NEXT, "malloc");
		if (!real_malloc)
			exit(1);
	}
	if (malloc_fail)
		return (NULL);
	if (malloc_fail_count > 0)
	{
		malloc_fail_current_count++;
		if (malloc_fail_current_count > malloc_fail_count)
			return (NULL);
	}
	return (real_malloc(size));
}