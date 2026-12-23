/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:43:40 by yaabed            #+#    #+#             */
/*   Updated: 2026/09/30 17:43:44 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t			index;
	unsigned char	*ptr;
	unsigned char	*ptr_copy;

	ptr = (unsigned char *)src;
	ptr_copy = (unsigned char *)dest;
	index = 0;
	while (index < n)
	{
		ptr_copy[index] = ptr[index];
		index += 1;
	}
	return (dest);
}
