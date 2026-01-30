/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 14:57:54 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 15:35:52 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	init_ray_delta(t_raycast_data *ray, float dir_x, float dir_y)
{
	if (dir_x == 0.0f)
		ray->delta_dist_x = __FLT_MAX__;
	else
		ray->delta_dist_x = fabsf(1 / dir_x);
	if (dir_y == 0.0f)
		ray->delta_dist_y = __FLT_MAX__;
	else
		ray->delta_dist_y = fabsf(1 / dir_y);
}

static void	init_ray_step(t_raycast_data *ray, t_player *player)
{
	if (ray->dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (player->x - ray->map_x) * ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1.0 - player->x) * ray->delta_dist_x;
	}
	if (ray->dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (player->y - ray->map_y) * ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1.0 - player->y) * ray->delta_dist_y;
	}
}

static void	perform_dda(t_data *data, t_raycast_data *ray)
{
	while (!is_map_wall(&data->map, ray->map_x, ray->map_y))
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
	}
}

static void	calculate_hit_distance(t_data *data, t_raycast_data *ray,
		t_ray_hit *hit)
{
	if (ray->side == 0)
	{
		hit->distance = (ray->map_x - data->entities.player.x + (1
					- ray->step_x) / 2) / ray->dir_x;
		if (ray->step_x > 0)
			hit->direction = EAST;
		else
			hit->direction = WEST;
		hit->hit_y = data->entities.player.y + hit->distance * ray->dir_y;
	}
	else
	{
		hit->distance = (ray->map_y - data->entities.player.y + (1
					- ray->step_y) / 2) / ray->dir_y;
		if (ray->step_y > 0)
			hit->direction = SOUTH;
		else
			hit->direction = NORTH;
		hit->hit_x = data->entities.player.x + hit->distance * ray->dir_x;
	}
}

void	raycast(t_data *data, float radian, t_ray_hit *hit)
{
	t_raycast_data	ray;
	float			radian_diff;

	ray.dir_x = fast_cos(data, radian);
	ray.dir_y = fast_sin(data, radian);
	ray.map_x = (int)data->entities.player.x;
	ray.map_y = (int)data->entities.player.y;
	radian = normalize_radian(radian);
	radian_diff = normalize_radian(data->entities.player.radian - radian);
	ray.side = 0;
	init_ray_delta(&ray, ray.dir_x, ray.dir_y);
	init_ray_step(&ray, &data->entities.player);
	perform_dda(data, &ray);
	hit->wall_type = get_map_value(&data->map, ray.map_x, ray.map_y);
	calculate_hit_distance(data, &ray, hit);
	hit->distance *= fast_cos(data, radian_diff);
}
