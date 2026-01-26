/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:52 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 12:45:27 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	init_player(t_player *player_data, int pos_x, int pos_y)
{
	player_data->x = pos_x;
	player_data->y = pos_y;
	player_data->radian = 1;
	player_data->dx = 4;
	player_data->dy = 4;
}

void	move_player(t_data *data)
{
	if (data->key[UP_ARROW])
		move_player_forward(data);
	if (data->key[DOWN_ARROW])
		move_player_backward(data);
	if (data->key[LEFT_ARROW])
		turn_player_left(data);
	if (data->key[RIGHT_ARROW])
		turn_player_right(data);
}