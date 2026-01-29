/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:56:20 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 09:32:56 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	move_player_forward(t_data *data, float delta_time)
{
	float	new_x;
	float	new_y;
	float	margin;
	float	speed;

	margin = 0.2f;
	speed = 3.0f;
	if (data->key[A_KEY] || data->key[D_KEY])
		speed = 2.0f;
	new_x = data->player.x + data->player.dx * delta_time * speed;
	new_y = data->player.y + data->player.dy * delta_time * speed;
	if (!is_map_wall(&data->map, new_x + margin, data->player.y + margin)
		&& !is_map_wall(&data->map, new_x - margin, data->player.y + margin)
		&& !is_map_wall(&data->map, new_x + margin, data->player.y - margin)
		&& !is_map_wall(&data->map, new_x - margin, data->player.y - margin))
		data->player.x = new_x;
	if (!is_map_wall(&data->map, data->player.x + margin, new_y + margin)
		&& !is_map_wall(&data->map, data->player.x - margin, new_y + margin)
		&& !is_map_wall(&data->map, data->player.x + margin, new_y - margin)
		&& !is_map_wall(&data->map, data->player.x - margin, new_y - margin))
		data->player.y = new_y;
}

void	move_player_backward(t_data *data, float delta_time)
{
	float	new_x;
	float	new_y;
	float	margin;
	float	speed;

	margin = 0.2f;
	speed = 3.0f;
	if (data->key[A_KEY] || data->key[D_KEY])
		speed = 2.0f;
	new_x = data->player.x - data->player.dx * delta_time * speed;
	new_y = data->player.y - data->player.dy * delta_time * speed;
	if (!is_map_wall(&data->map, new_x + margin, data->player.y + margin)
		&& !is_map_wall(&data->map, new_x - margin, data->player.y + margin)
		&& !is_map_wall(&data->map, new_x + margin, data->player.y - margin)
		&& !is_map_wall(&data->map, new_x - margin, data->player.y - margin))
		data->player.x = new_x;
	if (!is_map_wall(&data->map, data->player.x + margin, new_y + margin)
		&& !is_map_wall(&data->map, data->player.x - margin, new_y + margin)
		&& !is_map_wall(&data->map, data->player.x + margin, new_y - margin)
		&& !is_map_wall(&data->map, data->player.x - margin, new_y - margin))
		data->player.y = new_y;
}

void	move_player_right(t_data *data, float delta_time)
{
	float	new_x;
	float	new_y;
	float	margin;
	float	speed;

	margin = 0.2f;
	speed = 2.5f;
	if (data->key[W_KEY] || data->key[S_KEY] || data->key[UP_ARROW]
		|| data->key[DOWN_ARROW])
		speed = 2.0f;
	new_x = data->player.x + cos(data->player.radian + PI / 2.0f) * delta_time
		* speed;
	new_y = data->player.y + sin(data->player.radian + PI / 2.0f) * delta_time
		* speed;
	if (!is_map_wall(&data->map, new_x + margin, data->player.y + margin)
		&& !is_map_wall(&data->map, new_x - margin, data->player.y + margin)
		&& !is_map_wall(&data->map, new_x + margin, data->player.y - margin)
		&& !is_map_wall(&data->map, new_x - margin, data->player.y - margin))
		data->player.x = new_x;
	if (!is_map_wall(&data->map, data->player.x + margin, new_y + margin)
		&& !is_map_wall(&data->map, data->player.x - margin, new_y + margin)
		&& !is_map_wall(&data->map, data->player.x + margin, new_y - margin)
		&& !is_map_wall(&data->map, data->player.x - margin, new_y - margin))
		data->player.y = new_y;
}

void	move_player_left(t_data *data, float delta_time)
{
	float	new_x;
	float	new_y;
	float	margin;
	float	speed;

	margin = 0.2f;
	speed = 2.5f;
	if (data->key[W_KEY] || data->key[S_KEY] || data->key[UP_ARROW]
		|| data->key[DOWN_ARROW])
		speed = 1.0f;
	new_x = data->player.x - cos(data->player.radian + PI / 2.0f) * delta_time
		* speed;
	new_y = data->player.y - sin(data->player.radian + PI / 2.0f) * delta_time
		* speed;
	if (!is_map_wall(&data->map, new_x + margin, data->player.y + margin)
		&& !is_map_wall(&data->map, new_x - margin, data->player.y + margin)
		&& !is_map_wall(&data->map, new_x + margin, data->player.y - margin)
		&& !is_map_wall(&data->map, new_x - margin, data->player.y - margin))
		data->player.x = new_x;
	if (!is_map_wall(&data->map, data->player.x + margin, new_y + margin)
		&& !is_map_wall(&data->map, data->player.x - margin, new_y + margin)
		&& !is_map_wall(&data->map, data->player.x + margin, new_y - margin)
		&& !is_map_wall(&data->map, data->player.x - margin, new_y - margin))
		data->player.y = new_y;
}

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
