/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 18:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/28 18:00:00 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	get_door_in_front(t_data *data, int *door_x, int *door_y)
{
	int		check_x;
	int		check_y;
	float	distance;

	*door_x = -1;
	*door_y = -1;

	distance = 1.0f;
	check_x = (int)(data->player.x + data->player.dx * distance);
	check_y = (int)(data->player.y + data->player.dy * distance);

	if (check_x < 0 || check_x >= data->map.w || 
		check_y < 0 || check_y >= data->map.h)
		return ;

	if (data->map.mp[check_y][check_x] == DOOR_CLOSED ||
		data->map.mp[check_y][check_x] == DOOR_OPEN)
	{
		*door_x = check_x;
		*door_y = check_y;
	}
}

void	toggle_door(t_data *data)
{
	int	door_x;
	int	door_y;

	get_door_in_front(data, &door_x, &door_y);

	if (door_x == -1 || door_y == -1)
		return ;

	if (data->map.mp[door_y][door_x] == DOOR_CLOSED)
	{
		data->map.mp[door_y][door_x] = DOOR_OPEN;
		ft_printf("Door opened at (%d, %d)\n", door_x, door_y);
	}
	else if (data->map.mp[door_y][door_x] == DOOR_OPEN)
	{
		data->map.mp[door_y][door_x] = DOOR_CLOSED;
		ft_printf("Door closed at (%d, %d)\n", door_x, door_y);
	}
}

