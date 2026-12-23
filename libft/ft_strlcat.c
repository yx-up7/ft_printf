/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:48:32 by yaabed            #+#    #+#             */
/*   Updated: 2026/09/30 17:48:34 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	index;
	size_t	size_src;
	size_t	size_dist;

	index = 0;
	size_src = 0;
	size_dist = 0;
	while (src[size_src] != '\0')
		size_src++;
	while (dst[size_dist] != '\0' && size_dist < size)
		size_dist++;
	if (size_dist < size)
	{
		while (size_dist + index < size - 1 && src[index] != '\0')
		{
			dst[size_dist + index] = src[index];
			index++;
		}
		dst[size_dist + index] = '\0';
		return (size_src + size_dist);
	}
	else
		return (size + size_src);
}
