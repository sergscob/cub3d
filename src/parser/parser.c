/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:35:05 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/27 16:35:25 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
	while (elements_done < 10)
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
	return (close(fd), 1);
}
