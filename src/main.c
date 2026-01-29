/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 12:35:27 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 16:24:55 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	main(int argc, const char **argv)
{
	t_data	data;
	int		i;

	(void)argc;
	(void)argv;
	// if (argc != 2)
	// 	return (ft_printf("Usage: %s <map.cub>\n", argv[0]), 1);
	if (!parse_file("test.cub", &data))
		return (ft_free_all_malloc(), 1);
	init_monster(&data);
	data.draw_tab = ft_malloc(data.size_draw_tab, sizeof(t_draw *));
	i = 0;
	while (i < data.size_draw_tab)
	{
		data.draw_tab[i] = ft_malloc(1, sizeof(t_draw));
		data.draw_tab[i]->hit = ft_malloc(1, sizeof(t_ray_hit));
		i++;
	}
	if (init_mlx(&data) == SUCCESS)
		mlx_loop(data.mlx);
	else
		printf("Can't init game\n");
	close_game(&data);
	return (0);
}
