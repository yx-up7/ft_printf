/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:49:42 by yaabed            #+#    #+#             */
/*   Updated: 2026/09/30 17:49:44 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	index_big;
	size_t	index_little;

	if (little[0] == '\0')
		return ((char *)big);
	index_big = 0;
	while (big[index_big] != '\0' && index_big < len)
	{
		index_little = 0;
		while (little[index_little] != '\0' && index_big + index_little < len
			&& big[index_big + index_little] == little[index_little])
		{
			index_little++;
		}
		if (little[index_little] == '\0')
			return ((char *)&big[index_big]);
		index_big++;
	}
	return (NULL);
}
