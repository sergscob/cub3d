/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 18:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/27 23:26:17 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	get_texture_pixel(t_texture *tex, int x, int y)
{
	char			*dst;
	unsigned int	color;

	if (!tex || x < 0 || x > tex->width || y < 0 || y > tex->height)
		return (0xAA0000);
	dst = tex->addr + (y * tex->line_length + x * (tex->bits_per_pixel / 8));
	color = *(unsigned int *)dst;
	return (color);
}

t_texture	*get_animated_sprite(t_texture **sprites, int frame)
{
	if (!sprites || SPRITE_FRAMES_COUNT <= 0)
		return (NULL);
	return (sprites[frame % SPRITE_FRAMES_COUNT]);
}
