/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monster.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 20:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/02/02 17:30:31 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	turn_monster_random(t_monster *monster)
{
	float	radian;

	radian = fmodf((float)ft_rand(), TWO_PI);
	monster->dx = cosf(radian);
	monster->dy = sinf(radian);
	monster->next_turn_time = fmodf((float)ft_rand(), 10.0f);
}

void	update_monster(t_data *data, float delta_time)
{
	t_monster	*monster;
	int			i;

	i = 0;
	while (i < data->entities.monsters_count)
	{
		monster = &data->entities.monsters[i];
		if (!monster->active)
		{
			i++;
			continue ;
		}
		monster->next_turn_time -= delta_time;
		if (monster->next_turn_time <= 0 || (float)ft_rand()
			/ (float)RAND_MAX < MONSTER_TURN_CHANCE)
			turn_monster_random(monster);
		try_move_monster(data, monster, delta_time);
		if (calculate_monster_distance(monster,
				&data->entities.player) < PLAYER_RADIUS + MONSTER_RADIUS)
		{
			ft_printf("GAME OVER !\n");
			close_game(data);
		}
		i++;
	}
}

int	init_monster_render_list(t_data *data, t_monster_render **monsters_render)
{
	int			i;
	int			active_count;
	float		monster_distance;
	t_monster	*monster;

	monster = data->entities.monsters;
	*monsters_render = ft_malloc(data->entities.monsters_count,
			sizeof(t_monster_render));
	active_count = 0;
	i = 0;
	while (i < data->entities.monsters_count)
	{
		if (monster[i].active)
		{
			(*monsters_render)[active_count].monster = &monster[i];
			monster_distance = calculate_monster_distance(&monster[i],
					&data->entities.player);
			(*monsters_render)[active_count].distance = monster_distance;
			active_count++;
		}
		i++;
	}
	return (active_count);
}

void	render_monster_list(t_data *data, t_monster_render *monsters_render,
		int active_count)
{
	int	i;

	sort_monsters_by_distance(monsters_render, active_count);
	i = 0;
	while (i < active_count)
	{
		draw_single_monster(data, monsters_render[i].monster,
			monsters_render[i].distance);
		i++;
	}
}

void	draw_monster(t_data *data)
{
	t_monster_render	*monsters_render;
	int					active_count;

	if (data->entities.monsters_count == 0 || !data->assets.monster_sprites[0]
		|| !data->assets.monster_sprites[1] || !data->assets.monster_sprites[2]
		|| !data->assets.monster_sprites[3])
		return ;
	active_count = init_monster_render_list(data, &monsters_render);
	if (active_count == 0)
	{
		ft_free_malloc(monsters_render);
		return ;
	}
	render_monster_list(data, monsters_render, active_count);
	ft_free_malloc(monsters_render);
}
