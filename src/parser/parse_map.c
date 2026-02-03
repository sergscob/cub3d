/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sskobyak <sskobyak@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:20:43 by dgibrat           #+#    #+#             */
/*   Updated: 2026/02/03 19:49:27 by sskobyak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	normalize_map_width(t_map *map_data)
{
	int	i;
	int	len;

	i = 0;
	while (i < map_data->height)
	{
		len = ft_strlen(map_data->grid[i]);
		if (len < map_data->width)
		{
			map_data->grid[i] = ft_realloc(map_data->grid[i], len + 1,
					map_data->width + 1);
			while (len < map_data->width)
			{
				map_data->grid[i][len] = VIDE;
				len++;
			}
			map_data->grid[i][len] = '\0';
		}
		i++;
	}
}

static int	get_map_line(int fd, t_data *data, int *count)
{
	char	*line;
	int		len;

	line = get_next_line(fd, 0);
	if (!line || line[0] == 0)
		return (1);
	if (line[0] == '\n' && !(*count))
		return (0);
	len = ft_strlen(line);
	if (line[len - 1] == '\n')
		line[len - 1] = '\0';

	if (ft_strncmp(line, "NO ", 3) == 0 || ft_strncmp(line, "SO ", 3) == 0
		|| ft_strncmp(line, "WE ", 3) == 0 || ft_strncmp(line, "EA ", 3) == 0
		|| ft_strncmp(line, "F ", 2) == 0 || ft_strncmp(line, "C ", 2) == 0)
		return (ft_printf("Error\nDuplicate element\n"), -1);

	data->map.grid = (char **)ft_realloc(data->map.grid, sizeof(char *)
			* *count, sizeof(char *) * (*count + 2));
	if (!data->map.grid)
		return (ft_printf("Error\nMemory reallocation failed\n"), -1);
	data->map.grid[*count] = line;
	if ((int)ft_strlen(line) > data->map.width)
		data->map.width = ft_strlen(line);
	(*count)++;
	return (0);
}

int	parse_map_lines(int fd, t_data *data)
{
	int	count;
	int	ret;

	count = 0;
	while (1)
	{
		// ft_printf("Reading map line %d\n", count + 1);
		ret = get_map_line(fd, data, &count);
		if (ret)
			break ;
	}
	if (ret == -1)
		return (0);
	if (count == 0)
		return (ft_printf("Error\nNo map found\n"), 0);
	data->map.height = count;
	data->map.grid[count] = NULL;
	normalize_map_width(&data->map);
	if (!validate_map(data))
		return (0);
	ft_printf("Map OK\n");
	return (1);
}
