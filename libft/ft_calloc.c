/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:30:45 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/01 16:53:30 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*array;

	if (nmemb == 0 || size == 0)
	{
		return (malloc(0));
	}
	if ((size > SIZE_MAX / nmemb) && nmemb != 0)
	{
		return (NULL);
	}
	else
	{
		array = malloc(nmemb * size);
		if (!array)
			return (NULL);
		ft_bzero(array, nmemb * size);
		return (array);
	}
}
