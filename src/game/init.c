/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:35:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/03/29 20:58:16 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void init_map(t_data* data) {
	data->paths.tex_n_path = NULL;
	data->paths.tex_s_path = NULL;
	data->paths.tex_w_path = NULL;
	data->paths.tex_e_path = NULL;
	data->paths.tex_door_path = NULL;
	data->assets.tex_n = NULL;
	data->assets.tex_s = NULL;
	data->assets.tex_e = NULL;
	data->assets.tex_w = NULL;
	data->assets.tex_player_minimap = NULL;
	data->assets.tex_weapon = NULL;
	data->assets.tex_weapon_attack = NULL;
	data->assets.tex_door = NULL;
	data->entities.monsters = NULL;
	data->entities.monsters_count = 0;
	data->map.floor_color = -1;
	data->map.ceiling_color = -1;
	data->map.grid = NULL;
	data->map.width = 0;
	data->map.height = 0;
	data->animation.cur_wall_sprite = 0;
}

static void init_monster(t_data* data, t_monster* monster, int x, int y) {
	monster->x = x + 0.5f;
	monster->y = y + 0.5f;
	monster->dx = -1.0f;
	monster->dy = 0.0f;
	monster->next_turn_time = 1;
	monster->active = 1;
	data->map.grid[y][x] = FLOOR;
	turn_monster_random(monster);
}

void init_all_monster(t_data* data) {
	int x;
	int y;
	int i;

	data->entities.monsters_count = count_monsters(data);
	if (data->entities.monsters_count == 0) {
		data->entities.monsters = NULL;
		return;
	}
	data->entities.monsters =
		ft_malloc(data->entities.monsters_count, sizeof(t_monster));
	i = 0;
	y = -1;
	while (++y < data->map.height) {
		x = -1;
		while (++x < data->map.width) {
			if (data->map.grid[y][x] == 'M')
				init_monster(data, &data->entities.monsters[i++], x, y);
		}
	}
}

static void init_player(t_data* data) {
	data->entities.player.x = -1.0f;
	data->entities.player.y = -1.0f;
	data->entities.player.dx = 0.0f;
	data->entities.player.dy = -1.0f;
	data->entities.player.radian = 0.0f;
	data->animation.weapon_offset = 0.0f;
	data->animation.attack_end_time = 0;
	data->animation.is_moving = 0;
}

void init_data(t_data* data) {
	int i;

	init_map(data);
	init_player(data);
	init_trig_tables(data);
	data->animation.last_sprite_update = 0;
	i = 0;
	while (i < 100000) data->input.key[i++] = 0;
	data->input.mouse_lock = 0;
	data->input.mouse_initialized = 0;
	data->input.mouse_last_x = 0;
	i = 0;
	while (i < SPRITE_FRAMES_COUNT) {
		data->paths.wall_sprites_path[i] = NULL;
		data->assets.wall_sprites[i] = NULL;
		data->paths.monster_sprites_path[i] = NULL;
		data->assets.monster_sprites[i] = NULL;
		i++;
	}
}
