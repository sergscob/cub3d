/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 14:18:26 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 14:25:51 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	init_hook_mlx(t_data *data)
{
	mlx_hook(data->renderer.win, 2, 1L << 0, key_press, data);
	mlx_hook(data->renderer.win, 3, 1L << 1, key_release, data);
	mlx_hook(data->renderer.win, 6, 1L << 6 | 1L << 2, mouse_hook, data);
	mlx_mouse_hook(data->renderer.win, mouse_bouton_hook, data);
	mlx_hook(data->renderer.win, 17, 17, close_game, data);
	mlx_mouse_hide(data->renderer.mlx, data->renderer.win);
	mlx_loop_hook(data->renderer.mlx, game_loop, data);
}

t_bool	init_mlx(t_data *data)
{
	data->renderer.mlx = mlx_init();
	if (!data->renderer.mlx)
		return (close_game(data), FAIL);
	data->renderer.win = mlx_new_window(data->renderer.mlx, SCREEN_WIDTH,
			SCREEN_HEIGHT, "cub3d");
	if (!data->renderer.win)
		return (close_game(data), FAIL);
	data->renderer.img = mlx_new_image(data->renderer.mlx, SCREEN_WIDTH,
			SCREEN_HEIGHT);
	if (!data->renderer.img)
		return (close_game(data), FAIL);
	data->renderer.addr = mlx_get_data_addr(data->renderer.img,
			&data->renderer.bits_per_pixel, &data->renderer.line_length,
			&data->renderer.endian);
	if (!data->renderer.addr)
		return (close_game(data), FAIL);
	if (!load_all_textures(data))
		return (close_game(data), FAIL);
	init_hook_mlx(data);
	return (SUCCESS);
}
