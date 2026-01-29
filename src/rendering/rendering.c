/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:54 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 21:35:01 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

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
		if (wall_texture)
			wall_texture = data->map.tex_w;
		// printf("data->map.cur_wall_sprite = %d\n",
		//	data->map.cur_wall_sprite);
	}
	else if (hit.wall_type == DOOR_CLOSED && data->map.tex_door)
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

void	draw_view(t_data *data)
{
	t_ray_hit	hit;
	float		radian;
	int			col;

	col = 0;
	while (col < SCREEN_WIDTH)
	{
		radian = data->player.radian - FOV_HALF + FOV * (col
				/ (float)SCREEN_WIDTH);
		raycast(data, radian, &hit);
		data->player.dist[col] = hit.distance;
		draw_column(data, col, hit);
		col++;
	}
}
