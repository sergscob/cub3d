/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 18:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/28 18:00:00 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	get_door_in_front(t_data *data, int *door_x, int *door_y)
{
	int		check_x;
	int		check_y;
	float	distance;

	*door_x = -1;
	*door_y = -1;

	distance = 1.0f;
	check_x = (int)(data->player.x + data->player.dx * distance);
	check_y = (int)(data->player.y + data->player.dy * distance);

	if (check_x < 0 || check_x >= data->map.w || 
		check_y < 0 || check_y >= data->map.h)
		return ;

	if (data->map.mp[check_y][check_x] == DOOR_CLOSED ||
		data->map.mp[check_y][check_x] == DOOR_OPEN)
	{
		*door_x = check_x;
		*door_y = check_y;
	}
}

void	toggle_door(t_data *data)
{
	int	door_x;
	int	door_y;

	get_door_in_front(data, &door_x, &door_y);

	if (door_x == -1 || door_y == -1)
		return ;

	if (data->map.mp[door_y][door_x] == DOOR_CLOSED)
	{
		data->map.mp[door_y][door_x] = DOOR_OPEN;
		ft_printf("Door opened at (%d, %d)\n", door_x, door_y);
	}
	else if (data->map.mp[door_y][door_x] == DOOR_OPEN)
	{
		data->map.mp[door_y][door_x] = DOOR_CLOSED;
		ft_printf("Door closed at (%d, %d)\n", door_x, door_y);
	}
}

void	draw_door_column(t_data *data, int col, t_ray_hit hit)
{
	int			wall_height;
	int			y;
	int			color;
	int			mur_start;
	int			mur_end;
	int			texture_x;
	int			texture_y;
	t_texture	*door_texture;

	if (hit.distance < 0.05)
		hit.distance = 0.05;

	wall_height = (int)(SCREEN_HEIGHT / (hit.distance / 1));
	if (wall_height > SCREEN_HEIGHT)
		wall_height = SCREEN_HEIGHT;

	mur_start = (SCREEN_HEIGHT - wall_height) / 2;
	mur_end = mur_start + wall_height;
	if (mur_start < 0)
		mur_start = 0;
	if (mur_end > SCREEN_HEIGHT)
		mur_end = SCREEN_HEIGHT;

	door_texture = data->map.tex_door;
	if (!door_texture)
		return ;

	for (y = 0; y < mur_start; y++)
		put_pixel(data, col, y, data->map.ceiling_color);

	for (y = mur_start; y < mur_end; y++)
	{
		texture_x = (int)((hit.hit_x - (int)hit.hit_x) * door_texture->width);
		texture_y = (int)(((y - mur_start) / (float)wall_height) * door_texture->height);
		
		color = get_texture_pixel(door_texture, texture_x, texture_y);
		put_pixel(data, col, y, color);
	}

	for (y = mur_end; y < SCREEN_HEIGHT; y++)
		put_pixel(data, col, y, data->map.floor_color);
}
