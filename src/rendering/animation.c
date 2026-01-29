/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animation.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 18:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 12:12:34 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	update_weapon_animation(t_data *data, float delta_time)
{
	static float	animation_time = 0;

	if (data->is_moving)
		animation_time += delta_time;
	else
		animation_time = 0;
	data->weapon_offset = sinf(animation_time * 10) * 10.0f;
}

void	reset_weapon_animation(t_data *data)
{
	data->weapon_offset = 0.0f;
	data->is_moving = 0;
}

void	update_sprite_animation(t_data *data)
{
	struct timeval	current_time;
	long			elapsed_ms;
	long			update_interval;
	long			current_ms;

	gettimeofday(&current_time, NULL);
	if (data->last_sprite_update == 0)
	{
		data->last_sprite_update = current_time.tv_sec * 1000
			+ current_time.tv_usec / 1000;
		return ;
	}
	current_ms = current_time.tv_sec * 1000 + current_time.tv_usec / 1000;
	elapsed_ms = current_ms - data->last_sprite_update;
	update_interval = 250;
	if (elapsed_ms >= update_interval)
	{
		// printf("elapsed_ms = %ld data->map.cur_wall_sprite=%d\n", elapsed_ms,
		//	data->map.cur_wall_sprite);
		data->map.cur_wall_sprite++;
		if (data->map.cur_wall_sprite >= SPRITE_FRAMES_COUNT)
			data->map.cur_wall_sprite = 0;
		data->last_sprite_update = current_ms;
	}
}

t_texture	*get_animated_sprite(t_texture **sprites, int frame)
{
	if (!sprites || SPRITE_FRAMES_COUNT <= 0)
		return (NULL);
	return (sprites[frame % SPRITE_FRAMES_COUNT]);
}
