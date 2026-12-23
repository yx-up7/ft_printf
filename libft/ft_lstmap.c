/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:41:19 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/03 09:21:51 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	*clear_nods(t_list **lst, void (*del)(void *))
{
	ft_lstclear(lst, del);
	return (NULL);
}

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*head;
	t_list	*current;
	t_list	*new_node;
	void	*new_content;

	if (!lst || !f || !del)
		return (NULL);
	head = NULL;
	current = lst;
	while (current != NULL)
	{
		new_content = f(current->content);
		if (new_content == NULL)
			return (clear_nods(&head, del));
		new_node = ft_lstnew(new_content);
		if (new_node == NULL)
		{
			del(new_content);
			return (clear_nods(&head, del));
		}
		ft_lstadd_back(&head, new_node);
		current = current->next;
	}
	return (head);
}
