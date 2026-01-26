/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fps.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:18:52 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 12:33:12 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

char	*get_fps(void)
{
	struct timeval time;
	static struct timeval last_time;
	static int nbr_img = 0;
	static char *result = NULL;

	gettimeofday(&time, NULL);
	if (nbr_img && last_time.tv_sec != time.tv_sec)
	{
		result = ft_itoa(nbr_img);
		nbr_img = 0;
	}
	nbr_img++;
	last_time = time;
	return (result);
}