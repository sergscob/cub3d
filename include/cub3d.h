/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 12:12:50 by dgibrat           #+#    #+#             */
/*   Updated: 2026/02/03 18:47:33 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# define SCREEN_WIDTH 1080
# define SCREEN_HEIGHT 720
# define MINIMAP_SIZE 200

# define PI 3.14159265358979323846f
# define PI_2 1.57079632679489661923f
# define TWO_PI 6.28318530717958647692f
# define TRIG_TABLE_SIZE 3600

# define UP_ARROW 65362
# define DOWN_ARROW 65364
# define LEFT_ARROW 65361
# define RIGHT_ARROW 65363
# define W_KEY 119
# define S_KEY 115
# define A_KEY 97
# define D_KEY 100
# define E_KEY 101
# define L_KEY 108
# define ESC_KEY 65307

# define WALL ('1')
# define WALL_SPRITE ('2')
# define VIDE (' ')
# define DOOR_CLOSED ('A')
# define DOOR_OPEN ('X')
# define FLOOR ('0')

# define PLAYER_MARK 2
# define SPRITE_FRAMES_COUNT 4

# define FOV 0.8f
# define FOV_HALF 0.4f
# define PLAYER_RADIUS 0.2f
# define PLAYER_SPEED 3.0f
# define PLAYER_ROTATION_SPEED 5.0f

# define MONSTER_SPEED 1.0f
# define MONSTER_TURN_CHANCE 0.01f
# define MONSTER_RADIUS 0.3f

# include "../libft/include/libft.h"
# include "../minilibx-linux/mlx.h"
# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <sys/time.h>

typedef enum e_direction
{
	NORTH = 0,
	SOUTH = 1,
	EAST = 2,
	WEST = 3
}					t_direction;

typedef struct s_ray_hit
{
	float			distance;
	t_direction		direction;
	float			hit_x;
	float			hit_y;
	int				wall_type;
	int				screen_x;
	float			radian_to_monster;
}					t_ray_hit;

typedef struct s_texture
{
	void			*img;
	char			*addr;
	int				width;
	int				height;
	int				bits_per_pixel;
	int				line_length;
	int				endian;
}					t_texture;

typedef struct s_player
{
	float			x;
	float			y;
	float			dx;
	float			dy;
	float			radian;
	float			dist[SCREEN_WIDTH];
}					t_player;

typedef struct s_monster
{
	float			x;
	float			y;
	float			dx;
	float			dy;
	float			next_turn_time;
	int				active;
}					t_monster;

typedef struct s_monster_render
{
	t_monster		*monster;
	float			distance;
}					t_monster_render;

typedef struct s_sprite_draw
{
	float			distance;
	float			radian_diff;
	int				screen_x;
	int				sprite_height;
	int				sprite_start;
	int				sprite_end;
	int				sprite_w;
	int				x;
	int				x_draw;
}					t_sprite_draw;

typedef struct s_wall_draw
{
	int				wall_height;
	int				mur_start;
	int				mur_end;
	t_texture		*wall_texture;
	t_ray_hit		hit;
}					t_wall_draw;

typedef struct s_raycast_data
{
	float			dir_x;
	float			dir_y;
	float			delta_dist_x;
	float			delta_dist_y;
	float			side_dist_x;
	float			side_dist_y;
	int				map_x;
	int				map_y;
	int				step_x;
	int				step_y;
	int				side;
}					t_raycast_data;

typedef struct s_assets
{
	t_texture		*tex_n;
	t_texture		*tex_s;
	t_texture		*tex_e;
	t_texture		*tex_w;
	t_texture		*tex_door;
	t_texture		*wall_sprites[SPRITE_FRAMES_COUNT];
	t_texture		*monster_sprites[SPRITE_FRAMES_COUNT];
	t_texture		*tex_weapon;
	t_texture		*tex_weapon_attack;
	t_texture		*tex_player_minimap;
}					t_assets;

typedef struct s_assets_paths
{
	char			*tex_n_path;
	char			*tex_s_path;
	char			*tex_e_path;
	char			*tex_w_path;
	char			*tex_door_path;
	char			*wall_sprites_path[SPRITE_FRAMES_COUNT];
	char			*monster_sprites_path[SPRITE_FRAMES_COUNT];
}					t_assets_paths;

typedef struct s_map
{
	char			**grid;
	int				width;
	int				height;
	int				floor_color;
	int				ceiling_color;
}					t_map;

typedef struct s_entities
{
	t_player		player;
	t_monster		*monsters;
	int				monsters_count;
}					t_entities;

typedef struct s_animation
{
	int				cur_wall_sprite;
	int				cur_monster_sprite;
	long			last_sprite_update;
	float			weapon_offset;
	long			attack_end_time;
	int				is_moving;
}					t_animation;

typedef struct s_renderer
{
	void			*mlx;
	void			*win;
	void			*img;
	char			*addr;
	int				bits_per_pixel;
	int				line_length;
	int				endian;
}					t_renderer;

typedef struct s_input
{
	int				key[100000];
	short			mouse_lock;
}					t_input;

typedef struct s_math_cache
{
	float			cos_table[TRIG_TABLE_SIZE];
	float			sin_table[TRIG_TABLE_SIZE];
}					t_math_cache;

typedef struct s_data
{
	t_renderer		renderer;
	t_assets		assets;
	t_assets_paths	assets_paths;
	t_map			map;
	t_entities		entities;
	t_animation		animation;
	t_input			input;
	t_math_cache	math;
}					t_data;

// map
int					get_map_value(t_map *map_data, int x, int y);
int					is_map_wall(t_map *map_data, int x, int y);
int					is_wall(char c);
int					is_valid_char(char c);
int					is_player_char(char c);

// game
char				*get_fps(t_data *data);
float				get_delta_time(void);
int					game_loop(t_data *data);
int					close_game(t_data *data);
void				init_data(t_data *data);
t_bool				init_mlx(t_data *data);
void				init_trig_tables(t_data *data);
float				fast_cos(t_data *data, float radian);
float				fast_sin(t_data *data, float radian);
float				normalize_radian(float radian);
int					ft_rand(void);

// door
void				toggle_door(t_data *data);

// monster
void				init_all_monster(t_data *data);
void				update_monster(t_data *data, float delta_time);
void				turn_monster_random(t_monster *monster);
int					count_monsters(t_data *data);
int					can_move_monster(t_data *data, float new_x, float new_y);
void				try_move_monster(t_data *data, t_monster *monster,
						float delta_time);
float				calculate_monster_distance(t_monster *monster,
						t_player *player);
void				sort_monsters_by_distance(t_monster_render *monsters_render,
						int count);
void				draw_single_monster(t_data *data, t_monster *monster,
						float distance);
int					init_monster_render_list(t_data *data,
						t_monster_render **monsters_render);
void				render_monster_list(t_data *data,
						t_monster_render *monsters_render, int active_count);

// player
void				move_player(t_data *data, float delta_time);
void				move_player_forward(t_data *data, float delta_time);
void				move_player_backward(t_data *data, float delta_time);
void				move_player_left(t_data *data, float delta_time);
void				move_player_right(t_data *data, float delta_time);
void				turn_player_left(t_data *data, float delta_time);
void				turn_player_right(t_data *data, float delta_time);
int					set_player_position(t_data *data, char cardinal, int x,
						int y);
int					can_move_player(t_data *data, float new_x, float new_y);
void				player_attack(t_data *data);

// hook
int					key_press(int key, t_data *data);
int					key_release(int key, t_data *data);
int					mouse_hook(int x, int y, t_data *data);
int					mouse_bouton_hook(int bouton, int x, int y, t_data *data);

// rendering
t_texture			*load_texture(void *mlx, const char *path);
int					get_texture_pixel(t_texture *tex, int x, int y);
int					load_all_textures(t_data *data);
void				draw_map(t_data *data);
void				calcul_view(t_data *data);
void				put_pixel(t_data *data, int x, int y, int color);
void				update_weapon_animation(t_data *data, float delta_time);
void				reset_weapon_animation(t_data *data);
t_texture			*get_animated_sprite(t_texture **sprites, int frame);
void				update_sprite_animation(t_data *data);
int					get_wall_color(t_direction direction);
void				draw_player(t_data *data);
void				raycast(t_data *data, float radian, t_ray_hit *hit);
void				draw_monster(t_data *data);
void				draw_view(t_data *data);
t_texture			*get_wall_texture(t_data *data, t_ray_hit hit);
int					calculate_texture_x(t_ray_hit hit, t_texture *wall_texture);
long				get_current_time_ms(void);

// parser
int					parse_file(const char *filename, t_data *data);
int					parse_map_lines(int fd, t_data *data);
int					validate_map(t_data *data);
int					parse_element(char *line, t_data *data);

#endif