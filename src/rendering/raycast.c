/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 14:57:54 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 15:19:27 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	raycast(t_data *data, float radian, t_ray_hit *hit)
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
		delta_dist_x = fabsf(1 / dir_x);
	if (dir_y == 0.0f)
		delta_dist_y = __FLT_MAX__;
	else
		delta_dist_y = fabsf(1 / dir_y);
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
