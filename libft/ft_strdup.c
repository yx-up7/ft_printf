/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:46:59 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/03 17:07:56 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s)
{
	size_t	length;
	char	*new_s;

	length = ft_strlen(s) + 1;
	new_s = malloc(length);
	if (!new_s)
		return (NULL);
	ft_strlcpy(new_s, s, length);
	return (new_s);
}
