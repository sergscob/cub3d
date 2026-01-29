/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:56:20 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 21:50:12 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	move_player_forward(t_data *data, float delta_time)
{
	float	new_x;
	float	new_y;
	float	speed;

	speed = PLAYER_SPEED;
	if (data->key[A_KEY] || data->key[D_KEY])
		speed = PLAYER_SPEED - 1.0f;
	new_x = data->player.x + data->player.dx * delta_time * speed;
	new_y = data->player.y + data->player.dy * delta_time * speed;
	if (can_move_player(data, new_x, data->player.y))
		data->player.x = new_x;
	if (can_move_player(data, data->player.x, new_y))
		data->player.y = new_y;
}

void	move_player_backward(t_data *data, float delta_time)
{
	float	new_x;
	float	new_y;
	float	speed;

	speed = PLAYER_SPEED;
	if (data->key[A_KEY] || data->key[D_KEY])
		speed = PLAYER_SPEED - 1.0f;
	new_x = data->player.x - data->player.dx * delta_time * speed;
	new_y = data->player.y - data->player.dy * delta_time * speed;
	if (can_move_player(data, new_x, data->player.y))
		data->player.x = new_x;
	if (can_move_player(data, data->player.x, new_y))
		data->player.y = new_y;
}

void	move_player_right(t_data *data, float delta_time)
{
	float	new_x;
	float	new_y;
	float	speed;

	speed = PLAYER_SPEED - 0.5f;
	if (data->key[W_KEY] || data->key[S_KEY] || data->key[UP_ARROW]
		|| data->key[DOWN_ARROW])
		speed = PLAYER_SPEED - 1.0f;
	new_x = data->player.x + fast_cos(data, data->player.radian + PI_2)
		* delta_time * speed;
	new_y = data->player.y + fast_sin(data, data->player.radian + PI_2)
		* delta_time * speed;
	if (can_move_player(data, new_x, data->player.y))
		data->player.x = new_x;
	if (can_move_player(data, data->player.x, new_y))
		data->player.y = new_y;
}

void	move_player_left(t_data *data, float delta_time)
{
	float	new_x;
	float	new_y;
	float	speed;

	speed = PLAYER_SPEED - 0.5f;
	if (data->key[W_KEY] || data->key[S_KEY] || data->key[UP_ARROW]
		|| data->key[DOWN_ARROW])
		speed = PLAYER_SPEED - 1.0f;
	new_x = data->player.x - fast_cos(data, data->player.radian + PI_2)
		* delta_time * speed;
	new_y = data->player.y - fast_sin(data, data->player.radian + PI_2)
		* delta_time * speed;
	if (can_move_player(data, new_x, data->player.y))
		data->player.x = new_x;
	if (can_move_player(data, data->player.x, new_y))
		data->player.y = new_y;
}
