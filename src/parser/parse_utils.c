/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sskobyak <sskobyak@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 10:26:56 by dgibrat           #+#    #+#             */
/*   Updated: 2026/02/03 19:21:07 by sskobyak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static char	*skip_spaces(char *str)
{
	while (*str == ' ' || *str == '\t')
		str++;
	return (str);
}

static char	*get_path(char *line)
{
	char	*start;
	char	*end;
	int		len;

	start = skip_spaces(line);
	end = start;
	while (*end && *end != '\n' && *end != ' ' && *end != '\t')
		end++;
	len = end - start;
	return (ft_substr(start, 0, len));
}

static int	parse_color(char *line)
{
	int		r;
	int		g;
	int		b;
	char	**rgb;

	line = skip_spaces(line);
	rgb = ft_split(line, ',');
	if (!rgb || !rgb[0] || !rgb[1] || !rgb[2] || rgb[3])
		return (ft_free_tab((void **)rgb), -1);
	if (!ft_isdigit(rgb[0][0]) || !ft_isdigit(rgb[1][0])
		|| !ft_isdigit(rgb[2][0]))
		return (-1);
	r = ft_atoi(rgb[0]);
	g = ft_atoi(rgb[1]);
	b = ft_atoi(rgb[2]);
	ft_free_tab((void **)rgb);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
		return (-1);
	return ((r << 16) | (g << 8) | b);
}

static int set_path(char **path, char *from, char *name)
{
	if (*path)
		return (ft_printf("Error\nDuplicate %s texture path \n", name), 0);
	*path = from;
	return (1);
}

int	parse_element(char *line, t_data *data)
{
	if (ft_strncmp(line, "NO ", 3) == 0)
		return set_path(&data->assets_paths.tex_n_path, get_path(line + 3), "NO");
	else if (ft_strncmp(line, "SO ", 3) == 0)
		return set_path(&data->assets_paths.tex_s_path, get_path(line + 3), "SO");
	else if (ft_strncmp(line, "WE ", 3) == 0)
		return set_path(&data->assets_paths.tex_w_path, get_path(line + 3), "WE");
	else if (ft_strncmp(line, "EA ", 3) == 0)
		return set_path(&data->assets_paths.tex_e_path, get_path(line + 3), "EA");
	else if (ft_strncmp(line, "F ", 2) == 0)
		if (data->map.floor_color != -1)
			return (ft_printf("Error\nDuplicate floor color\n"), 0);
		else
			data->map.floor_color = parse_color(line + 2);
	else if (ft_strncmp(line, "C ", 2) == 0)
		if (data->map.ceiling_color != -1)
			return (ft_printf("Error\nDuplicate ceiling color\n"), 0);
		else	
			data->map.ceiling_color = parse_color(line + 2);
	else
		return (ft_printf("Error\nUnknown element\n"), 0);
	return (1);
}
