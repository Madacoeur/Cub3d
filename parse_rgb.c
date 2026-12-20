/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_rgb.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rzimaeva <rzimaeva@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/23 13:03:00 by rzimaeva          #+#    #+#             */
/*   Updated: 2026/11/20 17:58:11 by rzimaeva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int parse_rgb_value(char *line, int *i, int *stock)
{
    *stock = 0;
    if (line[*i] < '0' || line[*i] > '9')
        return (0);
    while (line[*i] >= '0' && line[*i] <= '9')
    {
        if (*stock * 10 + line[*i] - '0' > 255)
            return (0);
        *stock = (*stock) * 10 + line[*i] - 48;
        (*i)++;
    }
    return (1);
}

int	rgb_separator(char *line, int *i, int j)
{
	while (line[*i] == ' ' || line[*i] == '\t')
		(*i)++;
	if (j < 2)
	{
		if (line[*i] != ',')
			return (0);
		(*i)++;
	}
	else if (line[*i] != '\0')
		return (0);
	return (1);
}

int rgb_loop(char *line, t_game *game, int *i, char type)
{
    int stock;
    int j;

    j = 0;
    while (j < 3)
    {
        while (line[*i] == '\t' || line[*i] == ' ')
            (*i)++;
        if (!parse_rgb_value(line, i, &stock))
            return (0);
        if (type == 'F')
            game->floor_color[j] = stock;
        else
            game->ceiling_color[j] = stock;
        if (!rgb_separator(line, i, j))
			return (0);
		j++;
    }
    if (type == 'F')
        game->f_already_def = 1;
    else
        game->c_already_def = 1;
    return (1);
}

int parse_color(char *line, t_game *game)
{
    int i;
    char type;

    i = 0;
    while (line[i] == '\t' || line[i] == ' ')
        i++;
    type = line[i];
    i++;
    return (rgb_loop(line, game, &i, type));
}

