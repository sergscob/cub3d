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
