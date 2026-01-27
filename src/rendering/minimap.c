#include "../../include/cub3d.h"

void	mmap_mlx_pixel_put(t_data *data, short x, short y, short color)
{
	char	*dst1;

    x = SCREEN_WIDTH - data->map.minimap_w + x;
	// printf("minimap put x=%d y=%d color=%x\n", x, y, color); 
	dst1 = data->addr + (y * data->line_length + x * (data->bits_per_pixel
				/ 8));
	*(unsigned int *)dst1 = color;
}

void	draw_vision(t_data *data)
{
	(void) data;
	float	ray_x;
	float	ray_y;
	float	angle;
	float	dir_x;
	float	dir_y;
	int		i;

	// corriger le fait que le personnage va dans le mur en reculant avec un angle precis.
	// Corriger les ray qui passe a traver les coins.
	i = 0;
	angle = data->player.radian - 0.4;
	int size_sq = data->map.minimap_w / data->map.w;
	while (i < 80)
	{
		if (angle < 0)
			angle += 2 * PI;
		if (angle > 2 * PI)
			angle -= 2 * PI;
		dir_x = cos(angle)/10 ;
		dir_y = sin(angle)/10 ;
		ray_x = data->player.x;
		ray_y = data->player.y;
		while (get_map_value(&data->map, ray_x, ray_y)!=WALL)
		{
			mmap_mlx_pixel_put(data, ray_x * size_sq, ray_y * size_sq,
				(short)0x00CCCC);
			ray_x += dir_x;
			ray_y += dir_y;
		}
		angle += 0.01;
		i++;
	}
}

void	draw_map(t_data *data)
{
	int	size_sq;
	int cell;
	int	y;
	int	x;
	int	color;

	y = 0;
	size_sq = data->map.minimap_w / data->map.w;
	// printf("w=%d h=%d px=%f py=%f angle=%f\n", data->map.w, data->map.h, data->player.x, data->player.y, data->player.radian);
	// printf("Map size: %dx%d, Minimap size: %dx%d, step=%d\n",
	// 	data->map.w, data->map.h, data->map.minimap_w, data->map.minimap_h, size_sq);
	// printf("x=%d y=%d\n", (int)(data->player.x*size_sq), (int)(data->player.y*size_sq));

	while (y < data->map.minimap_h)
	{
		x = 0;
		while (x < data->map.minimap_w)
		{
			// printf("y=%d x=%d\n", y/size_sq, x/size_sq);
			cell = get_map_value(&data->map, x / size_sq, y / size_sq);
			if (cell==VIDE)
			{
				x++;
				continue;
			}

			if (cell==WALL)
				color = 0x0000AA00;
			else
				color = 0x00FFFFFF;
			if (!(y % size_sq))
				color = 0x000000FF;
			if (fabs(x - data->player.x*size_sq)<PLAYER_MARK && fabs(y - data->player.y*size_sq)<PLAYER_MARK)
			{
				mmap_mlx_pixel_put(data, x, y, 0x0000AA);
				x++;
				continue ;
			}
				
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
