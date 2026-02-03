/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 10:39:43 by dgibrat           #+#    #+#             */
/*   Updated: 2026/02/03 18:30:14 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	check_char(int x, int y, t_data *data)
{
	char	**mp;

	mp = data->map.grid;
	if (!is_valid_char(mp[y][x]))
		return (ft_printf("Error\nInvalid character in map\n%c\n", mp[y][x]),
			0);
	if (is_player_char(mp[y][x]))
	{
		if (!set_player_position(data, mp[y][x], x, y))
			return (mp[y][x] = FLOOR, 0);
	}
	if (mp[y][x] != WALL && mp[y][x] != WALL_SPRITE && mp[y][x] != VIDE)
	{
		if (y == 0 || y == data->map.height - 1)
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

static int	check_all_elements(t_data *data)
{
	if (!data->assets_paths.tex_n_path)
		return (ft_printf("Error\nInvalid texture NO\n"), 0);
	if (!data->assets_paths.tex_s_path)
		return (ft_printf("Error\nInvalid texture SO\n"), 0);
	if (!data->assets_paths.tex_e_path)
		return (ft_printf("Error\nInvalid texture EA\n"), 0);
	if (!data->assets_paths.tex_w_path)
		return (ft_printf("Error\nInvalid texture WE\n"), 0);
	if (data->map.floor_color == -1)
		return (ft_printf("Error\nInvalid floor color\n"), 0);
	if (data->map.ceiling_color == -1)
		return (ft_printf("Error\nInvalid ceiling color\n"), 0);
	return (1);
}

int	validate_map(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < data->map.height)
	{
		x = 0;
		while (data->map.grid[y][x])
		{
			if (!check_char(x, y, data))
				return (0);
			x++;
		}
		y++;
	}
	if (!check_all_elements(data))
		return (0);
	if (data->entities.player.x < 0)
		return (ft_printf("Error\nPlayer not found\n"), 0);
	return (1);
}
