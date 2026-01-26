/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_islong.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 09:36:39 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/21 11:51:57 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

t_bool	ft_islong(char *str)
{
	char	*result;

	if (!str)
		return (0);
	result = ft_ltoa(ft_atoi(str));
	if (str[0] == '+')
		str++;
	if (ft_isnumber(str) && !ft_strncmp(str, result, ft_strlen(str)))
		return (ft_free_malloc(result), 1);
	else
		return (ft_free_malloc(result), 0);
}
