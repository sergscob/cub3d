#include "../../include/cub3d.h"

static int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

int	is_wall(char c)
{
	return (c == WALL || c == WALL_SPRITE || c == DOOR_CLOSED);
}


static int	is_valid_char(char c)
{
	return (c == '0' || is_wall(c) || c == VIDE || is_player_char(c) || 
			c == DOOR_CLOSED || c == DOOR_OPEN || c == 'M');
}

static int	check_char(int x, int y, t_data *data)
{
	int len;
    char **mp;
    
    mp = data->map.mp;
	if (!is_valid_char(mp[y][x]))
		return (ft_printf("Error\nInvalid character in map\n"), 0);
    if (is_player_char(mp[y][x]))
    {
        if (data->player.x > 0)
            return (ft_printf("Error\nMultiple players\n"), 0);
		if (mp[y][x]=='N')
			data->player.radian = 3 * PI / 2;
		if (mp[y][x]=='E')
			data->player.radian = 0;
		if (mp[y][x]=='S')
			data->player.radian = PI / 2;
		if (mp[y][x]=='W')
			data->player.radian = PI;
        data->player.x = x + 0.5;
        data->player.y = y + 0.5;
        mp[y][x] = '0';
    }

	if (mp[y][x] == '0' || is_player_char(mp[y][x]))
	{
		if (y == 0 || y == data->map.h - 1)
			return (ft_printf("Error\nMap not closed (top/bottom)\n"), 0);
		len = ft_strlen(mp[y]);
		if (x == 0 || x == len - 1)
			return (ft_printf("Error\nMap not closed (sides)\n"), 0);
		if (x >= (int)ft_strlen(mp[y - 1]) || mp[y - 1][x] == VIDE)
			return (ft_printf("Error\nMap not closed (above)\n"), 0);
		if (x >= (int)ft_strlen(mp[y + 1]) || mp[y + 1][x] == VIDE)
			return (ft_printf("Error\nMap not closed (below)\n"), 0);
		if (mp[y][x - 1] == VIDE || mp[y][x + 1] == VIDE)
			return (ft_printf("Error\nMap not closed (horizontal)\n"), 0);
	}
	return (1);
}

static int	check_all_elements(t_map *map_data)
{
	if (!map_data->tex_n_path || !map_data->tex_s_path
		|| !map_data->tex_e_path || !map_data->tex_w_path)
		return (0);
	if (map_data->floor_color == -1)
		return (ft_printf("Error\nInvalid floor color\n"), 0);
	if (map_data->ceiling_color == -1)
		return (ft_printf("Error\nInvalid ceiling color\n"), 0);
	return (1);
}

int	validate_map(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < data->map.h)
	{
		x = 0;
		while (data->map.mp[y][x])
		{
			if (!check_char(x, y, data))
				return (0);
			x++;
		}
		y++;
	}
	if (!check_all_elements(&data->map))
		return (0);
    if (data->player.x < 0)
		return (ft_printf("Error\nPlayer not found\n"), 0);

	return (1);
}

