/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_game.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:28:45 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/30 14:08:18 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	close_sprites(t_data *data)
{
	int	i;

	i = 0;
	while (i < SPRITE_FRAMES_COUNT)
	{
		if (data->assets.monster_sprites[i]
			&& data->assets.monster_sprites[i]->img)
			mlx_destroy_image(data->renderer.mlx,
				data->assets.monster_sprites[i]->img);
		i++;
	}
	i = 0;
	while (i < SPRITE_FRAMES_COUNT)
	{
		if (data->assets.wall_sprites[i] && data->assets.wall_sprites[i]->img)
			mlx_destroy_image(data->renderer.mlx,
				data->assets.wall_sprites[i]->img);
		i++;
	}
}

static void	close_assets(t_data *data)
{
	if (data->assets.tex_n && data->assets.tex_n->img)
		mlx_destroy_image(data->renderer.mlx, data->assets.tex_n->img);
	if (data->assets.tex_s && data->assets.tex_s->img)
		mlx_destroy_image(data->renderer.mlx, data->assets.tex_s->img);
	if (data->assets.tex_e && data->assets.tex_e->img)
		mlx_destroy_image(data->renderer.mlx, data->assets.tex_e->img);
	if (data->assets.tex_w && data->assets.tex_w->img)
		mlx_destroy_image(data->renderer.mlx, data->assets.tex_w->img);
	if (data->assets.tex_door && data->assets.tex_door->img)
		mlx_destroy_image(data->renderer.mlx, data->assets.tex_door->img);
	if (data->assets.tex_weapon && data->assets.tex_weapon->img)
		mlx_destroy_image(data->renderer.mlx, data->assets.tex_weapon->img);
	if (data->assets.tex_weapon_attack && data->assets.tex_weapon_attack->img)
		mlx_destroy_image(data->renderer.mlx,
			data->assets.tex_weapon_attack->img);
	if (data->assets.tex_player_minimap && data->assets.tex_player_minimap->img)
		mlx_destroy_image(data->renderer.mlx,
			data->assets.tex_player_minimap->img);
}

static void	close_render(t_data *data)
{
	if (data->renderer.img)
		mlx_destroy_image(data->renderer.mlx, data->renderer.img);
	if (data->renderer.win)
		mlx_destroy_window(data->renderer.mlx, data->renderer.win);
	if (data->renderer.mlx)
		mlx_destroy_display(data->renderer.mlx);
	if (data->renderer.mlx)
		free(data->renderer.mlx);
}

int	close_game(t_data *data)
{
	/// LEAKS MOUSE HIDE !!!
	mlx_mouse_show(data->renderer.mlx, data->renderer.win);
	close_assets(data);
	close_sprites(data);
	if (data->entities.monsters)
		ft_free_malloc(data->entities.monsters);
	close_render(data);
	ft_free_all_malloc();
	exit(0);
	return (0);
}
