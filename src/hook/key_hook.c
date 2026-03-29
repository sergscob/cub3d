/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:47 by dgibrat           #+#    #+#             */
/*   Updated: 2026/03/29 20:58:16 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int key_press(int key, t_data* data) {
	data->input.key[key] = 1;
	if (key == L_KEY) {
		data->input.mouse_lock = !data->input.mouse_lock;
		data->input.mouse_initialized = 0;
	}
	if (key == ESC_KEY) close_game(data);
	if (key == E_KEY) toggle_door(data);
	return (0);
}

int key_release(int key, t_data* data) {
	data->input.key[key] = 0;
	return (0);
}

int mouse_hook(int x, int y, t_data* data) {
	int delta_x;

	(void)y;
	if (!data->input.mouse_lock) {
		data->input.mouse_initialized = 0;
		return (0);
	}
	if (!data->input.mouse_initialized) {
		data->input.mouse_last_x = x;
		data->input.mouse_initialized = 1;
		return (0);
	}
	delta_x = x - data->input.mouse_last_x;
	data->input.mouse_last_x = x;
	if (delta_x > 200 || delta_x < -200) return (0);
	if (delta_x < 0)
		turn_player_left(data, (float)(-delta_x) * 0.002f);
	else if (delta_x > 0)
		turn_player_right(data, (float)delta_x * 0.002f);
	return (0);
}

int mouse_bouton_hook(int bouton, int x, int y, t_data* data) {
	(void)x;
	(void)y;
	if (bouton == 1) player_attack(data);
	return (0);
}
