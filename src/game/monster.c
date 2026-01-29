/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monster.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 20:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 22:02:40 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include <stdlib.h>

void	turn_monster_random(t_monster *monster, int back)
{
	float	angle;

	angle = (float)rand() / (float)RAND_MAX * PI_2 - PI / 4;
	if (back)
		angle += PI;
	monster->dx = cosf(angle);
	monster->dy = sinf(angle);
	monster->next_turn_time = (float)rand() / (float)RAND_MAX * 20 + 10;
}

static int	can_move_monster(t_data *data, float new_x, float new_y)
{
	if (new_x < MONSTER_RADIUS || new_y < MONSTER_RADIUS || new_x >= data->map.w
		- MONSTER_RADIUS || new_y >= data->map.h - MONSTER_RADIUS)
		return (0);
	if (is_map_wall(&data->map, (int)(new_x - MONSTER_RADIUS), (int)(new_y)))
		return (0);
	if (is_map_wall(&data->map, (int)(new_x + MONSTER_RADIUS), (int)(new_y)))
		return (0);
	if (is_map_wall(&data->map, (int)(new_x), (int)(new_y - MONSTER_RADIUS)))
		return (0);
	if (is_map_wall(&data->map, (int)(new_x), (int)(new_y + MONSTER_RADIUS)))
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

void	draw_monster(t_data *data)
{
	t_monster	*monster;
	float		dx;
	float		dy;
	float		distance;
	float		angle_to_monster;
	float		angle_diff;
	int			screen_x;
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
	float		wall_distance;

	// float		camera_x;
	// t_ray_hit	hit;
	// double		ray_angle;
	monster = &data->map.monster;
	if (!monster->active || !data->map.monster_sprites[0]
		|| !data->map.monster_sprites[1] || !data->map.monster_sprites[2]
		|| !data->map.monster_sprites[3])
		return ;
	dx = monster->x - data->player.x;
	dy = monster->y - data->player.y;
	distance = sqrtf(dx * dx + dy * dy);
	if (distance < 0.1f)
		distance = 0.1f;
	angle_to_monster = atan2f(dy, dx);
	angle_diff = angle_to_monster - data->player.radian;
	/* нормализация угла */
	while (angle_diff > PI)
		angle_diff -= 2 * PI;
	while (angle_diff < -PI)
		angle_diff += 2 * PI;
	/* FIX 1: корректный FOV */
	if (fabsf(angle_diff) > FOV * 0.5f)
		return ;
	sprite_height = (int)(SCREEN_HEIGHT / distance);
	if (sprite_height > SCREEN_HEIGHT * 2) // FIX 2: ограничение
		sprite_height = SCREEN_HEIGHT * 2;
	sprite_start = (SCREEN_HEIGHT - sprite_height) / 2;
	sprite_end = sprite_start + sprite_height;
	/* позиция на экране */
	screen_x = (int)((angle_diff / FOV + 0.5f) * SCREEN_WIDTH);
	sprite_w = sprite_height;
	x = 0;
	while (x < sprite_w)
	{
		x_draw = x - sprite_w / 2 + screen_x;
		if (x_draw >= 0 && x_draw < SCREEN_WIDTH)
		{
			/* FIX 3: ray_angle считается от экранной колонки */
			// camera_x = 2.0f * x_draw / (float)SCREEN_WIDTH - 1.0f;
			// ray_angle = data->player.radian + camera_x * (FOV / 2.0f);
			// raycast(data, ray_angle, &hit);
			wall_distance = data->player.dist[x_draw];
			if (distance > wall_distance)
			{
				x++;
				y++;
				continue ;
			}
			/* FIX 4: корректный texture_x + clamp */
			texture_x = (int)(((float)x / (float)sprite_w)
					* data->map.monster_sprites[data->map.cur_wall_sprite]->width);
			if (texture_x >= data->map.monster_sprites[data->map.cur_wall_sprite]->width)
				texture_x = data->map.monster_sprites[data->map.cur_wall_sprite]->width
					- 1;
			y = sprite_start;
			while (y < sprite_end)
			{
				if (y < 0 && y > SCREEN_HEIGHT)
				{
					y++;
					continue ;
				}
				texture_y = (int)(((float)(y - sprite_start)
							/ (float)sprite_height)
						* data->map.monster_sprites[data->map.cur_wall_sprite]->height);
				if (texture_y >= 0
					&& texture_y < data->map.monster_sprites[data->map.cur_wall_sprite]->height)
				{
					color = get_texture_pixel(data->map.monster_sprites[data->map.cur_wall_sprite],
							texture_x, texture_y);
					if ((color & 0x00FFFFFF) != 0)
						put_pixel(data, x_draw, y, color);
				}
				y++;
			}
		}
		x++;
	}
}
