/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:54 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 12:33:31 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"


void	put_pixel(t_data *data, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT)
		return ;
	if (x > SCREEN_WIDTH - MINIMAP_W && y < MINIMAP_H)
	 	return ;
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


static void	draw_column(t_data *data, int col, t_ray_hit hit)
{
	int		wall_height;
	int		y;
	int		color;
	int		draw_start;
	int		draw_end;

	if (hit.distance < 1)
		hit.distance = 1;
	wall_height = (int)(SCREEN_HEIGHT / (hit.distance / 1));
	if (wall_height > SCREEN_HEIGHT)
		wall_height = SCREEN_HEIGHT;
	draw_start = (SCREEN_HEIGHT - wall_height) / 2;
	draw_end = draw_start + wall_height;
	if (draw_start < 0)
		draw_start = 0;
	if (draw_end > SCREEN_HEIGHT)
		draw_end = SCREEN_HEIGHT;
	color = get_wall_color(hit.direction);
	/* plafond */
	for (y = 0; y < draw_start; y++)
		put_pixel(data, col, y, data->ceiling_color);
	/* murs */
	for (y = draw_start; y < draw_end; y++)
	{
		// if (hit.distance > 300)
		// 	color = 0x404040;
		// else if (hit.distance > 200)
		// 	color = color & 0x7F7F7F;
		put_pixel(data, col, y, color);
	}
	/* sol */
	for (y = draw_end; y < SCREEN_HEIGHT; y++)
		put_pixel(data, col, y, data->floor_color);
}



void raycast(t_data *data, double angle, t_ray_hit	*hit)
{
    (void )data;
    (void )angle;
    hit->distance = 10;
    hit->direction = 0;
}

void	draw_view(t_data *data)
{
	t_ray_hit	hit;
	float		angle;
	int			col;
	float		fov_half;

	fov_half = 0.4;
	col = 0;
	while (col < SCREEN_WIDTH)
	{
		angle = data->player_data.radian - fov_half + (fov_half * 2) * 
			(col / (float)SCREEN_WIDTH);
		raycast(data, angle, &hit);
		draw_column(data, col, hit);
		col++;
	}
}



