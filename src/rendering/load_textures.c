/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 18:00:00 by dgibrat           #+#    #+#             */
/*   Updated: 2026/02/02 17:15:33 by dgibrat          ###   ########.fr       */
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
		return (NULL);
	}
	tex->addr = mlx_get_data_addr(tex->img, &tex->bits_per_pixel,
			&tex->line_length, &tex->endian);
	if (!tex->addr)
	{
		mlx_destroy_image(mlx, tex->img);
		return (NULL);
	}
	return (tex);
}

static int	load_wall_textures(t_data *data)
{
	data->assets.tex_n = load_texture(data->renderer.mlx,
			data->assets_paths.tex_n_path);
	data->assets.tex_s = load_texture(data->renderer.mlx,
			data->assets_paths.tex_s_path);
	data->assets.tex_e = load_texture(data->renderer.mlx,
			data->assets_paths.tex_e_path);
	data->assets.tex_w = load_texture(data->renderer.mlx,
			data->assets_paths.tex_w_path);
	if (!data->assets.tex_n || !data->assets.tex_s || !data->assets.tex_e
		|| !data->assets.tex_w)
		return (0);
	data->assets.tex_door = load_texture(data->renderer.mlx,
			"assets/textures/xpm/exit_closed.xpm");
	return (1);
}

static int	load_sprites(t_data *data)
{
	data->assets.wall_sprites[0] = load_texture(data->renderer.mlx,
			"assets/textures/xpm/wf1.xpm");
	data->assets.wall_sprites[1] = load_texture(data->renderer.mlx,
			"assets/textures/xpm/wf2.xpm");
	data->assets.wall_sprites[2] = load_texture(data->renderer.mlx,
			"assets/textures/xpm/wf3.xpm");
	data->assets.wall_sprites[3] = load_texture(data->renderer.mlx,
			"assets/textures/xpm/wf4.xpm");
	if (!data->assets.wall_sprites[0] || !data->assets.wall_sprites[1]
		|| !data->assets.wall_sprites[2] || !data->assets.wall_sprites[3])
		return (ft_printf("Can't load wall sprite\n"), 0);
	data->assets.monster_sprites[0] = load_texture(data->renderer.mlx,
			"assets/textures/xpm/bat1.xpm");
	data->assets.monster_sprites[1] = load_texture(data->renderer.mlx,
			"assets/textures/xpm/bat2.xpm");
	data->assets.monster_sprites[2] = load_texture(data->renderer.mlx,
			"assets/textures/xpm/bat3.xpm");
	data->assets.monster_sprites[3] = load_texture(data->renderer.mlx,
			"assets/textures/xpm/bat4.xpm");
	if (!data->assets.monster_sprites[0] || !data->assets.monster_sprites[1]
		|| !data->assets.monster_sprites[2] || !data->assets.monster_sprites[3])
		return (ft_printf("Can't load monster sprite\n"), 0);
	return (1);
}

static int	load_weapon_textures(t_data *data)
{
	data->assets.tex_weapon = load_texture(data->renderer.mlx,
			"assets/textures/xpm/weapon.xpm");
	data->assets.tex_weapon_attack = load_texture(data->renderer.mlx,
			"assets/textures/xpm/weapon_attack.xpm");
	data->assets.tex_player_minimap = load_texture(data->renderer.mlx,
			"assets/textures/xpm/player_minimap.xpm");
	if (!data->assets.tex_weapon || !data->assets.tex_weapon_attack
		|| !data->assets.tex_player_minimap)
		return (0);
	return (1);
}

int	load_all_textures(t_data *data)
{
	if (!load_wall_textures(data))
		return (0);
	if (!load_sprites(data))
		return (0);
	if (!load_weapon_textures(data))
		return (0);
	return (1);
}
