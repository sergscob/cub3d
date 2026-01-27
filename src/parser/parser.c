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
	data->map.tex_n_path = NULL;
	data->map.tex_s_path = NULL;
	data->map.tex_w_path = NULL;
	data->map.tex_e_path = NULL;

	data->map.tex_n = NULL;
	data->map.tex_s = NULL;
	data->map.tex_e = NULL;
	data->map.tex_w = NULL;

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
	return (close(fd), 1);
}

void	free_map_data(t_data *data)
{
	int	i;

	if (data->map.tex_n_path)
		ft_free_malloc(data->map.tex_n_path);
	if (data->map.tex_s_path)
		ft_free_malloc(data->map.tex_s_path);
	if (data->map.tex_e_path)
		ft_free_malloc(data->map.tex_e_path);
	if (data->map.tex_w_path)
		ft_free_malloc(data->map.tex_w_path);
	if (data->map.mp)
	{
		i = 0;
		while (i < data->map.h)
		{
			ft_free_malloc(data->map.mp[i]);
			i++;
		}
		ft_free_malloc(data->map.mp);
	}
	if (data->map.tex_n)
		free_texture(data->mlx, data->map.tex_n);
	if (data->map.tex_s)
		free_texture(data->mlx, data->map.tex_s);
	if (data->map.tex_e)
		free_texture(data->mlx, data->map.tex_e);
	if (data->map.tex_w)
		free_texture(data->mlx, data->map.tex_w);

}
