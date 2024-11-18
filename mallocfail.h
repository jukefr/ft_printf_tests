/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mallocfail.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 05:21:44 by kjullien          #+#    #+#             */
/*   Updated: 2024/11/15 15:34:25 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_MALLOCFAIL_H
# define LIBFT_MALLOCFAIL_H

# include <stddef.h>

void	enable_malloc_fail(void);
void	count_malloc_fail(size_t count);
void	disable_malloc_fail(void);

#endif // LIBFT_MALLOCFAIL_H
