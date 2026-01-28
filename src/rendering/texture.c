/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 18:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/27 23:26:17 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	get_texture_pixel(t_texture *tex, int x, int y)
{
	char			*dst;
	unsigned int	color;

	if (!tex || x < 0 || x > tex->width || y < 0 || y > tex->height)
		return (0xAA0000);
	dst = tex->addr + (y * tex->line_length + x * (tex->bits_per_pixel / 8));
	color = *(unsigned int *)dst;
	return (color);
}

t_texture	*get_animated_sprite(t_texture **sprites, int frame, int frames_count)
{
	int	current_frame;

	if (!sprites || frames_count <= 0)
		return (NULL);
	current_frame = (frame ) % frames_count;
	return (sprites[current_frame]);
}

void	draw_sprite_column(t_data *data, int col, t_ray_hit hit)
{
	int			wall_height;
	int			y;
	int			color;
	int			mur_start;
	int			mur_end;
	int			texture_x;
	int			texture_y;
	t_texture	*sprite_texture;

	if (hit.distance < 1)
		hit.distance = 1;
	
	wall_height = (int)(SCREEN_HEIGHT / (hit.distance / 1));
	if (wall_height > SCREEN_HEIGHT)
		wall_height = SCREEN_HEIGHT;
	
	mur_start = (SCREEN_HEIGHT - wall_height) / 2;
	mur_end = mur_start + wall_height;
	if (mur_start < 0)
		mur_start = 0;
	if (mur_end > SCREEN_HEIGHT)
		mur_end = SCREEN_HEIGHT;
	
	sprite_texture = get_animated_sprite(data->map.wall_sprites, 
										data->map.cur_wall_sprite,
										SPRITE_FRAMES_COUNT);
	
	if (!sprite_texture)
		return ;
	
	y = 0;
	while(y < mur_start)
		put_pixel(data, col, y++, data->map.ceiling_color);
	
	y = mur_start;
	while(y < mur_end)
	{
		texture_x = (int)((hit.hit_x - (int)hit.hit_x) * sprite_texture->width);
		
		texture_y = (int)(((y - mur_start) / (float)wall_height) * sprite_texture->height);
		
		color = get_texture_pixel(sprite_texture, texture_x, texture_y);
		
		put_pixel(data, col, y, color);
		y++;
	}
	
	y = mur_end;
	while(y < SCREEN_HEIGHT)
		put_pixel(data, col, y++, data->map.floor_color);
}
