/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/29                              #+#    #+#             */
/*   Updated: 2026/03/29                            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLAYER_H
#define PLAYER_H

#include "cub3d.h"

/* player.c */
t_player* init_player(float x, float y, float angle);
void free_player(t_player* player);

/* move_player.c */
void move_player_forward(t_player* player, t_map* map, float speed);
void move_player_backward(t_player* player, t_map* map, float speed);
void move_player_left(t_player* player, t_map* map, float speed);
void move_player_right(t_player* player, t_map* map, float speed);
int is_collision(t_map* map, float x, float y);

/* move_vision.c */
void rotate_player_left(t_player* player, float speed);
void rotate_player_right(t_player* player, float speed);
void update_player_direction(t_player* player);

#endif
