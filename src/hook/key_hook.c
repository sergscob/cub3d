/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:47 by dgibrat           #+#    #+#             */
/*   Updated: 2026/02/03 19:20:38 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	key_press(int key, t_data *data)
{
	data->input.key[key] = 1;
	if (key == L_KEY)
		data->input.mouse_lock = !data->input.mouse_lock;
	if (key == ESC_KEY)
		close_game(data);
	if (key == E_KEY)
		toggle_door(data);
	return (0);
}

int	key_release(int key, t_data *data)
{
	data->input.key[key] = 0;
	return (0);
}

int	mouse_hook(int x, int y, t_data *data)
{
	int	center_x;
	int	center_y;

	(void)y;
	center_x = SCREEN_WIDTH / 2;
	center_y = SCREEN_HEIGHT / 2;
	if (!data->input.mouse_lock)
		return (0);
	if (x < center_x)
		turn_player_left(data, 0.004);
	else if (x > center_x)
		turn_player_right(data, 0.004);
	if (x != center_x)
		mlx_mouse_move(data->renderer.mlx, data->renderer.win, center_x,
			center_y);
	return (0);
}

int	mouse_bouton_hook(int bouton, int x, int y, t_data *data)
{
	(void)x;
	(void)y;
	if (bouton == 1)
		player_attack(data);
	return (0);
}
