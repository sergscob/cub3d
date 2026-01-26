/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:50 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 14:10:37 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	get_value_map_index(t_map *map_data, int x, int y)
{
	if (x > map_data->map_size || y > map_data->map_size || x < 0 || y < 0
		|| map_data->map[(int)(x + y * map_data->map_size)] == -1)
		return (-1);
	else
		return (map_data->map[x + y * map_data->map_size]);
}