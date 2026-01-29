/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_vision.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 10:54:41 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 12:12:00 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	turn_player_left(t_data *data, float delta_time)
{
	float	rotation_speed;

	rotation_speed = 1.5f;
	data->player.radian -= rotation_speed * delta_time;
	if (data->player.radian < 0)
		data->player.radian += 2.0f * PI;
	data->player.dx = cos(data->player.radian);
	data->player.dy = sin(data->player.radian);
}

void	turn_player_right(t_data *data, float delta_time)
{
	float	rotation_speed;

	rotation_speed = 1.5f;
	data->player.radian += rotation_speed * delta_time;
	if (data->player.radian > 2.0f * PI)
		data->player.radian -= 2.0f * PI;
	data->player.dx = cos(data->player.radian);
	data->player.dy = sin(data->player.radian);
}
