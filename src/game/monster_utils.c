/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monster_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 14:10:18 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 14:27:20 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	count_monsters(t_data *data)
{
	int	count;
	int	x;
	int	y;

	count = 0;
	y = 0;
	while (y < data->map.height)
	{
		x = 0;
		while (x < data->map.width)
		{
			if (data->map.grid[y][x] == 'M')
				count++;
			x++;
		}
		y++;
	}
	return (count);
}

int	can_move_monster(t_data *data, float new_x, float new_y)
{
	if (new_x < MONSTER_RADIUS || new_y < MONSTER_RADIUS
		|| new_x >= data->map.width - MONSTER_RADIUS
		|| new_y >= data->map.height - MONSTER_RADIUS)
		return (0);
	if (is_map_wall(&data->map, (int)(new_x - MONSTER_RADIUS), (int)(new_y)))
		return (0);
	if (is_map_wall(&data->map, (int)(new_x + MONSTER_RADIUS), (int)(new_y)))
		return (0);
	if (is_map_wall(&data->map, (int)(new_x), (int)(new_y - MONSTER_RADIUS)))
		return (0);
	if (is_map_wall(&data->map, (int)(new_x), (int)(new_y + MONSTER_RADIUS)))
		return (0);
	return (1);
}

void	sort_monsters_by_distance(t_monster_render *monsters_render, int count)
{
	int					i;
	int					j;
	t_monster_render	temp;

	i = 0;
	while (i < count - 1)
	{
		j = 0;
		while (j < count - i - 1)
		{
			if (monsters_render[j].distance < monsters_render[j + 1].distance)
			{
				temp = monsters_render[j];
				monsters_render[j] = monsters_render[j + 1];
				monsters_render[j + 1] = temp;
			}
			j++;
		}
		i++;
	}
}

void	try_move_monster(t_data *data, t_monster *monster, float delta_time)
{
	float	new_x;
	float	new_y;

	new_x = monster->x + monster->dx * MONSTER_SPEED * delta_time;
	new_y = monster->y + monster->dy * MONSTER_SPEED * delta_time;
	if (can_move_monster(data, new_x, new_y))
	{
		monster->x = new_x;
		monster->y = new_y;
	}
	else
	{
		monster->dx = -(monster->dx);
		monster->dy = -(monster->dy);
	}
}

float	calculate_monster_distance(t_monster *monster, t_player *player)
{
	float	dx;
	float	dy;

	dx = monster->x - player->x;
	dy = monster->y - player->y;
	return (sqrtf(dx * dx + dy * dy));
}
