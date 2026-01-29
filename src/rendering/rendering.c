/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:54 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 08:42:29 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	put_pixel(t_data *data, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT)
		return ;
	// if (x > SCREEN_WIDTH - data->map.minimap_w && y < data->map.minimap_h)
	//  	return ;
	dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

int	get_wall_color(t_direction direction)
{
	if (direction == NORTH)
		return (0xFF0000);
	else if (direction == SOUTH)
		return (0x00FF00);
	else if (direction == EAST)
		return (0x0000FF);
	else
		return (0xFFFF00);
}

void	draw_column(t_data *data, int col, t_ray_hit hit)
{
	int			wall_height;
	int			y;
	int			color;
	int			mur_start;
	int			mur_end;
	int			texture_x;
	int			texture_y;
	t_texture	*wall_texture;

	if (hit.distance < 0.05)
		hit.distance = 0.05;
	wall_height = (int)(SCREEN_HEIGHT / (hit.distance / 1));
	// if (wall_height > SCREEN_HEIGHT)
	// 	return ;
	mur_start = (SCREEN_HEIGHT - wall_height) / 2;
	mur_end = mur_start + wall_height;
	// if (mur_start < 0)
	// 	return ;
	// if (mur_end > SCREEN_HEIGHT)
	// 	return ;
	if (hit.wall_type == WALL_SPRITE)
	{
		wall_texture = get_animated_sprite(data->map.wall_sprites,
				data->map.cur_wall_sprite);
		// printf("data->map.cur_wall_sprite = %d\n",
		//	data->map.cur_wall_sprite);
	}
	else if (hit.wall_type == DOOR_CLOSED)
		wall_texture = data->map.tex_door;
	else if (hit.direction == NORTH)
		wall_texture = data->map.tex_n;
	else if (hit.direction == SOUTH)
		wall_texture = data->map.tex_s;
	else if (hit.direction == EAST)
		wall_texture = data->map.tex_e;
	else
		wall_texture = data->map.tex_w;
	/* plafond */
	y = 0;
	while (y < mur_start)
		put_pixel(data, col, y++, data->map.ceiling_color);
	y = mur_start;
	while (y < mur_end)
	{
		if (y > SCREEN_HEIGHT || y < 0)
		{
			y++;
			continue ;
		}
		if (hit.direction == NORTH || hit.direction == SOUTH)
			texture_x = (int)((hit.hit_x - (int)hit.hit_x)
					* wall_texture->width);
		else
			texture_x = (int)((hit.hit_y - (int)hit.hit_y)
					* wall_texture->width);
		texture_y = (int)(((y - mur_start) / (float)wall_height)
				* wall_texture->height);
		color = get_texture_pixel(wall_texture, texture_x, texture_y);
		put_pixel(data, col, y, color);
		y++;
	}
	/* sol */
	y = mur_end;
	while (y < SCREEN_HEIGHT)
		put_pixel(data, col, y++, data->map.floor_color);
}

void	raycast(t_data *data, double radian, t_ray_hit *hit)
{
	float	dir_x;
	float	dir_y;
	float	delta_dist_x;
	float	delta_dist_y;
	float	side_dist_x;
	float	side_dist_y;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	int		side;
	float	radian_diff;

	dir_x = cos(radian);
	dir_y = sin(radian);
	map_x = (int)data->player.x;
	map_y = (int)data->player.y;
	if (radian < 0)
		radian += 2.0f * PI;
	if (radian > 2.0f * PI)
		radian -= 2.0f * PI;
	radian_diff = data->player.radian - radian;
	if (radian_diff > 2.0f * PI)
		radian_diff -= 2.0f * PI;
	if (radian_diff > 2.0f * PI)
		radian_diff -= 2.0f * PI;
	if (dir_x == 0.0f)
		delta_dist_x = __FLT_MAX__;
	else
		delta_dist_x = ft_absf(1 / dir_x);
	if (dir_y == 0.0f)
		delta_dist_y = __FLT_MAX__;
	else
		delta_dist_y = ft_absf(1 / dir_y);
	if (dir_x < 0)
	{
		step_x = -1;
		side_dist_x = (data->player.x - map_x) * delta_dist_x;
	}
	else
	{
		step_x = 1;
		side_dist_x = (map_x + 1.0 - data->player.x) * delta_dist_x;
	}
	if (dir_y < 0)
	{
		step_y = -1;
		side_dist_y = (data->player.y - map_y) * delta_dist_y;
	}
	else
	{
		step_y = 1;
		side_dist_y = (map_y + 1.0 - data->player.y) * delta_dist_y;
	}
	while (!is_map_wall(&data->map, map_x, map_y))
	{
		if (side_dist_x < side_dist_y)
		{
			side_dist_x += delta_dist_x;
			map_x += step_x;
			side = 0;
		}
		else
		{
			side_dist_y += delta_dist_y;
			map_y += step_y;
			side = 1;
		}
	}
	hit->wall_type = get_map_value(&data->map, map_x, map_y);
	if (side == 0)
	{
		hit->distance = (map_x - data->player.x + (1 - step_x) / 2) / dir_x;
		if (step_x > 0)
			hit->direction = EAST;
		else
			hit->direction = WEST;
		hit->hit_y = data->player.y + hit->distance * dir_y;
	}
	else
	{
		hit->distance = (map_y - data->player.y + (1 - step_y) / 2) / dir_y;
		if (step_y > 0)
			hit->direction = SOUTH;
		else
			hit->direction = NORTH;
		hit->hit_x = data->player.x + hit->distance * dir_x;
	}
	hit->distance *= cos(radian_diff);
}

void	draw_view(t_data *data)
{
	t_ray_hit	hit;
	float		radian;
	int			col;
	float		fov_half;

	fov_half = 0.4f;
	col = 0;
	while (col < SCREEN_WIDTH)
	{
		radian = data->player.radian - fov_half + (fov_half * 2.0f) * (col
				/ (float)SCREEN_WIDTH);
		raycast(data, radian, &hit);
		draw_column(data, col, hit);
		col++;
	}
}
