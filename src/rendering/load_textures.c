/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 18:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 18:00:00 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	load_all_textures(t_data *data)
{
	data->map.tex_north = load_texture(data->mlx, data->map.no_texture);
	if (!data->map.tex_north)
		return (ft_printf("Error\nFailed to load NORTH texture\n"), 0);
	
	data->map.tex_south = load_texture(data->mlx, data->map.so_texture);
	if (!data->map.tex_south)
		return (ft_printf("Error\nFailed to load SOUTH texture\n"), 0);
	
	data->map.tex_east = load_texture(data->mlx, data->map.ea_texture);
	if (!data->map.tex_east)
		return (ft_printf("Error\nFailed to load EAST texture\n"), 0);
	
	data->map.tex_west = load_texture(data->mlx, data->map.we_texture);
	if (!data->map.tex_west)
		return (ft_printf("Error\nFailed to load WEST texture\n"), 0);
	
	return (1);
}

void	free_all_textures(t_data *data)
{
	if (data->map.tex_north)
		free_texture(data->mlx, data->map.tex_north);
	if (data->map.tex_south)
		free_texture(data->mlx, data->map.tex_south);
	if (data->map.tex_east)
		free_texture(data->mlx, data->map.tex_east);
	if (data->map.tex_west)
		free_texture(data->mlx, data->map.tex_west);
}
