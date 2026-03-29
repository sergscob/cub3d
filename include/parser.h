/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/29                              #+#    #+#             */
/*   Updated: 2026/03/29                            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
#define PARSER_H

#include "cub3d.h"

/* parser.c */
int parse_config(const char* filepath, t_game* game);

/* parse_map.c */
int parse_map_file(const char* filepath, t_game* game);
char** read_map_file(const char* filepath);

/* parse_utils.c */
int skip_whitespace(const char* str);
char* trim_line(char* line);
int is_valid_map_char(char c);

/* validate.c */
int validate_map(t_game* game);
int validate_textures(t_game* game);
int validate_player_position(t_game* game);

#endif
