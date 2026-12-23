/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:44:29 by yaabed            #+#    #+#             */
/*   Updated: 2026/09/30 17:44:31 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t				index;
	unsigned char		*ptr_copy;
	const unsigned char	*ptr;

	ptr_copy = (unsigned char *)dest;
	ptr = (const unsigned char *)src;
	if (src >= dest)
	{
		index = 0;
		while (index < n)
		{
			*(ptr_copy + index) = *(ptr + index);
			index += 1;
		}
	}
	else
	{
		index = n ;
		while (index > 0)
		{
			index -= 1;
			*(ptr_copy + index) = *(ptr + index);
		}
	}
	return (dest);
}
