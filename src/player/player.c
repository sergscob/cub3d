/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:52 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 12:11:25 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	move_player(t_data *data, float delta_time)
{
	if (data->key[UP_ARROW] || data->key[W_KEY])
		move_player_forward(data, delta_time);
	if (data->key[DOWN_ARROW] || data->key[S_KEY])
		move_player_backward(data, delta_time);
	if (data->key[A_KEY])
		move_player_left(data, delta_time);
	if (data->key[D_KEY])
		move_player_right(data, delta_time);
	if (data->key[LEFT_ARROW])
		turn_player_left(data, delta_time);
	if (data->key[RIGHT_ARROW])
		turn_player_right(data, delta_time);
	data->is_moving = (data->key[UP_ARROW] || data->key[W_KEY]
			|| data->key[DOWN_ARROW] || data->key[S_KEY] || data->key[A_KEY]
			|| data->key[D_KEY]);
}

int	set_player_position(t_data *data, char cardinal, int x, int y)
{
	if (data->player.x > 0)
		return (ft_printf("Error\nMultiple players\n"), 0);
	if (cardinal == 'N')
		data->player.radian = 3 * PI / 2;
	if (cardinal == 'E')
		data->player.radian = 0;
	if (cardinal == 'S')
		data->player.radian = PI / 2;
	if (cardinal == 'W')
		data->player.radian = PI;
	data->player.x = x + 0.5;
	data->player.y = y + 0.5;
	return (1);
}
