/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/29                              #+#    #+#             */
/*   Updated: 2026/03/29                            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDERING_H
#define RENDERING_H

#include "cub3d.h"

/* rendering.c */
void render_frame(t_game* game);

/* raycast.c */
t_ray_hit cast_ray(t_game* game, float angle);
void raycast_scene(t_game* game);

/* player_view.c */
void render_player_view(t_game* game);

/* minimap.c */
void render_minimap(t_game* game);

/* texture.c */
void put_pixel(t_image* img, int x, int y, int color);
int get_pixel(t_texture* tex, int x, int y);

/* load_textures.c */
int load_textures(t_game* game);
void free_textures(t_game* game);

/* animation.c */
void update_animation(t_game* game);
int get_frame_index(int frame_count, int max_frames);

/* monster_draw.c */
void draw_monsters(t_game* game);

/* rendering_utils.c */
void draw_line(t_image* img, int x1, int y1, int x2, int y2, int color);
void draw_rectangle(t_image* img, int x, int y, int width, int height,
					int color);
void fill_vertical_line(t_image* img, int x, int start_y, int end_y, int color);

#endif
