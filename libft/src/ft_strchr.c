/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 17:46:26 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/16 15:37:24 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

char	*ft_strchr(const char *s, int start, int c)
{
	unsigned long	i;
	char			c_c;

	c_c = (char)c;
	if (!s)
		return (NULL);
	if (c_c == '\0')
		return ((char *)&s[ft_strlen(s)]);
	i = 0;
	if (start >= 0)
		i = start;
	while (s[i] != '\0')
	{
		if (c_c == s[i])
			return ((char *)&s[i]);
		i++;
	}
	return (NULL);
}
