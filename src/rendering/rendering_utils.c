/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:24:46 by dgibrat           #+#    #+#             */
/*   Updated: 2026/03/29 17:59:03 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void put_pixel(t_data* data, int x, int y, int color) {
	char* dst;

	if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) return;
	dst = data->renderer.addr + (y * data->renderer.line_length +
								 x * (data->renderer.bits_per_pixel / 8));
	*(unsigned int*)dst = color;
}

int get_wall_color(t_direction direction) {
	if (direction == NORTH)
		return (0xFF0000);
	else if (direction == SOUTH)
		return (0x00FF00);
	else if (direction == EAST)
		return (0x0000FF);
	else
		return (0xFFFF00);
}

t_texture* get_wall_texture(t_data* data, t_ray_hit hit) {
	t_texture* wall_texture;

	if (hit.wall_type == WALL_SPRITE) {
		wall_texture = get_animated_sprite(data->assets.wall_sprites,
										   data->animation.cur_wall_sprite);
		if (!wall_texture) wall_texture = data->assets.tex_w;
	} else if (hit.wall_type == DOOR_CLOSED && data->assets.tex_door)
		wall_texture = data->assets.tex_door;
	else if (hit.direction == NORTH)
		wall_texture = data->assets.tex_n;
	else if (hit.direction == SOUTH)
		wall_texture = data->assets.tex_s;
	else if (hit.direction == EAST)
		wall_texture = data->assets.tex_e;
	else
		wall_texture = data->assets.tex_w;
	return (wall_texture);
}

int calculate_texture_x(t_ray_hit hit, t_texture* wall_texture) {
	int texture_x;

	if (hit.direction == NORTH || hit.direction == SOUTH)
		texture_x = (int)((hit.hit_x - (int)hit.hit_x) * wall_texture->width);
	else
		texture_x = (int)((hit.hit_y - (int)hit.hit_y) * wall_texture->width);
	return (texture_x);
}
