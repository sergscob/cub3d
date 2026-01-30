/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:54 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 15:35:46 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	draw_ceiling(t_data *data, int col, int mur_start)
{
	int	y;

	y = 0;
	while (y < mur_start)
		put_pixel(data, col, y++, data->map.ceiling_color);
}

static void	draw_wall(t_data *data, int col, t_wall_draw *draw)
{
	int	y;
	int	texture_x;
	int	texture_y;
	int	color;

	texture_x = calculate_texture_x(draw->hit, draw->wall_texture);
	y = draw->mur_start;
	while (y < draw->mur_end)
	{
		if (y > SCREEN_HEIGHT || y < 0)
		{
			y++;
			continue ;
		}
		texture_y = (int)(((y - draw->mur_start) / (float)draw->wall_height)
				* draw->wall_texture->height);
		color = get_texture_pixel(draw->wall_texture, texture_x, texture_y);
		put_pixel(data, col, y, color);
		y++;
	}
}

static void	draw_floor(t_data *data, int col, int mur_end)
{
	int	y;

	y = mur_end;
	while (y < SCREEN_HEIGHT)
		put_pixel(data, col, y++, data->map.floor_color);
}

void	draw_column(t_data *data, int col, t_ray_hit hit)
{
	t_wall_draw	draw;

	if (hit.distance < 0.05)
		hit.distance = 0.05;
	draw.wall_height = (int)(SCREEN_HEIGHT / (hit.distance / 1));
	draw.mur_start = (SCREEN_HEIGHT - draw.wall_height) / 2;
	draw.mur_end = draw.mur_start + draw.wall_height;
	draw.wall_texture = get_wall_texture(data, hit);
	draw.hit = hit;
	draw_ceiling(data, col, draw.mur_start);
	draw_wall(data, col, &draw);
	draw_floor(data, col, draw.mur_end);
}

void	draw_view(t_data *data)
{
	t_ray_hit	hit;
	float		radian;
	int			col;

	col = 0;
	while (col < SCREEN_WIDTH)
	{
		radian = data->entities.player.radian - FOV_HALF + FOV * (col
				/ (float)SCREEN_WIDTH);
		raycast(data, radian, &hit);
		data->entities.player.dist[col] = hit.distance;
		draw_column(data, col, hit);
		col++;
	}
}
