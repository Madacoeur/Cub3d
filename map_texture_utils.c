/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_texture_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rzimaeva <rzimaeva@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 14:20:44 by rzimaeva          #+#    #+#             */
/*   Updated: 2026/11/26 13:53:39 by rzimaeva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	parse_texture(char *line, int *i, char **dest, int len)
{
	int	start;

	*i += len;
	while (line[*i] == ' ' || line[*i] == '\t')
		(*i)++;
	if (!line[*i])
		return (1);
	start = *i;
	while (line[*i] && line[*i] != ' ' && line[*i] != '\t')
		(*i)++;
	*dest = ft_substr(line, start, *i - start);
	while (line[*i] == ' ' || line[*i] == '\t')
        (*i)++;
	if (line[*i])
		return (ft_putstr_fd("Error\nExtra argument.\n", 2), -1);
	return (1);
}

int	map_exist(int ac, char **av, int *fd)
{
	int	len;

	if (ac != 2)
	{
		ft_putstr_fd("Error\nWrong arguments number.\n", 2);
		return (1);
	}
	len = ft_strlen(av[1]);
	if (len < 5 || av[1][len - 5] == '/'
		|| ft_strncmp(&av[1][len - 4], ".cub", 4) != 0)
	{
		ft_putstr_fd("Error\nInvalid file extension.\n", 2);
		return (1);
	}
	*fd = open(av[1], O_RDONLY);
	if (*fd < 0)
	{
		ft_putstr_fd("Error\nFail to open file.\n", 2);
		return (1);
	}
	return (0);
}

int	is_map_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (!line[i])
		return (0);
	if ((!ft_strncmp(&line[i], "NO", 2)
			|| !ft_strncmp(&line[i], "SO", 2)
			|| !ft_strncmp(&line[i], "EA", 2)
			|| !ft_strncmp(&line[i], "WE", 2))
		&& (line[i + 2] == ' ' || line[i + 2] == '\t'))
		return (0);
	if ((line[i] == 'F' || line[i] == 'C')
		&& (line[i + 1] == ' ' || line[i + 1] == '\t'))
		return (0);
	return (1);
}

void remove_newline(char *line)
{
    char *eof;

    if (!line)
        return ;
    eof = ft_strchr(line, '\n');
	if (eof)
			*eof = '\0';
}
