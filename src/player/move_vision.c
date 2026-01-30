/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_vision.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 10:54:41 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 14:55:23 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	turn_player_left(t_data *data, float delta_time)
{
	float	radian;

	radian = data->entities.player.radian - PLAYER_ROTATION_SPEED * delta_time;
	data->entities.player.radian = normalize_radian(radian);
	data->entities.player.dx = fast_cos(data, data->entities.player.radian);
	data->entities.player.dy = fast_sin(data, data->entities.player.radian);
}

void	turn_player_right(t_data *data, float delta_time)
{
	float	radian;

	radian = data->entities.player.radian + PLAYER_ROTATION_SPEED * delta_time;
	data->entities.player.radian = normalize_radian(radian);
	data->entities.player.dx = fast_cos(data, data->entities.player.radian);
	data->entities.player.dy = fast_sin(data, data->entities.player.radian);
}
