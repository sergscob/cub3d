int	parse_element(char *line, t_map *map_data)
{
	if (ft_strncmp(line, "NO ", 3) == 0)
		map_data->no_texture = get_path(line + 3);
	else if (ft_strncmp(line, "SO ", 3) == 0)
		map_data->so_texture = get_path(line + 3);
	else if (ft_strncmp(line, "WE ", 3) == 0)
		map_data->we_texture = get_path(line + 3);
	else if (ft_strncmp(line, "EA ", 3) == 0)
		map_data->ea_texture = get_path(line + 3);
	else if (ft_strncmp(line, "F ", 2) == 0)
	{
		map_data->floor_color = parse_color(line + 2);
		if (map_data->floor_color == -1)
			return (ft_printf("Error\nInvalid floor color\n"), 0);
	}
	else if (ft_strncmp(line, "C ", 2) == 0)
	{
		map_data->ceiling_color = parse_color(line + 2);
		if (map_data->ceiling_color == -1)
			return (ft_printf("Error\nInvalid ceiling color\n"), 0);
	}
	else
		return (ft_printf("Error\nUnknown element\n"), 0);
	return (1);
}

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

static void	init_map_data(t_map *map_data)
{
	map_data->no_texture = NULL;
	map_data->so_texture = NULL;
	map_data->ea_texture = NULL;
	map_data->we_texture = NULL;
	map_data->floor_color = -1;
	map_data->ceiling_color = -1;
	map_data->map = NULL;
	map_data->width = 0;
	map_data->height = 0;
}

int	parse_map_lines(int fd, t_map *map_data, t_player *player);

int	parse_file(const char *filename, t_map *map_data, t_player *player)
{
	int		fd;
	char	*line;
	int		elements_done;

	if (!check_extension(filename))
		return (ft_printf("Error\nInvalid file extension\n"), 0);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_printf("Error\nCannot open file\n"), 0);
	init_map_data(map_data);
	elements_done = 0;
	while (elements_done < 6)
	{
		line = get_next_line(fd);
		if (!line)
			return (close(fd), ft_printf("Error\nMissing elements\n"), 0);
		if (line[0] != '\n' && !parse_element(line, map_data))
			return (close(fd), free(line), 0);
		if (line[0] != '\n')
			elements_done++;
		free(line);
	}
	if (!parse_map_lines(fd, map_data, player))
		return (close(fd), 0);
	return (close(fd), 1);
}

void	free_map_data(t_map *map_data)
{
	int	i;

	if (map_data->no_texture)
		free(map_data->no_texture);
	if (map_data->so_texture)
		free(map_data->so_texture);
	if (map_data->ea_texture)
		free(map_data->ea_texture);
	if (map_data->we_texture)
		free(map_data->we_texture);
	if (map_data->map)
	{
		i = 0;
		while (i < map_data->height)
		{
			free(map_data->map[i]);
			i++;
		}
		free(map_data->map);
	}
}
