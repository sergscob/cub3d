/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rand.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 12:47:39 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 13:28:01 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	ft_rand(void)
{
	struct timeval	tv;
	int				result;

	gettimeofday(&tv, NULL);
	result = ft_abs((tv.tv_usec * tv.tv_sec) << 14);
	return (result);
}
