/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strn_alpha_cmp.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 13:45:20 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/12 13:47:26 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

int	ft_strn_alpha_cmp(const char *s1, const char *s2, size_t n)
{
	unsigned long	i;
	char			*lowercase_s1;
	char			*lowercase_s2;
	int				result;

	if (s1 == NULL || s2 == NULL)
		return (0);
	lowercase_s1 = ft_strdup(s1);
	lowercase_s2 = ft_strdup(s2);
	if (!lowercase_s1 || !lowercase_s2)
		return (0);
	if (ft_str_to_lowercase(lowercase_s1) || ft_str_to_lowercase(lowercase_s2))
		return (0);
	if ((!ft_strlen(lowercase_s1) && !ft_strlen(lowercase_s2)) || n == 0)
		return (0);
	i = 0;
	while (lowercase_s1[i] == lowercase_s2[i] && lowercase_s1[i] != '\0'
		&& lowercase_s2[i] != '\0' && i < n)
		i++;
	if (i == n)
		return (0);
	result = (unsigned char)lowercase_s1[i] - (unsigned char)lowercase_s2[i];
	return (ft_free_malloc(lowercase_s1), ft_free_malloc(lowercase_s2), result);
}
