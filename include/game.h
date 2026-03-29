/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/29                              #+#    #+#             */
/*   Updated: 2026/03/29                            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GAME_H
#define GAME_H

#include "cub3d.h"

/* init.c */
int init_game(t_game* game);

/* init_mlx.c */
int init_mlx(t_game* game);

/* gaming_loop.c */
int gaming_loop(t_game* game);

/* close_game.c */
int close_game(t_game* game);

/* fps.c */
void update_fps(t_game* game);

/* door.c */
void handle_door(t_game* game);

/* monster.c */
void update_monsters(t_game* game);
void init_monsters(t_game* game);

/* monster_utils.c */
void move_monster(t_monster* monster, t_map* map);
int can_monster_move(t_map* map, float x, float y);

/* rand.c */
float random_float(float min, float max);

/* trig_utils.c */
float get_cosine(float angle);
float get_sine(float angle);

#endif
