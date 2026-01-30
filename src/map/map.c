/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:50 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 14:01:00 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

int	is_wall(char c)
{
	return (c == WALL || c == WALL_SPRITE || c == DOOR_CLOSED);
}

int	is_valid_char(char c)
{
	return (c == '0' || is_wall(c) || c == VIDE || is_player_char(c)
		|| c == DOOR_CLOSED || c == DOOR_OPEN || c == 'M');
}

int	get_map_value(t_map *map_data, int x, int y)
{
	if (x >= map_data->width || y >= map_data->height || x < 0 || y < 0)
		return (-1);
	else
		return (map_data->grid[y][x]);
}

int	is_map_wall(t_map *map_data, int x, int y)
{
	int	cell;

	cell = get_map_value(map_data, x, y);
	if (is_wall(cell))
		return (1);
	return (0);
}
