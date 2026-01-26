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
	if (!rgb || !rgb[0] || !rgb[1] || !rgb[2])
		return (ft_free_tab(rgb), -1);
	r = ft_atoi(rgb[0]);
	g = ft_atoi(rgb[1]);
	b = ft_atoi(rgb[2]);
	ft_free_tab(rgb);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
		return (-1);
	return ((r << 16) | (g << 8) | b);
}
