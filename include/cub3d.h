/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sskobyak <sskobyak@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 12:12:50 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/27 11:12:07 by sskobyak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# define SCREEN_WIDTH 720
# define SCREEN_HEIGHT 720
# define MINIMAP_SIZE 300
// # define MINIMAP_W 240
// # define MINIMAP_H 240

# define PI 3.141

# define UP_ARROW 65362
# define DOWN_ARROW 65364
# define LEFT_ARROW 65361
# define RIGHT_ARROW 65363
# define ESC_KEY 65307

# define WALL ('1')
# define VIDE (' ')

#define PLAYER_MARK 2

# include "../libft/include/libft.h"
# include "../minilibx-linux/mlx.h"
# include "../minilibx-linux/mlx_int.h"
# include <math.h>
# include <sys/time.h>

typedef enum e_direction
{
	NORTH = 0,
	SOUTH = 1,
	EAST = 2,
	WEST = 3
}	t_direction;

typedef struct s_ray_hit
{
	float		distance;	
	t_direction	direction;	
	float		hit_x;
	float		hit_y;
}				t_ray_hit;

typedef struct s_texture
{
	void		*img;
	char		*addr;
	int			width;
	int			height;
	int			bits_per_pixel;
	int			line_length;
	int			endian;
}				t_texture;

typedef struct s_player
{
	float		x;
	float		y;
	float		dx;
	float		dy;
	float		radian;
}				t_player;

typedef struct s_map
{
	int			map_size;
	char		*tex_n_path;
	char		*tex_s_path;
	char		*tex_e_path;
	char		*tex_w_path;
	t_texture	*tex_n;
	t_texture	*tex_s;
	t_texture	*tex_e;
	t_texture	*tex_w;
	int			floor_color;
	int			ceiling_color;
	char		**mp;
	int			w;
	int			h;
	int			step_x;
	int			step_y;
	int			minimap_h;
	int			minimap_w;
}				t_map;

typedef struct s_data
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*addr;
	int			bits_per_pixel;
	int			line_length;
	int			endian;
	int			key[100000];
	t_map		map;
	t_player	player;
}				t_data;

// test
void			draw_vision(t_data *data);
void			draw_map(t_data *data);
void			draw_view(t_data *data);

// map
int				get_map_value(t_map *map_data, int x, int y);


// game
char			*get_fps(void);
int				game_loop(t_data *data);

// player
void			move_player(t_data *data);
void			init_player(t_player *player_data, int pos_x, int pos_y);
void			move_player_forward(t_data *data);
void			move_player_backward(t_data *data);
void			turn_player_left(t_data *data);
void			turn_player_right(t_data *data);

// hook
int				key_press(int key, t_data *data);
int				key_release(int key, t_data *data);

// rendering
t_bool			init_mlx(t_data *data);
void			my_mlx_pixel_put(t_data *data, short x, short y, short color);
t_texture		*load_texture(void *mlx, const char *path);
void			free_texture(void *mlx, t_texture *tex);
int				get_texture_pixel(t_texture *tex, int x, int y);
int				load_all_textures(t_data *data);

// parser
int	parse_file(const char *filename, t_data *data);
int	parse_map_lines(int fd, t_data *data);
void	free_map_data(t_data *data);
int	validate_map(t_data *data);
int	parse_element(char *line, t_map *map_data);

#endif