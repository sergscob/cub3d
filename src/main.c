/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 12:35:27 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 15:20:06 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	main(int argc, const char **argv)
{
	t_data	data;

	(void)argc;
	(void)argv;
	if (argc != 2)
		return (ft_printf("Usage: %s <map.cub>\n", argv[0]), 1);
	if (!parse_file(argv[1], &data))
		return (ft_free_all_malloc(), 1);
	init_all_monster(&data);
	if (init_mlx(&data) == SUCCESS)
		mlx_loop(data.renderer.mlx);
	else
		ft_printf("Can't init game\n");
	close_game(&data);
	return (0);
}
