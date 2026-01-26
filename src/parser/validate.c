#include "../../include/cub3d.h"

static int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static int	is_valid_char(char c)
{
	return (c == '0' || c == '1' || c == ' ' || is_player_char(c))
}

static int	check_char(int x, int y, s_data *data)
{
	int len;
    char **mp;
    
    mp = data->map_data.mp;
	if (!is_valid_char(mp[y][x]))
		return (ft_printf("Error\nInvalid character in map\n"), 0);
    if (is_player_char(mp[y][x]))
    {
        if (data->player_data->x > 0)
            return (ft_printf("Error\nMultiple players\n"), 0);
        player->spawn_dir = map_data->map[y][x];
        player->x = x + 0.5;
        player->y = y + 0.5;
        map_data->map[y][x] = '0';
        found = 1;
    }

	if (map[y][x] == '0' || map[y][x] == 'N' || map[y][x] == 'S'
		|| map[y][x] == 'E' || map[y][x] == 'W')
	{
		if (y == 0 || y == height - 1)
			return (ft_printf("Error\nMap not closed (top/bottom)\n"), 0);
		len = ft_strlen(map[y]);
		if (x == 0 || x == len - 1)
			return (ft_printf("Error\nMap not closed (sides)\n"), 0);
		if (x >= (int)ft_strlen(map[y - 1]) || map[y - 1][x] == ' ')
			return (ft_printf("Error\nMap not closed (above)\n"), 0);
		if (x >= (int)ft_strlen(map[y + 1]) || map[y + 1][x] == ' ')
			return (ft_printf("Error\nMap not closed (below)\n"), 0);
		if (map[y][x - 1] == ' ' || map[y][x + 1] == ' ')
			return (ft_printf("Error\nMap not closed (horizontal)\n"), 0);
	}
	return (1);
}

int	validate_map(t_map *map_data, t_player *player)
{
	int	x;
	int	y;

	y = 0;
	while (y < map_data->height)
	{
		x = 0;
		while (map_data->map[y][x])
		{
			if (!check_char(map_data->map, x, y, map_data->height))
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}
