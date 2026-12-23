/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:48:24 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/04 09:56:40 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	insert_join(char *ptr, char const *s,
		size_t index_ptr, size_t index)
{
	while (s[index])
	{
		ptr[index_ptr] = s[index];
		index++;
		index_ptr++;
	}
	return (index_ptr);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	index;
	size_t	index_ptr;
	char	*ptr;

	if (!s1 && !s2)
		return (NULL);
	if (!s1)
		s1 = "";
	if (!s2)
		s2 = "";
	ptr = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	index = 0;
	index_ptr = 0;
	if (!ptr)
		return (NULL);
	index_ptr = insert_join(ptr, s1, index_ptr, index);
	index = 0;
	index_ptr = insert_join(ptr, s2, index_ptr, index);
	ptr[index_ptr] = '\0';
	return (ptr);
}
