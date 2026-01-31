/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:52 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/31 14:34:39 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	move_player(t_data *data, float delta_time)
{
	if (data->input.key[UP_ARROW] || data->input.key[W_KEY])
		move_player_forward(data, delta_time);
	if (data->input.key[DOWN_ARROW] || data->input.key[S_KEY])
		move_player_backward(data, delta_time);
	if (data->input.key[A_KEY])
		move_player_left(data, delta_time);
	if (data->input.key[D_KEY])
		move_player_right(data, delta_time);
	if (data->input.key[LEFT_ARROW])
		turn_player_left(data, delta_time);
	if (data->input.key[RIGHT_ARROW])
		turn_player_right(data, delta_time);
	data->animation.is_moving = (data->input.key[UP_ARROW]
			|| data->input.key[W_KEY] || data->input.key[DOWN_ARROW]
			|| data->input.key[S_KEY] || data->input.key[A_KEY]
			|| data->input.key[D_KEY]);
}

int	set_player_position(t_data *data, char cardinal, int x, int y)
{
	if (data->entities.player.x > 0)
		return (ft_printf("Error\nMultiple players\n"), 0);
	if (cardinal == 'N')
		data->entities.player.radian = 3 * PI_2;
	if (cardinal == 'E')
		data->entities.player.radian = 0;
	if (cardinal == 'S')
		data->entities.player.radian = PI_2;
	if (cardinal == 'W')
		data->entities.player.radian = PI;
	data->entities.player.x = x + 0.5;
	data->entities.player.y = y + 0.5;
	data->entities.player.dx = fast_cos(data, data->entities.player.radian);
	data->entities.player.dy = fast_sin(data, data->entities.player.radian);
	return (1);
}

int	can_move_player(t_data *data, float new_x, float new_y)
{
	if (new_x < PLAYER_RADIUS || new_y < PLAYER_RADIUS
		|| new_x >= data->map.width - PLAYER_RADIUS || new_y >= data->map.height
		- PLAYER_RADIUS)
		return (0);
	if (is_map_wall(&data->map, (int)(new_x - PLAYER_RADIUS), (int)(new_y)))
		return (0);
	if (is_map_wall(&data->map, (int)(new_x + PLAYER_RADIUS), (int)(new_y)))
		return (0);
	if (is_map_wall(&data->map, (int)(new_x), (int)(new_y - PLAYER_RADIUS)))
		return (0);
	if (is_map_wall(&data->map, (int)(new_x), (int)(new_y + PLAYER_RADIUS)))
		return (0);
	return (1);
}

static int	can_attack_monster(t_data *data, t_monster *monster)
{
	float	attack_x;
	float	attack_y;
	float	dx;
	float	dy;
	float	distance;

	attack_x = data->entities.player.x + data->entities.player.dx;
	attack_y = data->entities.player.y + data->entities.player.dy;
	dx = monster->x - attack_x;
	dy = monster->y - attack_y;
	distance = sqrtf(dx * dx + dy * dy);
	if (distance < 0.8f && monster->active
		&& get_current_time_ms() > data->animation.attack_end_time)
		return (1);
	return (0);
}

void	player_attack(t_data *data)
{
	struct timeval	current_time;
	int				i;

	i = 0;
	while (i < data->entities.monsters_count)
	{
		if (can_attack_monster(data, &data->entities.monsters[i]))
		{
			data->entities.monsters[i].active = 0;
			gettimeofday(&current_time, NULL);
			data->animation.attack_end_time = (current_time.tv_sec * 1000)
				+ (current_time.tv_usec / 1000) + 1000;
			return ;
		}
		i++;
	}
}
