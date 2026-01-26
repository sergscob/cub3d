/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:56:20 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 14:11:09 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	move_player_forward(t_data *data)
{
	if (get_map_value(&data->map, data->player.x
			+ data->player.dx / 100, data->player.y)!=WALL)
		data->player.x += data->player.dx / 100;
	if (get_map_value(&data->map, data->player.x,
			data->player.y + data->player.dy / 100)!=WALL)
		data->player.y += data->player.dy / 100;
}

void	move_player_backward(t_data *data)
{
	if (get_map_value(&data->map, data->player.x
			- data->player.dx / 100, data->player.y)!=WALL)
		data->player.x -= data->player.dx / 100;
	if (get_map_value(&data->map, data->player.x,
			data->player.y - data->player.dy / 100)!=WALL)
		data->player.y -= data->player.dy / 100;
}

void	turn_player_left(t_data *data)
{
	data->player.radian -= 0.01;
	if (data->player.radian < 0)
		data->player.radian += 2 * PI;
	data->player.dx = cos(data->player.radian) * 5;
	data->player.dy = sin(data->player.radian) * 5;
}

void	turn_player_right(t_data *data)
{
	data->player.radian += 0.01;
	if (data->player.radian > 2 * PI)
		data->player.radian -= 2 * PI;
	data->player.dx = cos(data->player.radian) * 5;
	data->player.dy = sin(data->player.radian) * 5;
}