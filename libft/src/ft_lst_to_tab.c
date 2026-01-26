/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lst_to_tab.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 15:36:48 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/07 17:23:27 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

char	**ft_lst_to_tab(t_list *lst)
{
	t_list	*head;
	char	**result;
	int		i;

	if (lst == NULL)
		return (NULL);
	result = ft_malloc(ft_lstsize(lst) + 1, sizeof(char *));
	if (!result)
		return (NULL);
	i = 0;
	head = lst;
	while (head)
	{
		result[i++] = ft_strdup(head->content);
		head = head->next;
	}
	return (result);
}
