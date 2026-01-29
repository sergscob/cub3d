/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_vision.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 10:54:41 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 21:35:01 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	turn_player_left(t_data *data, float delta_time)
{
	float	rotation_speed;

	rotation_speed = 1.5f;
	data->player.radian -= rotation_speed * delta_time;
	data->player.radian = normalize_angle(data->player.radian);
	data->player.dx = fast_cos(data, data->player.radian);
	data->player.dy = fast_sin(data, data->player.radian);
}

void	turn_player_right(t_data *data, float delta_time)
{
	float	rotation_speed;

	rotation_speed = 1.5f;
	data->player.radian += rotation_speed * delta_time;
	data->player.radian = normalize_angle(data->player.radian);
	data->player.dx = fast_cos(data, data->player.radian);
	data->player.dy = fast_sin(data, data->player.radian);
}
