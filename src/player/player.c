/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:52 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/27 16:18:50 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	move_player(t_data *data, float delta_time)
{
	int	was_moving = 0;

	if (data->key[UP_ARROW])
	{
		move_player_forward(data, delta_time);
		was_moving = 1;
	}
	if (data->key[DOWN_ARROW])
	{
		move_player_backward(data, delta_time);
		was_moving = 1;
	}
	if (data->key[LEFT_ARROW])
		turn_player_left(data, delta_time);
	if (data->key[RIGHT_ARROW])
		turn_player_right(data, delta_time);

	set_player_moving_state(data, was_moving);
}