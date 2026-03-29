/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/29                              #+#    #+#             */
/*   Updated: 2026/03/29                            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HOOK_H
#define HOOK_H

#include "cub3d.h"

/* key_hook.c */
int handle_key_press(int keysym, t_game* game);
int handle_key_release(int keysym, t_game* game);
void init_key_hooks(t_game* game);

#endif
