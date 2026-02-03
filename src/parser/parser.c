/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sskobyak <sskobyak@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:35:05 by dgibrat           #+#    #+#             */
/*   Updated: 2026/02/03 19:22:17 by sskobyak         ###   ########.fr       */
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

static int	check_all_elements(t_data *data)
{
	if (!data->assets_paths.tex_n_path)
		return (ft_printf("Error\nInvalid texture NO\n"), 0);
	if (!data->assets_paths.tex_s_path)
		return (ft_printf("Error\nInvalid texture SO\n"), 0);
	if (!data->assets_paths.tex_e_path)
		return (ft_printf("Error\nInvalid texture EA\n"), 0);
	if (!data->assets_paths.tex_w_path)
		return (ft_printf("Error\nInvalid texture WE\n"), 0);
	if (data->map.floor_color == -1)
		return (ft_printf("Error\nInvalid floor color\n"), 0);
	if (data->map.ceiling_color == -1)
		return (ft_printf("Error\nInvalid ceiling color\n"), 0);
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
	while (elements_done < 6)
	{
		line = get_next_line(fd, 0);
		if (!line)
			return (close(fd), ft_printf("Error\nMissing elements\n"), 0);
		if (line[0] != '\n' && !parse_element(line, data))
			return (close(fd), ft_free_malloc(line), 0);
		if (line[0] != '\n')
			elements_done++;
		ft_free_malloc(line);
	}
	if (!check_all_elements(data))
		return (0);
	if (!parse_map_lines(fd, data))
		return (close(fd), 0);
	return (close(fd), 1);
}
