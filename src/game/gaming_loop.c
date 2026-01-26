/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gaming_loop.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:14:45 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 13:35:45 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	game_loop(t_data *data)
{
	char *fps;

	move_player(data);
	draw_map(*data);
	draw_vision(*data);
	mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
	fps = get_fps();
	if (fps)
		mlx_string_put(data->mlx, data->win, 2, 10, 0x00FFFFFF, fps);
	return (1);
}