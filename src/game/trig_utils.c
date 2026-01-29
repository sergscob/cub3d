/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   trig_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 21:05:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 21:35:01 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	init_trig_tables(t_data *data)
{
	int		i;
	float	angle;

	i = 0;
	while (i < TRIG_TABLE_SIZE)
	{
		angle = (float)i * TWO_PI / (float)TRIG_TABLE_SIZE;
		data->cos_table[i] = cosf(angle);
		data->sin_table[i] = sinf(angle);
		i++;
	}
}

float	normalize_angle(float angle)
{
	while (angle < 0.0f)
		angle += TWO_PI;
	while (angle >= TWO_PI)
		angle -= TWO_PI;
	return (angle);
}

float	fast_cos(t_data *data, float angle)
{
	int	index;

	angle = normalize_angle(angle);
	index = (int)((angle / TWO_PI) * (float)TRIG_TABLE_SIZE) % TRIG_TABLE_SIZE;
	return (data->cos_table[index]);
}

float	fast_sin(t_data *data, float angle)
{
	int	index;

	angle = normalize_angle(angle);
	index = (int)((angle / TWO_PI) * (float)TRIG_TABLE_SIZE) % TRIG_TABLE_SIZE;
	return (data->sin_table[index]);
}
