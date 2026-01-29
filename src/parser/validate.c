/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 10:39:43 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 14:44:29 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

int	is_wall(char c)
{
	return (c == WALL || c == WALL_SPRITE || c == DOOR_CLOSED);
}


static int	is_valid_char(char c)
{
	return (c == '0' || is_wall(c) || c == VIDE || is_player_char(c) || 
			c == DOOR_CLOSED || c == DOOR_OPEN || c == 'M');
}

static int	check_char(int x, int y, t_data *data)
{
	char	**mp;

	mp = data->map.mp;
	if (!is_valid_char(mp[y][x]))
		return (ft_printf("Error\nInvalid character in map\n"), 0);
	if (is_player_char(mp[y][x]))
	{
		if (!set_player_position(data, mp[y][x], x, y))
			return (0);
		mp[y][x] = '0';
	}
	if (mp[y][x] == '0' || is_player_char(mp[y][x]))
	{
		if (y == 0 || y == data->map.h - 1)
			return (ft_printf("Error\nMap not closed (top/bottom)\n"), 0);
		if (x == 0 || x == (int)ft_strlen(mp[y]) - 1)
			return (ft_printf("Error\nMap not closed (sides)\n"), 0);
		if (x >= (int)ft_strlen(mp[y - 1]) || mp[y - 1][x] == VIDE)
			return (ft_printf("Error\nMap not closed (above)\n"), 0);
		if (x >= (int)ft_strlen(mp[y + 1]) || mp[y + 1][x] == VIDE)
			return (ft_printf("Error\nMap not closed (below)\n"), 0);
		if (mp[y][x - 1] == VIDE || mp[y][x + 1] == VIDE)
			return (ft_printf("Error\nMap not closed (horizontal)\n"), 0);
	}
	return (1);
}

static int	check_all_elements(t_map *map_data)
{
	if (!map_data->tex_n_path || !map_data->tex_s_path || !map_data->tex_e_path
		|| !map_data->tex_w_path)
		return (0);
	if (map_data->floor_color == -1)
		return (ft_printf("Error\nInvalid floor color\n"), 0);
	if (map_data->ceiling_color == -1)
		return (ft_printf("Error\nInvalid ceiling color\n"), 0);
	return (1);
}

int	validate_map(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < data->map.h)
	{
		x = 0;
		while (data->map.mp[y][x])
		{
			if (!check_char(x, y, data))
				return (0);
			x++;
		}
		y++;
	}
	if (!check_all_elements(&data->map))
		return (0);
	if (data->player.x < 0)
		return (ft_printf("Error\nPlayer not found\n"), 0);
	return (1);
}
