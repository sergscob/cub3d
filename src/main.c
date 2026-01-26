/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 12:35:27 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 10:07:31 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"
#include <stdio.h>

static void	my_mlx_pixel_put(t_data img, short x, short y, short color)
{
	char	*dst1;

	dst1 = img.addr + (y * img.line_length + x * (img.bits_per_pixel / 8));
	*(unsigned int *)dst1 = color;
}

static int	key_press(int key, t_data *img)
{
	img->player->key[key] = 1;
	return (0);
}

static int	key_release(int key, t_data *img)
{
	img->player->key[key] = 0;
	return (0);
}

static void	mouve_player(t_data *img)
{
	float	size_sq;

	size_sq = SCREEN_WIDTH / 24;
	if (img->player->key[UP_ARROW])
	{
		if (!(img->map[(int)((img->player->x + img->player->dx * 2) / size_sq)
				+ (int)((int)(img->player->y) / size_sq) * 24]))
			img->player->x += img->player->dx;
		if (!(img->map[(int)((img->player->x) / size_sq)
				+ (int)((int)(img->player->y + img->player->dy * 2) / size_sq)
				* 24]))
			img->player->y += img->player->dy;
	}
	if (img->player->key[DOWN_ARROW])
	{
		if (!(img->map[(int)((img->player->x - img->player->dx * 2) / size_sq)
				+ (int)((int)(img->player->y) / size_sq) * 24]))
			img->player->x -= img->player->dx;
		if (!(img->map[(int)((img->player->x) / size_sq)
				+ (int)((int)(img->player->y - img->player->dy * 2) / size_sq)
				* 24]))
			img->player->y -= img->player->dy;
	}
	if (img->player->key[LEFT_ARROW])
	{
		img->player->angle -= 0.05;
		if (img->player->angle < 0)
			img->player->angle += 2 * PI;
		img->player->dx = cos(img->player->angle) * 5;
		img->player->dy = sin(img->player->angle) * 5;
	}
	if (img->player->key[RIGHT_ARROW])
	{
		img->player->angle += 0.05;
		if (img->player->angle > 2 * PI)
			img->player->angle -= 2 * PI;
		img->player->dx = cos(img->player->angle) * 5;
		img->player->dy = sin(img->player->angle) * 5;
	}
	if (img->player->key[ESC_KEY])
		exit(0);
}

static void	draw_vision(t_data img)
{
	float	size_sq;
	float	ray_x;
	float	ray_y;
	float	angle;
	float	dir_x;
	float	dir_y;
	int		i;
	int		map_x;
	int		map_y;

	// corriger le fait que le personnage va dans le mur en reculant avec un angle precis.
	size_sq = SCREEN_WIDTH / 24;
	i = 0;
	angle = img.player->angle - 0.25;
	while (i < 200)
	{
		if (angle < 0)
			angle += 2 * PI;
		if (angle > 2 * PI)
			angle -= 2 * PI;
		dir_x = cos(angle);
		dir_y = sin(angle);
		ray_x = img.player->x + 1;
		ray_y = img.player->y + 1;
		map_x = (int)(ray_x / size_sq);
		map_y = (int)(ray_y / size_sq);
		while (map_x >= 0 && map_x < 24 && map_y >= 0 && map_y < 24
			&& !(img.map[map_x + map_y * 24]) && ray_x >= 0 && ray_y >= 0
			&& ray_x <= SCREEN_WIDTH && ray_y <= SCREEN_HEIGHT)
		{
			my_mlx_pixel_put(img, (int)ray_x, (int)ray_y, (short)0x00000000);
			ray_x += dir_x;
			ray_y += dir_y;
			map_x = (int)(ray_x / size_sq);
			map_y = (int)(ray_y / size_sq);
		}
		angle += 0.0025;
		i++;
	}
}

static void	draw_map(t_data img)
{
	int	size_sq;
	int	y;
	int	x;
	int	color;

	y = 0;
	size_sq = SCREEN_WIDTH / 24;
	while (y < SCREEN_HEIGHT)
	{
		x = 0;
		while (x < SCREEN_WIDTH)
		{
			if (img.map[(x / size_sq) + ((y / size_sq) * 24)])
				color = 0x0000AA00;
			else
				color = 0x00FFFFFF;
			if (!(y % size_sq))
				color = 0x000000FF;
			if (!(x % size_sq))
			{
				my_mlx_pixel_put(img, x, y, 0x000000FF);
				x++;
				continue ;
			}
			my_mlx_pixel_put(img, x, y, color);
			x++;
		}
		y++;
	}
}

static char	*get_fps(void)
{
	struct timeval			time;
	static struct timeval	last_time;
	static int				nbr_img = 0;
	static char				*result = NULL;

	gettimeofday(&time, NULL);
	if (nbr_img && last_time.tv_sec != time.tv_sec)
	{
		result = ft_itoa(nbr_img);
		nbr_img = 0;
	}
	nbr_img++;
	last_time = time;
	return (result);
}

static int	game_loop(t_data *img)
{
	char	*fps;

	draw_map(*img);
	mouve_player(img);
	draw_vision(*img);
	mlx_put_image_to_window(img->mlx, img->win, img->img, 0, 0);
	fps = get_fps();
	if (fps)
		mlx_string_put(img->mlx, img->win, 5, 10, 0, fps);
	usleep(10000);
	return (1);
}

int			map[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
				1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 2, 2,
				2, 2, 2, 0, 0, 0, 1, 3, 0, 3, 0, 3, 0, 0, 0, 1, 1, 0, 0, 0, 0,
				0, 2, 0, 0, 0, 2, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0,
				0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0,
				1, 1, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 2, 2, 0, 2, 2, 0, 0, 0, 0, 3, 0,
				3, 0, 3, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
				1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 4, 4, 4, 4,
					4, 4, 4, 4, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
					4, 0, 4, 0, 0, 0, 0, 4, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 1, 1, 4, 0, 0, 0, 0, 5, 1, 4, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 1, 1, 4, 0, 4, 1, 0, 0, 0, 4, 0, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 4, 0, 4, 4, 4, 4, 4, 4,
					0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 4, 0, 0, 0,
					0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
					4, 4, 4, 4, 4, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
					0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
					1, 1, 1, 1, 1, 1, 1};

int	main(int argc, const char **argv)
{
	t_data		img;
	t_player	*player;

	(void)argc;
	(void)argv;
	player = ft_malloc(1, sizeof(t_player));
	player->x = 150;
	player->y = 150;
	player->angle = 1;
	player->dx = 4;
	player->dy = 4;
	img.player = player;
	img.map = map;
	img.mlx = mlx_init();
	if (!img.mlx)
		return (FAIL);
	img.win = mlx_new_window(img.mlx, SCREEN_WIDTH, SCREEN_HEIGHT, "cub3d");
	img.img = mlx_new_image(img.mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	img.addr = mlx_get_data_addr(img.img, &img.bits_per_pixel, &img.line_length,
			&img.endian);
	mlx_hook(img.win, 2, 1L << 0, key_press, &img);
	mlx_hook(img.win, 3, 1L << 1, key_release, &img);
	mlx_loop_hook(img.mlx, game_loop, &img);
	mlx_loop(img.mlx);
	return (0);
}
