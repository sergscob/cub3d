/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monster.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 20:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 16:55:56 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include <stdlib.h>

void	turn_monster_random(t_monster *monster, int back)
{
	float	angle;

	angle = (float)rand() / (float)RAND_MAX * PI / 2 - PI / 4;
	if (back)
		angle += PI;
	monster->dx = cosf(angle);
	monster->dy = sinf(angle);
	monster->next_turn_time = (float)rand() / (float)RAND_MAX * 20 + 10;
}

static int	can_move_monster(t_data *data, float new_x, float new_y)
{
	int	map_x;
	int	map_y;

	map_x = (int)new_x;
	map_y = (int)new_y;
	if (map_x < 0 || map_x >= data->map.w || map_y < 0 || map_y >= data->map.h)
		return (0);
	if (is_map_wall(&data->map, map_x, map_y))
		return (0);
	return (1);
}

void	update_monster(t_data *data, float delta_time)
{
	t_monster	*monster;
	float		new_x;
	float		new_y;

	monster = &data->map.monster;
	if (!monster->active)
		return ;
	monster->next_turn_time -= delta_time;
	if (monster->next_turn_time <= 0 || (float)rand()
		/ (float)RAND_MAX < MONSTER_TURN_CHANCE)
		turn_monster_random(monster, 0);
	new_x = monster->x + monster->dx * MONSTER_SPEED * delta_time;
	new_y = monster->y + monster->dy * MONSTER_SPEED * delta_time;
	if (can_move_monster(data, new_x, new_y))
	{
		monster->x = new_x;
		monster->y = new_y;
	}
	else
		turn_monster_random(monster, 1);
}

void	draw_monster(t_data *data, int index)
{
	int			sprite_height;
	int			sprite_start;
	int			sprite_end;
	int			y;
	int			texture_x;
	int			texture_y;
	int			color;
	int			x;
	int			x_draw;
	int			sprite_w;
	float		ray_distance;
	t_ray_hit	*hit;
	t_ray_hit	hit_check_wall;
	double		ray_angle;

	hit = data->draw_tab[index]->hit;
	sprite_height = (int)(SCREEN_HEIGHT / hit->distance);
	sprite_start = (SCREEN_HEIGHT - sprite_height) / 2;
	sprite_end = sprite_start + sprite_height;
	sprite_w = sprite_height;
	texture_x = data->map.tex_monster[data->map.cur_wall_sprite]->width / 2;
	x = 0;
	while (x < sprite_w)
	{
		y = sprite_start;
		texture_x = ((float)x / (float)sprite_w)
			* data->map.tex_monster[data->map.cur_wall_sprite]->width;
		x_draw = x - sprite_w / 2 + hit->screen_x;
		if (x_draw >= 0 && x_draw < SCREEN_WIDTH)
		{
			ray_angle = hit->angle_to_monster + atanf((float)(x - sprite_w / 2)
					/ (float)SCREEN_WIDTH / hit->distance);
			raycast(data, ray_angle, &hit_check_wall);
			// printf("angle_to_monster=%f x - sprite_w / 2=%f, distance=%f\n",
			//	angle_to_monster, (float)(x  )/(float)SCREEN_WIDTH, distance);
			ray_distance = hit_check_wall.distance;
			y = sprite_start;
			while (y < sprite_end)
			{
				if (y >= 0 && y < SCREEN_HEIGHT)
				{
					texture_y = (int)(((y - sprite_start)
								/ (float)sprite_height)
							* data->map.tex_monster[data->map.cur_wall_sprite]->height);
					if (texture_y >= 0
						&& texture_y < data->map.tex_monster[data->map.cur_wall_sprite]->height)
					{
						color = get_texture_pixel(data->map.tex_monster[data->map.cur_wall_sprite],
								texture_x, texture_y);
						if ((color & 0x00FFFFFF) != 0)
						{
							if (hit->distance < ray_distance)
								put_pixel(data, x_draw, y + 50, color);
						}
					}
				}
				y++;
			}
		}
		x++;
	}
}

void	calcul_monster(t_data *data, t_ray_hit *hit)
{
	t_monster	*monster;
	float		dx;
	float		dy;
	float		distance;
	float		angle_to_monster;
	float		angle_diff;

	monster = &data->map.monster;
	if (!monster->active || !data->map.tex_monster[0])
		return ;
	dx = monster->x - data->player.x;
	dy = monster->y - data->player.y;
	distance = sqrtf(dx * dx + dy * dy);
	if (distance < 0.1f)
		distance = 0.1f;
	angle_to_monster = atan2f(dy, dx);
	angle_diff = angle_to_monster - data->player.radian;
	if (angle_diff > PI)
		angle_diff -= 2 * PI;
	if (angle_diff < -PI)
		angle_diff += 2 * PI;
	if (fabsf(angle_diff) > 0.4f)
	{
		hit->distance = 0;
		hit->screen_x = 0;
		hit->angle_to_monster = 0;
		return ;
	}
	hit->distance = distance;
	hit->screen_x = (int)((angle_diff / 0.8f + 0.5f) * SCREEN_WIDTH);
	hit->angle_to_monster = angle_to_monster;
	// sprite_height = (int)(SCREEN_HEIGHT / distance);
	// sprite_start = (SCREEN_HEIGHT - sprite_height) / 2;
	// sprite_end = sprite_start + sprite_height;
	// screen_x = (int)((angle_diff / 0.8f + 0.5f) * SCREEN_WIDTH);
	// sprite_w = sprite_height;
	// texture_x = data->map.tex_monster[data->map.cur_wall_sprite]->width / 2;
	// x = 0;
	// while (x < sprite_w)
	// {
	// 	y = sprite_start;
	// 	texture_x = ((float)x / (float)sprite_w)
	// 		* data->map.tex_monster[data->map.cur_wall_sprite]->width;
	// x_draw = x - sprite_w / 2 + screen_x;
	// if (x_draw >= 0 && x_draw < SCREEN_WIDTH)
	// {
	// 	ray_angle = angle_to_monster + atanf((float)(x - sprite_w / 2)
	// 			/ (float)SCREEN_WIDTH / distance);
	// 	raycast(data, ray_angle, &hit);
	// 	// printf("angle_to_monster=%f x - sprite_w / 2=%f, distance=%f\n",
	// 	//	angle_to_monster, (float)(x  )/(float)SCREEN_WIDTH, distance);
	// 	ray_distance = hit.distance;
	// 	y = sprite_start;
	// 	while (y < sprite_end)
	// 	{
	// 		if (y >= 0 && y < SCREEN_HEIGHT)
	// 		{
	// 			texture_y = (int)(((y - sprite_start)
	// 						/ (float)sprite_height)
	// 					* data->map.tex_monster[data->map.cur_wall_sprite]->height);
	// 			if (texture_y >= 0
	// 				&& texture_y < data->map.tex_monster[data->map.cur_wall_sprite]->height)
	// 			{
	// 				color = get_texture_pixel(data->map.tex_monster[data->map.cur_wall_sprite],
	// 						texture_x, texture_y);
	// 				if ((color & 0x00FFFFFF) != 0)
	// 				{
	// 					if (distance < ray_distance)
	// 						put_pixel(data, x_draw, y + 50, color);
	// 				}
	// 			}
	// 		}
	// 		y++;
	// 	}
	// }
	// 	x++;
	// }
}
