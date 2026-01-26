#include "../../include/cub3d.h"

void	mmap_mlx_pixel_put(t_data *data, short x, short y, short color)
{
	char	*dst1;

    x = SCREEN_WIDTH - MINIMAP_W + x;
	dst1 = data->addr + (y * data->line_length + x * (data->bits_per_pixel
				/ 8));
	*(unsigned int *)dst1 = color;
}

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
			mmap_mlx_pixel_put(data, (int)normalization(0, MINIMAP_H, 24,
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
				mmap_mlx_pixel_put(data, x, y, 0x000000FF);
				x++;
				continue ;
			}
			mmap_mlx_pixel_put(data, x, y, color);
			x++;
		}
		y++;
	}
	draw_vision(data);
}
