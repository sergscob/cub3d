/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:54 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 16:52:43 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	draw_column(t_data *data)
{
	int			wall_height;
	int			y;
	int			color;
	int			mur_start;
	int			mur_end;
	int			texture_x;
	int			texture_y;
	t_texture	*wall_texture;
	int			i;
	t_ray_hit	*hit;

	i = 0;
	while (i < data->size_draw_tab)
	{
		hit = data->draw_tab[i]->hit;
		if (data->draw_tab[i]->type == 'W')
		{
			if (hit->distance < 0.05)
				hit->distance = 0.05;
			wall_height = (int)(SCREEN_HEIGHT / (hit->distance / 1));
			// if (wall_height > SCREEN_HEIGHT)
			// 	return ;
			mur_start = (SCREEN_HEIGHT - wall_height) / 2;
			mur_end = mur_start + wall_height;
			// if (mur_start < 0)
			// 	return ;
			// if (mur_end > SCREEN_HEIGHT)
			// 	return ;
			if (hit->wall_type == WALL_SPRITE)
			{
				wall_texture = get_animated_sprite(data->map.wall_sprites,
						data->map.cur_wall_sprite);
				// printf("data->map.cur_wall_sprite = %d\n",
				//	data->map.cur_wall_sprite);
			}
			else if (hit->wall_type == DOOR_CLOSED)
				wall_texture = data->map.tex_door;
			else if (hit->direction == NORTH)
				wall_texture = data->map.tex_n;
			else if (hit->direction == SOUTH)
				wall_texture = data->map.tex_s;
			else if (hit->direction == EAST)
				wall_texture = data->map.tex_e;
			else
				wall_texture = data->map.tex_w;
			/* plafond */
			y = 0;
			while (y < mur_start)
				put_pixel(data, data->draw_tab[i]->col, y++,
					data->map.ceiling_color);
			y = mur_start;
			while (y < mur_end)
			{
				if (y > SCREEN_HEIGHT || y < 0)
				{
					y++;
					continue ;
				}
				if (hit->direction == NORTH || hit->direction == SOUTH)
					texture_x = (int)((hit->hit_x - (int)hit->hit_x)
							* wall_texture->width);
				else
					texture_x = (int)((hit->hit_y - (int)hit->hit_y)
							* wall_texture->width);
				texture_y = (int)(((y - mur_start) / (float)wall_height)
						* wall_texture->height);
				color = get_texture_pixel(wall_texture, texture_x, texture_y);
				put_pixel(data, data->draw_tab[i]->col, y, color);
				y++;
			}
			/* sol */
			y = mur_end;
			while (y < SCREEN_HEIGHT)
				put_pixel(data, data->draw_tab[i]->col, y++,
					data->map.floor_color);
		}
		else if (data->draw_tab[i]->hit->screen_x > 0
			&& data->draw_tab[i]->hit->screen_x < SCREEN_WIDTH)
			draw_monster(data, i);
		i++;
	}
}

void	sort_draw_tab(t_draw **draw_tab, size_t size)
{
	size_t	i;
	size_t	j;
	t_draw	*tmp;

	i = 0;
	while (i < size - 1)
	{
		j = 0;
		while (j < size - i - 1)
		{
			if (draw_tab[j]->hit->distance < draw_tab[j + 1]->hit->distance)
			{
				tmp = draw_tab[j];
				draw_tab[j] = draw_tab[j + 1];
				draw_tab[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

void	calcul_view(t_data *data)
{
	float	radian;
	int		col;
	float	fov_half;

	fov_half = 0.4f;
	col = 0;
	while (col < SCREEN_WIDTH)
	{
		radian = data->player.radian - fov_half + (fov_half * 2.0f) * (col
				/ (float)SCREEN_WIDTH);
		raycast(data, radian, data->draw_tab[col]->hit);
		data->draw_tab[col]->type = 'W';
		data->draw_tab[col]->col = col;
		col++;
	}
	calcul_monster(data, data->draw_tab[col]->hit);
	data->draw_tab[col]->type = 'M';
	data->draw_tab[col]->col = col;
	sort_draw_tab(data->draw_tab, data->size_draw_tab);
	draw_column(data);
}
