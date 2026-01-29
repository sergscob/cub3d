/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monster.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 20:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/28 20:00:00 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include <stdlib.h>

static float	random_float(void)
{
	return ((float)rand() / (float)RAND_MAX);
}

static void	turn_monster_random(t_monster *monster)
{
	float	angle;
	
	angle = random_float() * 2.0f * PI;
	monster->dx = cosf(angle);
	monster->dy = sinf(angle);
	monster->next_turn_time = random_float() * 3.0f + 1.0f;
}

void	init_monster(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < data->map.h)
	{
		x = 0;
		while (x < data->map.w)
		{
			if (data->map.mp[y][x] == 'M')
			{
				data->map.monster.x = x + 0.5f;
				data->map.monster.y = y + 0.5f;
				data->map.monster.dx = 1.0f;
				data->map.monster.dy = 0.0f;
				data->map.monster.next_turn_time = random_float() * 3.0f;
				data->map.monster.active = 1;
				data->map.mp[y][x] = '0';
				turn_monster_random(&data->map.monster);
				return ;
			}
			x++;
		}
		y++;
	}
	data->map.monster.active = 0;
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
	if (monster->next_turn_time <= 0 || random_float() < MONSTER_TURN_CHANCE)
		turn_monster_random(monster);
	
	new_x = monster->x + monster->dx * MONSTER_SPEED * delta_time;
	new_y = monster->y + monster->dy * MONSTER_SPEED * delta_time;
	
	if (can_move_monster(data, new_x, new_y))
	{
		monster->x = new_x;
		monster->y = new_y;
	}
	else
		turn_monster_random(monster);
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
	
	while (angle_diff > PI)
		angle_diff -= 2 * PI;
	while (angle_diff < -PI)
		angle_diff += 2 * PI;

	// printf("monster draw andge %f\n", angle_diff);
		
	if (fabsf(angle_diff) > 0.4f)
		return ;
	
	sprite_height = (int)(SCREEN_HEIGHT / distance);
	sprite_start = (SCREEN_HEIGHT - sprite_height) / 2;
	sprite_end = sprite_start + sprite_height;
	
	screen_x = (int)((angle_diff / 0.8f + 0.5f) * SCREEN_WIDTH);
	
	int sprite_w = sprite_height;
	texture_x = data->map.tex_monster[data->map.cur_wall_sprite]->width / 2;
	int x;
	for (x = 0; x < sprite_w ; x++)
	{
		y = sprite_start;
		texture_x = ((float)x / (float)sprite_w) * data->map.tex_monster[data->map.cur_wall_sprite]->width  ;
		int x_draw =  x - sprite_w/2 + screen_x;
		// printf("monster draw y=%d texture_x= %d screen_x=%d\n", y, texture_x, x_draw);
		while (y < sprite_end)
		{
			if (y >= 0 && y < SCREEN_HEIGHT && screen_x >= 0 && screen_x < SCREEN_WIDTH)
			{
				texture_y = (int)(((y - sprite_start) / (float)sprite_height) 
							* data->map.tex_monster[data->map.cur_wall_sprite]->height);
				if (texture_y >= 0 && texture_y < data->map.tex_monster[data->map.cur_wall_sprite]->height)
				{
					color = get_texture_pixel(data->map.tex_monster[data->map.cur_wall_sprite], texture_x, texture_y);
					if ((color & 0x00FFFFFF) != 0)
						put_pixel(data, x_draw, y+50, color);
				}
			}
			y++;
		}
	}
}
