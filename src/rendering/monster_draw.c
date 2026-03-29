/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monster_draw.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 14:30:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/03/29 17:59:03 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void calculate_monster_screen_pos(t_data* data, t_monster* monster,
										 t_sprite_draw* draw) {
	float dx;
	float dy;
	float radian_to_monster;

	dx = monster->x - data->entities.player.x;
	dy = monster->y - data->entities.player.y;
	radian_to_monster = atan2f(dy, dx);
	draw->radian_diff = radian_to_monster - data->entities.player.radian;
	while (draw->radian_diff > PI) draw->radian_diff -= 2 * PI;
	while (draw->radian_diff < -PI) draw->radian_diff += 2 * PI;
	draw->screen_x = (int)((draw->radian_diff / FOV + 0.5f) * SCREEN_WIDTH);
}

static void draw_sprite_pixel(t_data* data, t_sprite_draw* draw, int y_draw,
							  int texture_x) {
	int texture_y;
	int color;
	t_texture** monster_sprite;
	int cur_wall_sprite;

	monster_sprite = data->assets.monster_sprites;
	cur_wall_sprite = data->animation.cur_wall_sprite;
	texture_y = (int)(((float)(y_draw - draw->sprite_start) /
					   (float)draw->sprite_height) *
					  monster_sprite[cur_wall_sprite]->height);
	if (texture_y >= 0 && texture_y < monster_sprite[cur_wall_sprite]->height) {
		color = get_texture_pixel(monster_sprite[cur_wall_sprite], texture_x,
								  texture_y);
		if ((color & 0x00FFFFFF) != 0)
			put_pixel(data, draw->x_draw, y_draw, color);
	}
}

static void draw_sprite_column(t_data* data, t_sprite_draw* draw) {
	int y;
	int texture_x;
	float wall_distance;
	t_texture** monster_sprite;

	monster_sprite = data->assets.monster_sprites;
	wall_distance = data->entities.player.dist[draw->x_draw];
	if (draw->distance > wall_distance) return;
	texture_x = (int)(((float)draw->x / (float)draw->sprite_w) *
					  monster_sprite[data->animation.cur_wall_sprite]->width);
	if (texture_x >= monster_sprite[data->animation.cur_wall_sprite]->width)
		texture_x = monster_sprite[data->animation.cur_wall_sprite]->width - 1;
	y = draw->sprite_start;
	while (y < draw->sprite_end) {
		if (y >= 0 && y < SCREEN_HEIGHT)
			draw_sprite_pixel(data, draw, y, texture_x);
		y++;
	}
}

void draw_single_monster(t_data* data, t_monster* monster, float distance) {
	t_sprite_draw draw;

	calculate_monster_screen_pos(data, monster, &draw);
	if (fabsf(draw.radian_diff) > FOV * 0.6f) return;
	if (distance < 0.1f) distance = 0.1f;
	draw.distance = distance;
	draw.sprite_height = (int)(SCREEN_HEIGHT / distance);
	if (draw.sprite_height > SCREEN_HEIGHT * 2)
		draw.sprite_height = SCREEN_HEIGHT * 2;
	draw.sprite_start = (SCREEN_HEIGHT - draw.sprite_height) / 2;
	draw.sprite_end = draw.sprite_start + draw.sprite_height;
	draw.sprite_w = draw.sprite_height;
	draw.x = 0;
	while (draw.x < draw.sprite_w) {
		draw.x_draw = draw.x - draw.sprite_w / 2 + draw.screen_x;
		if (draw.x_draw >= 0 && draw.x_draw < SCREEN_WIDTH)
			draw_sprite_column(data, &draw);
		draw.x++;
	}
}
