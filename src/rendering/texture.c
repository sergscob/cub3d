/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 18:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 18:00:00 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

t_texture	*load_texture(void *mlx, const char *path)
{
	t_texture	*tex;

	if (!path || !mlx)
		return (NULL);
	tex = (t_texture *)ft_malloc(1, sizeof(t_texture));
	if (!tex)
		return (NULL);
	tex->img = mlx_xpm_file_to_image(mlx, (char *)path, &tex->width,
			&tex->height);
	if (!tex->img)
	{
		ft_printf("Error\nCannot load texture: %s\n", path);
		free(tex);
		return (NULL);
	}
	tex->addr = mlx_get_data_addr(tex->img, &tex->bits_per_pixel,
			&tex->line_length, &tex->endian);
	if (!tex->addr)
	{
		mlx_destroy_image(mlx, tex->img);
		free(tex);
		return (NULL);
	}
	return (tex);
}

void	free_texture(void *mlx, t_texture *tex)
{
	if (!tex)
		return ;
	if (tex->img && mlx)
		mlx_destroy_image(mlx, tex->img);
	free(tex);
}

int	get_texture_pixel(t_texture *tex, int x, int y)
{
	char			*dst;
	unsigned int	color;

	if (!tex || x < 0 || x >= tex->width || y < 0 || y >= tex->height)
		return (0x000000);
	dst = tex->addr + (y * tex->line_length + x * (tex->bits_per_pixel / 8));
	color = *(unsigned int *)dst;
	return (color);
}
