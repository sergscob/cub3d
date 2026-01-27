/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_game.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:28:45 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/27 16:48:35 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	close_game(t_data *data)
{
	mlx_destroy_image(data->mlx, data->img);
	mlx_destroy_image(data->mlx, data->map.tex_n->img);
	mlx_destroy_image(data->mlx, data->map.tex_s->img);
	mlx_destroy_image(data->mlx, data->map.tex_e->img);
	mlx_destroy_image(data->mlx, data->map.tex_w->img);
	mlx_destroy_window(data->mlx, data->win);
	mlx_destroy_display(data->mlx);
	free(data->mlx);
	ft_free_all_malloc();
	exit(0);
	return (0);
}
