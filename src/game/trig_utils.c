/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   trig_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 21:05:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 14:55:16 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	init_trig_tables(t_data *data)
{
	int		i;
	float	radian;

	i = 0;
	while (i < TRIG_TABLE_SIZE)
	{
		radian = (float)i * TWO_PI / (float)TRIG_TABLE_SIZE;
		data->math.cos_table[i] = cosf(radian);
		data->math.sin_table[i] = sinf(radian);
		i++;
	}
}

float	normalize_radian(float radian)
{
	while (radian < 0.0f)
		radian += TWO_PI;
	while (radian >= TWO_PI)
		radian -= TWO_PI;
	return (radian);
}

float	fast_cos(t_data *data, float radian)
{
	int	index;

	radian = normalize_radian(radian);
	index = (int)((radian / TWO_PI) * (float)TRIG_TABLE_SIZE) % TRIG_TABLE_SIZE;
	return (data->math.cos_table[index]);
}

float	fast_sin(t_data *data, float radian)
{
	int	index;

	radian = normalize_radian(radian);
	index = (int)((radian / TWO_PI) * (float)TRIG_TABLE_SIZE) % TRIG_TABLE_SIZE;
	return (data->math.sin_table[index]);
}
