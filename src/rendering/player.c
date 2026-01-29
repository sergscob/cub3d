/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 11:38:07 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 23:13:33 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	draw_player(t_data *data)
{
	int				x;
	int				y;
	unsigned int	color;
	int				screen_x;
	int				screen_y;

	if (!data->map.tex_weapon)
		return ;
	y = 10;
	while (y < data->map.tex_weapon->height)
	{
		x = 10;
		while (x < data->map.tex_weapon->width)
		{
			color = get_texture_pixel(data->map.tex_weapon, x, y);
			screen_x = SCREEN_WIDTH - data->map.tex_weapon->width + x;
			screen_y = SCREEN_HEIGHT - data->map.tex_weapon->height + y
				+ data->weapon_offset + 10;
			if (color != 0x007E5B77)
				put_pixel(data, screen_x, screen_y, color);
			x++;
		}
		y++;
	}
}
