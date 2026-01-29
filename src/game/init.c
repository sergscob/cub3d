/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:35:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 22:30:21 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	init_map(t_data *data)
{
	data->map.tex_n_path = NULL;
	data->map.tex_s_path = NULL;
	data->map.tex_w_path = NULL;
	data->map.tex_e_path = NULL;
	data->map.tex_door_path = NULL;
	data->map.tex_n = NULL;
	data->map.tex_s = NULL;
	data->map.tex_e = NULL;
	data->map.tex_w = NULL;
	data->map.tex_player_minimap = NULL;
	data->map.tex_weapon = NULL;
	data->map.tex_door = NULL;
	data->map.monster.active = 0;
	data->map.floor_color = -1;
	data->map.ceiling_color = -1;
	data->map.mp = NULL;
	data->map.w = 0;
	data->map.h = 0;
	data->map.cur_wall_sprite = 0;
}

void	init_monster(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < data->map.h)
	{
		x = 0;
		while (x < data->map.w)
		{
			if (data->map.mp[y][x] == 'M')
			{
				data->map.monster.x = x + 0.5f;
				data->map.monster.y = y + 0.5f;
				data->map.monster.dx = -1.0f;
				data->map.monster.dy = 0.0f;
				data->map.monster.next_turn_time = 1;
				data->map.monster.active = 1;
				data->map.mp[y][x] = '0';
				turn_monster_random(&data->map.monster, 0);
				return ;
			}
			x++;
		}
		y++;
	}
	data->map.monster.active = 0;
}

static void	init_player(t_data *data)
{
	data->player.x = -1.0f;
	data->player.y = -1.0f;
	data->player.dx = 0.0f;
	data->player.dy = -1.0f;
	data->player.radian = 0.0f;
	data->weapon_offset = 0.0f;
	data->is_moving = 0;
}

void	init_data(t_data *data)
{
	int	i;

	init_map(data);
	init_player(data);
	init_trig_tables(data);
	data->last_sprite_update = 0;
	i = 0;
	while (i < 100000)
		data->key[i++] = 0;
	i = 0;
	while (i < SPRITE_FRAMES_COUNT)
	{
		data->map.wall_sprites_path[i] = NULL;
		data->map.wall_sprites[i] = NULL;
		data->map.monster_sprites_path[i] = NULL;
		data->map.monster_sprites[i] = NULL;
		i++;
	}
}

t_bool	init_mlx(t_data *data)
{
	data->mlx = mlx_init();
	if (!data->mlx)
		return (close_game(data), FAIL);
	data->win = mlx_new_window(data->mlx, SCREEN_WIDTH, SCREEN_HEIGHT, "cub3d");
	if (!data->win)
		return (close_game(data), FAIL);
	data->img = mlx_new_image(data->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	if (!data->img)
		return (close_game(data), FAIL);
	data->addr = mlx_get_data_addr(data->img, &data->bits_per_pixel,
			&data->line_length, &data->endian);
	if (!data->addr)
		return (close_game(data), FAIL);
	if (!load_all_textures(data))
		return (close_game(data), FAIL);
	mlx_hook(data->win, 2, 1L << 0, key_press, data);
	mlx_hook(data->win, 3, 1L << 1, key_release, data);
	mlx_hook(data->win, 6, 1L << 6 | 1L << 2, mouse_hook, data);
	mlx_mouse_hook(data->win, mouse_bouton_hook, data);
	mlx_hook(data->win, 17, 17, close_game, data);
	mlx_mouse_hide(data->mlx, data->win);
	mlx_loop_hook(data->mlx, game_loop, data);
	return (SUCCESS);
}
