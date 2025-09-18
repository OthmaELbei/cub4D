/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oelbied <oelbied@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 15:43:53 by sidrissi          #+#    #+#             */
/*   Updated: 2025/09/18 15:22:34 by oelbied          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	second_map(t_data *data)
{
	int		fd;
	char	*line;
	int		count;
	int		flag;

	flag = 0;
	fd = open("map/map.cub", O_RDONLY);
	if (fd < 0)
		return (ft_putstr_fd("fd error\n", STDERR_FILENO), 1337);
	count = 0;
	line = get_next_line(fd);
	while (line != NULL && count < 6)
	{
		if (ft_strstr(line, data->v_map.ceil)
			|| ft_strstr(line, data->v_map.floor)
			|| ft_strstr(line, data->v_map.north)
			|| ft_strstr(line, data->v_map.south)
			|| ft_strstr(line, data->v_map.west)
			|| ft_strstr(line, data->v_map.east))
		{
			count++;
			free(line);
		}
		else
			free(line);
		line = get_next_line(fd);
	}
	if (NULL == line)
		return (1337);
	if (store_map(data, line, fd, &flag))
		return (1337);
	return (close(fd), 0);
}

int	check_first_part(int fd, int count, t_data *data)
{
	char	*line;
	int		n_count;
	char	*new_line;

	n_count = 0;
	fd = open("map/map.cub", O_RDONLY);
	if (fd < 0)
		return (ft_putstr_fd("fd error\n", STDERR_FILENO), 1337);
	while (((line = get_next_line(fd)) != NULL) && n_count != 6)
	{
		if (ft_strcmp(line, "\n"))
		{
			new_line = ft_strtrim(line, "\n");
			n_count = check_line(data, new_line, &count);
			if (n_count == 1337)
				return (free(line), free(new_line), 1337);
			(free(line), free(new_line));
		}
		else
			free(line);
	}
	if (n_count != 6)
		return (free(line), 1);
	return (close(fd), free(line), 0);
}

int	ft_parsing(char *map, t_data *data)
{
	int	fd;
	int	count;
	int	fd_map;

	fd_map = open(map, O_RDONLY);
	if (fd_map < 0)
		return (1337);
	close (fd_map);
	fd = 0;
	count = 0;
	if (check_extention(map))
		return (1);
	if (check_first_part(fd, count, data))
	{
		return (free_v_map(&data->v_map), free(data->v_map._join_map_lines), 1);
	}
	return (0);
}

int	main(int ac, char **av)
{
	t_data	data;
	char	**string;

	(void)ac;
	ft_memset(&data, 0, sizeof(t_data));
	string = men();
	if ((!av[1]) || ft_parsing(av[1], &data) || string == NULL)
		return (free_2d_array(string), ft_putstr_fd("map not valid!\n", 2), 1);
	data.map = check_map(string);
	if (NULL == data.map)
		return (ft_putstr_fd("Error: check_map data\n", 2),
			free_all(&data), 1337);
	if (init_window(&data))
		return (free_all(&data), ft_putstr_fd("ERROR: init_window!\n", 2), 1);
	free_all(&data);
	return (0);
}
