/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:23:31 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/31 14:52:37 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	put_pixel_minimap(t_data *data, float x, float y)
{
	int	screen_x;
	int	screen_y;

	screen_x = (int)((x - data->entities.player.x) * 20.0f + MINIMAP_SIZE / 2);
	screen_y = (int)((y - data->entities.player.y) * 20.0f + MINIMAP_SIZE / 2)
		+ (SCREEN_HEIGHT - MINIMAP_SIZE);
	if (screen_x >= 0 && screen_x <= MINIMAP_SIZE && screen_y >= SCREEN_HEIGHT
		- MINIMAP_SIZE && screen_y <= SCREEN_HEIGHT)
		put_pixel(data, screen_x, screen_y, (short)0);
}

static void	calcul_ray_minimap(t_data *data, float radian)
{
	float	dir_x;
	float	dir_y;
	float	ray_x;
	float	ray_y;

	if (radian < 0)
		radian += 2 * PI;
	if (radian > 2 * PI)
		radian -= 2 * PI;
	dir_x = fast_cos(data, radian);
	dir_y = fast_sin(data, radian);
	ray_x = data->entities.player.x;
	ray_y = data->entities.player.y;
	while (!is_map_wall(&data->map, ray_x, ray_y) && ray_x < data->map.width
		&& ray_x > 0 && ray_y < data->map.height && ray_y > 0)
	{
		put_pixel_minimap(data, ray_x, ray_y);
		ray_x += dir_x;
		ray_y += dir_y;
	}
}

static void	draw_view_map(t_data *data)
{
	float	radian;
	int		i;

	i = 0;
	radian = data->entities.player.radian - FOV / 2;
	while (i < FOV * 100)
	{
		calcul_ray_minimap(data, radian);
		radian += 0.02;
		i += 2;
	}
}

static int	convert_screen_minimap_to_map(t_data *data, int x, int y)
{
	int		cell;
	float	map_x;
	float	map_y;

	map_x = data->entities.player.x + ((float)x - MINIMAP_SIZE / 2.0f) / 20.0f;
	map_y = data->entities.player.y + ((float)(y - (SCREEN_HEIGHT
					- MINIMAP_SIZE)) - MINIMAP_SIZE / 2.0f) / 20.0f;
	cell = get_map_value(&data->map, (int)map_x, (int)map_y);
	return (cell);
}

void	draw_map(t_data *data)
{
	int	cell;
	int	y;
	int	x;
	int	color;

	y = SCREEN_HEIGHT - MINIMAP_SIZE;
	while (y < SCREEN_HEIGHT)
	{
		x = 0;
		while (x < MINIMAP_SIZE)
		{
			cell = convert_screen_minimap_to_map(data, x, y);
			if (cell == DOOR_CLOSED)
				color = 0x00E29F57;
			else if (is_wall(cell) && cell != DOOR_CLOSED)
				color = data->map.ceiling_color;
			else
				color = 0x00FFFFFF;
			put_pixel(data, x++, y, color);
		}
		y++;
	}
	draw_view_map(data);
}
