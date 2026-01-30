/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_view.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 11:38:07 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 15:30:35 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static long	get_current_time_ms(void)
{
	struct timeval	current_time;

	gettimeofday(&current_time, NULL);
	return ((current_time.tv_sec * 1000) + (current_time.tv_usec / 1000));
}

static t_texture	*get_weapon_texture(t_data *data, long current_ms)
{
	if (current_ms < data->animation.attack_end_time
		&& data->assets.tex_weapon_attack)
		return (data->assets.tex_weapon_attack);
	return (data->assets.tex_weapon);
}

static void	draw_weapon_pixel(t_data *data, t_texture *weapon_tex, int x, int y)
{
	unsigned int	color;
	int				screen_x;
	int				screen_y;

	color = get_texture_pixel(weapon_tex, x, y);
	if (color == 0x007E5B77)
		return ;
	screen_x = SCREEN_WIDTH - weapon_tex->width + x;
	screen_y = SCREEN_HEIGHT - weapon_tex->height + y
		+ data->animation.weapon_offset + 10;
	put_pixel(data, screen_x, screen_y, color);
}

static void	render_weapon(t_data *data, t_texture *weapon_tex)
{
	int	x;
	int	y;

	y = 10;
	while (y < weapon_tex->height)
	{
		x = 10;
		while (x < weapon_tex->width)
		{
			draw_weapon_pixel(data, weapon_tex, x, y);
			x++;
		}
		y++;
	}
}

void	draw_player(t_data *data)
{
	t_texture	*weapon_tex;
	long		current_ms;

	current_ms = get_current_time_ms();
	weapon_tex = get_weapon_texture(data, current_ms);
	if (!weapon_tex)
		return ;
	render_weapon(data, weapon_tex);
}
