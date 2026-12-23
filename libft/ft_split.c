/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:45:55 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/06 09:23:11 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_words(char const *s, char c)
{
	int		is_delimiter;
	size_t	start;
	size_t	number_words;

	start = 0;
	number_words = 0;
	is_delimiter = 1;
	while (s[start])
	{
		if (s[start] == c)
			is_delimiter = 1;
		else if (is_delimiter == 1)
		{
			is_delimiter = 0;
			number_words++;
		}
		start++;
	}
	return (number_words);
}

static char	*make_word(char const *s, int len)
{
	int		index;
	char	*word;

	index = 0;
	word = malloc(sizeof(char) * (len + 1));
	if (!word)
		return (NULL);
	while (index < len)
	{
		word[index] = s[index];
		index++;
	}
	word[index] = '\0';
	return (word);
}

static void	*free_array(char **array, int count)
{
	while (count >= 0)
	{
		free(array[count]);
		count--;
	}
	free(array);
	return (NULL);
}

static char	**initializing_array(char const *s, char c)
{
	char	**array_ptr;

	if (!s)
		return (NULL);
	array_ptr = malloc(sizeof(char *) * (count_words(s, c) + 1));
	if (!array_ptr)
		return (NULL);
	return (array_ptr);
}

char	**ft_split(char const *s, char c)
{
	size_t	length;
	size_t	index_array;
	char	**array_ptr;

	array_ptr = initializing_array(s, c);
	if (!array_ptr)
		return (NULL);
	index_array = 0;
	while (*s)
	{
		length = 0;
		while (*s == c)
			s++;
		if (!*s)
			break ;
		while (s[length] != '\0' && s[length] != c)
			length++;
		array_ptr[index_array] = make_word(s, length);
		if (!array_ptr[index_array])
			return (free_array(array_ptr, index_array));
		s += length;
		index_array++;
	}
	array_ptr[index_array] = NULL;
	return (array_ptr);
}
