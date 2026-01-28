/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:23:31 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/27 23:35:39 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	mmap_mlx_pixel_put(t_data *data, short x, short y, int color)
{
	char	*dst1;

	// x = SCREEN_WIDTH - data->map.minimap_w + x;
	// printf("minimap put x=%d y=%d color=%x\n", x, y, color);
	dst1 = data->addr + (y * data->line_length + x * (data->bits_per_pixel
				/ 8));
	*(unsigned int *)dst1 = color;
}

void	draw_vision_map(t_data *data)
{
	float	ray_x;
	float	ray_y;
	float	angle;
	float	dir_x;
	float	dir_y;
	int		i;
	int		screen_x;
	int		screen_y;

	i = 0;
	angle = data->player.radian - 0.4;
	while (i < 80)
	{
		if (angle < 0)
			angle += 2 * PI;
		if (angle > 2 * PI)
			angle -= 2 * PI;
		dir_x = cos(angle) / 2;
		dir_y = sin(angle) / 2;
		ray_x = data->player.x;
		ray_y = data->player.y;
		while (get_map_value(&data->map, ray_x, ray_y) != WALL)
		{
			screen_x = (int)((ray_x - data->player.x) * 25.0f + MINIMAP_SIZE
					/ 2);
			screen_y = (int)((ray_y - data->player.y) * 25.0f + MINIMAP_SIZE
					/ 2) + (SCREEN_HEIGHT - MINIMAP_SIZE);
			if (screen_x >= 0 && screen_x < MINIMAP_SIZE
				&& screen_y >= SCREEN_HEIGHT - MINIMAP_SIZE
				&& screen_y < SCREEN_HEIGHT)
				mmap_mlx_pixel_put(data, screen_x, screen_y, (short)0);
			ray_x += dir_x;
			ray_y += dir_y;
		}
		angle += 0.01;
		i++;
	}
}

void	draw_player(t_data *data)
{
	int	x;
	int	y;
	int	color;
	int	screen_x;
	int	screen_y;

	if (data->map.tex_weapon)
	{
		y = 10;
		while (y < data->map.tex_weapon->height)
		{
			x = 10;
			while (x < data->map.tex_weapon->width)
			{
				color = get_texture_pixel(data->map.tex_weapon, x, y);
				if (color != 0x007E5B77)
				{
					screen_x = SCREEN_WIDTH - data->map.tex_weapon->width + x;
					screen_y = SCREEN_HEIGHT - data->map.tex_weapon->height + y + data->weapon_offset + 10;
					put_pixel(data, screen_x, screen_y, color);
				}
				x++;
			}
			y++;
		}
	}
}

void	draw_map(t_data *data)
{
	int		cell;
	int		y;
	int		x;
	int		color;
	float	map_x;
	float	map_y;

	y = SCREEN_HEIGHT - MINIMAP_SIZE;
	while (y < SCREEN_HEIGHT)
	{
		x = 0;
		while (x < MINIMAP_SIZE)
		{
			map_x = data->player.x + ((float)x - MINIMAP_SIZE / 2.0f) / 25.0f;
			map_y = data->player.y + ((float)(y - (SCREEN_HEIGHT
							- MINIMAP_SIZE)) - MINIMAP_SIZE / 2.0f) / 25.0f;
			cell = get_map_value(&data->map, (int)map_x, (int)map_y);
			if (cell == WALL)
				color = data->map.ceiling_color;
			else if (cell == VIDE)
				color = 0x00000000;
			else
				color = 0x00FFFFFF;
			mmap_mlx_pixel_put(data, x, y, color);
			x++;
		}
		y++;
	}
	mmap_mlx_pixel_put(data, SCREEN_WIDTH - MINIMAP_SIZE + MINIMAP_SIZE / 2,
		SCREEN_HEIGHT - MINIMAP_SIZE + MINIMAP_SIZE / 2, 0x0000FF00);
	draw_vision_map(data);
	// draw_player(data);
}
