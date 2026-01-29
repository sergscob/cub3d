/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 18:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 14:44:01 by dgibrat          ###   ########.fr       */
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
		ft_free_malloc(tex);
		return (NULL);
	}
	tex->addr = mlx_get_data_addr(tex->img, &tex->bits_per_pixel,
			&tex->line_length, &tex->endian);
	if (!tex->addr)
	{
		mlx_destroy_image(mlx, tex->img);
		ft_free_malloc(tex);
		return (NULL);
	}
	return (tex);
}

// void	free_texture(void *mlx, t_texture *tex)
// {
// 	if (!tex)
// 		return ;
// 	if (tex->img && mlx)
// 		mlx_destroy_image(mlx, tex->img);
// 	ft_free_malloc(tex);
// }

int	load_all_textures(t_data *data)
{
	int	i;

	data->map.tex_n = load_texture(data->mlx, data->map.tex_n_path);
	data->map.tex_s = load_texture(data->mlx, data->map.tex_s_path);
	data->map.tex_e = load_texture(data->mlx, data->map.tex_e_path);
	data->map.tex_w = load_texture(data->mlx, data->map.tex_w_path);
	if (!data->map.tex_n || !data->map.tex_s || !data->map.tex_e
		|| !data->map.tex_w)
		return (0);
	data->map.tex_door = load_texture(data->mlx, data->map.tex_door_path);
	i = 0;
	while (i < SPRITE_FRAMES_COUNT)
	{
		data->map.wall_sprites[i] = load_texture(data->mlx,
				data->map.wall_sprites_path[i]);
		if (!data->map.wall_sprites[i])
			return (printf("Can't load wall sprite %d\n", i), 0);
		i++;
	}
	data->map.tex_weapon = load_texture(data->mlx,
			"assets/textures/xpm/weapon.xpm");
	data->map.tex_monster[0] = load_texture(data->mlx,
			"assets/textures/xpm/cr1.xpm");
	data->map.tex_monster[1] = load_texture(data->mlx,
			"assets/textures/xpm/cr2.xpm");
	data->map.tex_monster[2] = load_texture(data->mlx,
			"assets/textures/xpm/cr3.xpm");
	data->map.tex_monster[3] = load_texture(data->mlx,
			"assets/textures/xpm/cr4.xpm");
	return (1);
}
