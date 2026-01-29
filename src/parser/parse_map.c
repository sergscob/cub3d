/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:20:43 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/29 10:52:29 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static void	normalize_map_width(t_map *map_data)
{
	int	i;
	int	len;

	i = 0;
	while (i < map_data->h)
	{
		len = ft_strlen(map_data->mp[i]);
		if (len < map_data->w)
		{
			map_data->mp[i] = ft_realloc(map_data->mp[i], len + 1, map_data->w
					+ 1);
			while (len < map_data->w)
			{
				map_data->mp[i][len] = VIDE;
				len++;
			}
			map_data->mp[i][len] = '\0';
		}
		i++;
	}
}

static int	get_map_line(int fd, t_data *data, int *count)
{
	char	*line;
	int		len;

	line = get_next_line(fd, 0);
	if (!line || line[0] == 0 || (line[0] == '\n' && *count))
		return (1);
	if (line[0] == '\n' && !(*count))
		return (0);
	len = ft_strlen(line);
	if (line[len - 1] == '\n')
		line[len - 1] = '\0';
	data->map.mp = (char **)ft_realloc(data->map.mp, sizeof(char *) * *count,
			sizeof(char *) * (*count + 2));
	if (!data->map.mp)
		return (ft_printf("Error\nMemory reallocation failed\n"), 0);
	data->map.mp[*count] = line;
	if ((int)ft_strlen(line) > data->map.w)
		data->map.w = ft_strlen(line);
	(*count)++;
	return (0);
}

int	parse_map_lines(int fd, t_data *data)
{
	int	count;

	count = 0;
	while (1)
	{
		if (get_map_line(fd, data, &count))
			break ;
	}
	if (count == 0)
		return (ft_printf("Error\nNo map found\n"), 0);
	data->map.h = count;
	data->map.mp[count] = NULL;
	normalize_map_width(&data->map);
	if (!validate_map(data))
		return (0);
	ft_printf("Map OK\n");
	return (1);
}
