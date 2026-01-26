#include "../../include/cub3d.h"

static int	check_extension(const char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 5)
		return (0);
	if (ft_strncmp(&filename[len - 4], ".cub", 4) != 0)
		return (0);
	return (1);
}

static void	init_data(t_data *data)
{
	data->map.no_texture = NULL;
	data->map.so_texture = NULL;
	data->map.ea_texture = NULL;
	data->map.we_texture = NULL;
	data->map.floor_color = -1;
	data->map.ceiling_color = -1;
	data->map.mp = NULL;
	data->map.w = 0;
	data->map.h = 0;
	data->player.x = -1;
	data->player.y = -1;
	data->player.dx = 1;
	data->player.dy = 1;
	data->player.radian = 0;

}

int	parse_file(const char *filename, t_data *data)
{
	int		fd;
	char	*line;
	int		elements_done;

	if (!check_extension(filename))
		return (ft_printf("Error\nInvalid file extension\n"), 0);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_printf("Error\nCannot open file\n"), 0);
	init_data(data);
	elements_done = 0;
	while (elements_done < 6)
	{
		line = get_next_line(fd, 0);
		if (!line)
			return (close(fd), ft_printf("Error\nMissing elements\n"), 0);
		if (line[0] != '\n' && !parse_element(line, &data->map))
			return (close(fd), ft_free_malloc(line), 0);
		if (line[0] != '\n')
			elements_done++;
		ft_free_malloc(line);
	}
	if (!parse_map_lines(fd, data))
		return (close(fd), 0);

	data->map.step_x = SCREEN_WIDTH / data->map.w;
	data->map.step_y = SCREEN_HEIGHT / data->map.h;
	return (close(fd), 1);
}

void	free_map_data(t_map *map_data)
{
	int	i;

	if (map_data->no_texture)
		ft_free_malloc(map_data->no_texture);
	if (map_data->so_texture)
		ft_free_malloc(map_data->so_texture);
	if (map_data->ea_texture)
		ft_free_malloc(map_data->ea_texture);
	if (map_data->we_texture)
		ft_free_malloc(map_data->we_texture);
	if (map_data->mp)
	{
		i = 0;
		while (i < map_data->h)
		{
			ft_free_malloc(map_data->mp[i]);
			i++;
		}
		ft_free_malloc(map_data->mp);
	}
}
