int	validate_map(t_map *map_data, t_player *player);

static int	count_map_lines(int fd)
{
	char	*line;
	int		count;

	count = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (line[0] != '\n')
			count++;
		free(line);
	}
	return (count);
}

static char	**read_map(int fd, int height)
{
	char	**map;
	char	*line;
	int		i;
	int		len;

	map = (char **)malloc(sizeof(char *) * (height + 1));
	if (!map)
		return (NULL);
	i = 0;
	while (i < height)
	{
		line = get_next_line(fd);
		if (!line)
			return (NULL);
		if (line[0] == '\n')
		{
			free(line);
			continue ;
		}
		len = ft_strlen(line);
		if (line[len - 1] == '\n')
			line[len - 1] = '\0';
		map[i] = line;
		i++;
	}
	map[i] = NULL;
	return (map);
}

static int	get_map_width(char **map)
{
	int	i;
	int	max;
	int	len;

	i = 0;
	max = 0;
	while (map[i])
	{
		len = ft_strlen(map[i]);
		if (len > max)
			max = len;
		i++;
	}
	return (max);
}

int	parse_map_lines(int fd, t_map *map_data, t_player *player)
{
	int	height;
	int	current_pos;

	current_pos = lseek(fd, 0, SEEK_CUR);
	height = count_map_lines(fd);
	if (height == 0)
		return (ft_printf("Error\nNo map found\n"), 0);
	lseek(fd, current_pos, SEEK_SET);
	map_data->map = read_map(fd, height);
	if (!map_data->map)
		return (ft_printf("Error\nMap reading failed\n"), 0);
	map_data->height = height;
	map_data->width = get_map_width(map_data->map);
	if (!validate_map(map_data, player))
		return (0);
	return (1);
}
