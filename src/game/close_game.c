/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_game.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:28:45 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 22:03:00 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	close_game(t_data *data)
{
	int	i;

	/////LEAKS MOUSE HIDE !!
	mlx_mouse_show(data->mlx, data->win);
	if (data->img)
		mlx_destroy_image(data->mlx, data->img);
	if (data->map.tex_n && data->map.tex_n->img)
		mlx_destroy_image(data->mlx, data->map.tex_n->img);
	if (data->map.tex_s && data->map.tex_s->img)
		mlx_destroy_image(data->mlx, data->map.tex_s->img);
	if (data->map.tex_e && data->map.tex_e->img)
		mlx_destroy_image(data->mlx, data->map.tex_e->img);
	if (data->map.tex_w && data->map.tex_w->img)
		mlx_destroy_image(data->mlx, data->map.tex_w->img);
	if (data->map.tex_door && data->map.tex_door->img)
		mlx_destroy_image(data->mlx, data->map.tex_door->img);
	if (data->map.tex_weapon && data->map.tex_weapon->img)
		mlx_destroy_image(data->mlx, data->map.tex_weapon->img);
	if (data->map.tex_player_minimap && data->map.tex_player_minimap->img)
		mlx_destroy_image(data->mlx, data->map.tex_player_minimap->img);
	i = 0;
	while (i < SPRITE_FRAMES_COUNT)
	{
		if (data->map.monster_sprites[i] && data->map.monster_sprites[i]->img)
			mlx_destroy_image(data->mlx, data->map.monster_sprites[i]->img);
		i++;
	}
	i = 0;
	while (i < SPRITE_FRAMES_COUNT)
	{
		if (data->map.wall_sprites[i] && data->map.wall_sprites[i]->img)
			mlx_destroy_image(data->mlx, data->map.wall_sprites[i]->img);
		i++;
	}
	if (data->win)
		mlx_destroy_window(data->mlx, data->win);
	if (data->mlx)
		mlx_destroy_display(data->mlx);
	(free(data->mlx), ft_free_all_malloc(), exit(0));
	return (0);
}

// void	free_map_data(t_data *data)
// {
// 	int	i;

// 	if (data->map.tex_n_path)
// 		ft_free_malloc(data->map.tex_n_path);
// 	if (data->map.tex_s_path)
// 		ft_free_malloc(data->map.tex_s_path);
// 	if (data->map.tex_e_path)
// 		ft_free_malloc(data->map.tex_e_path);
// 	if (data->map.tex_w_path)
// 		ft_free_malloc(data->map.tex_w_path);
// 	if (data->map.mp)
// 	{
// 		i = 0;
// 		while (i < data->map.h)
// 		{
// 			ft_free_malloc(data->map.mp[i]);
// 			i++;
// 		}
// 		ft_free_malloc(data->map.mp);
// 	}
// 	if (data->map.tex_n)
// 		free_texture(data->mlx, data->map.tex_n);
// 	if (data->map.tex_s)
// 		free_texture(data->mlx, data->map.tex_s);
// 	if (data->map.tex_e)
// 		free_texture(data->mlx, data->map.tex_e);
// 	if (data->map.tex_w)
// 		free_texture(data->mlx, data->map.tex_w);
// 	i = 0;
// 	while (i < SPRITE_FRAMES_COUNT)
// 	{
// 		if (data->map.wall_sprites_path[i])
// 			ft_free_malloc(data->map.wall_sprites_path[i]);
// 		if (data->map.wall_sprites[i])
// 			free_texture(data->mlx, data->map.wall_sprites[i]);
// 		i++;
// 	}
// }
