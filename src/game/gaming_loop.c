/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaming_loop.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:14:45 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 16:07:37 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	game_loop(t_data *data)
{
	char	*string_fps;
	float	delta_time;

	delta_time = get_delta_time();
	move_player(data, delta_time);
	update_monster(data, delta_time);
	draw_view(data);
	draw_monster(data);
	draw_map(data);
	update_weapon_animation(data, delta_time);
	update_sprite_animation(data);
	draw_player(data);
	mlx_put_image_to_window(data->renderer.mlx, data->renderer.win,
		data->renderer.img, 0, 0);
	string_fps = get_fps(data);
	if (string_fps)
		(mlx_string_put(data->renderer.mlx, data->renderer.win, 2, 10,
				0x00FFFFFF, string_fps), ft_free_malloc(string_fps));
	if (data->assets.tex_player_minimap)
		mlx_put_image_to_window(data->renderer.mlx, data->renderer.win,
			data->assets.tex_player_minimap->img, MINIMAP_SIZE / 2 - 10,
			SCREEN_HEIGHT - 10 - MINIMAP_SIZE / 2);
	return (1);
}
