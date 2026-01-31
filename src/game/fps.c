/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fps.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:18:52 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/31 14:02:54 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

char	*get_fps(t_data *data)
{
	struct timeval			time;
	static struct timeval	last_time;
	static int				nbr_img = 0;
	static char				*result = NULL;

	gettimeofday(&time, NULL);
	if (nbr_img && last_time.tv_sec != time.tv_sec)
	{
		ft_free_malloc(result);
		result = ft_itoa(nbr_img);
		if (!result)
			close_game(data);
		nbr_img = 0;
	}
	nbr_img++;
	last_time = time;
	return (result);
}

float	get_delta_time(void)
{
	static struct timeval	last_time;
	struct timeval			current_time;
	float					delta;
	static int				initialized = 0;

	gettimeofday(&current_time, NULL);
	if (!initialized)
	{
		last_time = current_time;
		initialized = 1;
		return (0.016f);
	}
	delta = (current_time.tv_sec - last_time.tv_sec) + (current_time.tv_usec
			- last_time.tv_usec) / 1000000.0f;
	last_time = current_time;
	if (delta > 0.1f)
		delta = 0.016f;
	return (delta);
}
