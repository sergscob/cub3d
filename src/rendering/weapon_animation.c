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

void	reset_weapon_animation(t_data *data)
{
	if (data)
	{
		data->weapon_offset = 0.0f;
		data->is_moving = 0;
	}
}
