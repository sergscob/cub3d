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
	if (!get_value_map_index(&data->map_data, data->player_data.x
			+ data->player_data.dx / 50, data->player_data.y))
		data->player_data.x += data->player_data.dx / 50;
	if (!get_value_map_index(&data->map_data, data->player_data.x,
			data->player_data.y + data->player_data.dy / 50))
		data->player_data.y += data->player_data.dy / 50;
}

void	move_player_backward(t_data *data)
{
	if (!get_value_map_index(&data->map_data, data->player_data.x
			- data->player_data.dx / 50, data->player_data.y))
		data->player_data.x -= data->player_data.dx / 50;
	if (!get_value_map_index(&data->map_data, data->player_data.x,
			data->player_data.y - data->player_data.dy / 50))
		data->player_data.y -= data->player_data.dy / 50;
}

void	turn_player_left(t_data *data)
{
	data->player_data.radian -= 0.05;
	if (data->player_data.radian < 0)
		data->player_data.radian += 2 * PI;
	data->player_data.dx = cos(data->player_data.radian) * 5;
	data->player_data.dy = sin(data->player_data.radian) * 5;
}

void	turn_player_right(t_data *data)
{
	data->player_data.radian += 0.05;
	if (data->player_data.radian > 2 * PI)
		data->player_data.radian -= 2 * PI;
	data->player_data.dx = cos(data->player_data.radian) * 5;
	data->player_data.dy = sin(data->player_data.radian) * 5;
}