/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 12:35:27 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 14:12:13 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	draw_vision(t_data *data)
{
	float	ray_x;
	float	ray_y;
	float	angle;
	float	dir_x;
	float	dir_y;
	int		i;

	// corriger le fait que le personnage va dans le mur en reculant avec un angle precis.
	// Corriger les ray qui passe a traver les coins.
	i = 0;
	angle = data->player_data.radian - 0.25;
	while (i < 200)
	{
		if (angle < 0)
			angle += 2 * PI;
		if (angle > 2 * PI)
			angle -= 2 * PI;
		dir_x = cos(angle) / 10;
		dir_y = sin(angle) / 10;
		ray_x = data->player_data.x + 0.1;
		ray_y = data->player_data.y + 0.1;
		while (!get_value_map_index(&data->map_data, ray_x, ray_y))
		{
			my_mlx_pixel_put(data, (int)normalization(0, MINIMAP_H, 24,
					ray_x), (int)normalization(0, MINIMAP_W, 24, ray_y),
				(short)0x00000000);
			ray_x += dir_x;
			ray_y += dir_y;
		}
		angle += 0.0025;
		i++;
	}
}

void	draw_map(t_data *data)
{
	int	size_sq;
	int	y;
	int	x;
	int	color;
	int	*map;

	y = 0;
	size_sq = MINIMAP_W / 24;
	map = data->map_data.map;
	while (y < MINIMAP_H)
	{
		x = 0;
		while (x < MINIMAP_W)
		{
			if (map[(x / size_sq) + ((y / size_sq) * 24)])
				color = 0x0000AA00;
			else
				color = 0x00FFFFFF;
			if (!(y % size_sq))
				color = 0x000000FF;
			if (!(x % size_sq))
			{
				my_mlx_pixel_put(data, x, y, 0x000000FF);
				x++;
				continue ;
			}
			my_mlx_pixel_put(data, x, y, color);
			x++;
		}
		y++;
	}
	draw_vision(data);
}


int		map[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
			1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
			1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
			0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
			0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 0, 0, 0, 1, 3, 0,
			3, 0, 3, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 1, 0, 0, 0,
			0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0,
			3, 0, 0, 0, 3, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0,
			0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 2, 2, 0, 2, 2, 0, 0,
			0, 0, 3, 0, 3, 0, 3, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
			0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
				1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 4, 4, 4, 4,
					4, 4, 4, 4, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
					4, 0, 4, 0, 0, 0, 0, 4, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 1, 1, 4, 0, 0, 0, 0, 5, 1, 4, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 1, 1, 4, 0, 4, 1, 0, 0, 0, 4, 0, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 4, 0, 4, 4, 4, 4, 4, 4,
					0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 4, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
					4, 4, 4, 4, 4, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
					1, 1, 1, 1, 1, 1, 1};

int	main(int argc, const char **argv)
{
	t_data		data;
	t_player	player_data;
	t_map		map_data;

	(void)argc;
	(void)argv;
	init_player(&player_data, 3, 3);
	data.player_data = player_data;
	map_data.map = map;
	map_data.map_size = 24;
	data.map_data = map_data;
	init_mlx(&data);
	mlx_loop(data.mlx);
	return (0);
}
