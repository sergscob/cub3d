/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr_free.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 13:43:19 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/17 13:44:03 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

char	*ft_substr_free(char const *s, unsigned int start, size_t len,
		char *to_free)
{
	size_t	len_s;
	char	*subs;

	len_s = ft_strlen(s);
	if (len_s < start)
		return (ft_strdup(""));
	if (len > len_s - start)
		len = len_s - start;
	subs = ft_malloc(len + 1, sizeof(char));
	if (subs == NULL)
		return (NULL);
	ft_strlcpy(subs, &s[start], len + 1);
	ft_free_malloc(to_free);
	return (subs);
}
