/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   weapon_animation.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 18:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/28 18:00:00 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	update_weapon_animation(t_data *data, float delta_time)
{
	static float	animation_time = 0;
	float			amount;

	if (!data || !data->map.tex_weapon)
		return ;

	if (data->is_moving)
		animation_time += delta_time;
	else
		animation_time = 0;

	amount = sinf(animation_time * 10.47f) * 10.0f;
	data->weapon_offset = amount;
}

void	draw_weapon(t_data *data)
{
	int		x, y;
	int		weapon_x_pos;
	int		weapon_y_pos;
	int		color;
	int		tex_x, tex_y;
	t_texture	*weapon_tex;

	if (!data || !data->map.tex_weapon)
		return ;

	weapon_tex = data->map.tex_weapon;
	weapon_x_pos = SCREEN_WIDTH - weapon_tex->width;
	weapon_y_pos = SCREEN_HEIGHT - weapon_tex->height;
	weapon_y_pos += (int)data->weapon_offset;
	for (y = 0; y < weapon_tex->height; y++)
	{
		if (weapon_y_pos + y < 0 || weapon_y_pos + y >= SCREEN_HEIGHT)
			continue ;
		for (x = 0; x < weapon_tex->width; x++)
		{
			if (weapon_x_pos + x < 0 || weapon_x_pos + x >= SCREEN_WIDTH)
				continue ;
			tex_x = x;
			tex_y = y;
			color = get_texture_pixel(weapon_tex, tex_x, tex_y);
			if (color != 0x000000)
				put_pixel(data, weapon_x_pos + x, weapon_y_pos + y, color);
		}
	}
}

float	get_weapon_offset(t_data *data)
{
	if (!data)
		return (0.0f);
	return (data->weapon_offset);
}

void	set_player_moving_state(t_data *data, int is_moving)
{
	if (data)
		data->is_moving = is_moving;
}

void	reset_weapon_animation(t_data *data)
{
	if (data)
	{
		data->weapon_offset = 0.0f;
		data->is_moving = 0;
	}
}
