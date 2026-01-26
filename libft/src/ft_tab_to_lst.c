/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tab_to_lst.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 14:57:02 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/14 15:32:41 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

t_list	*ft_tab_to_lst(char **tab)
{
	t_list	*result;
	t_list	*node;
	int		i;

	if (!tab)
		return (NULL);
	i = 0;
	result = NULL;
	while (tab[i])
	{
		node = ft_lstnew(ft_strdup(tab[i]));
		ft_lstadd_back(&result, node);
		i++;
	}
	return (result);
}
