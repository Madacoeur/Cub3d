/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rzimaeva <rzimaeva@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 12:44:04 by rzimaeva          #+#    #+#             */
/*   Updated: 2026/11/26 16:11:45 by rzimaeva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	double_def_tex(char *name, char *texture, t_game *game, int fd)
{
	(void)game;
    (void)fd;
	if (texture != NULL)
	{
		ft_putstr_fd("Error\nDouble definition of ", 2);
		write(2, name, ft_strlen(name));
		write(2, ".\n", 2);
		return(0);
	}
	return (1);
}

int	double_def_col(char *name, int color, t_game *game, int fd)
{
	(void)game;
    (void)fd;
	if (color == 1)
	{
		ft_putstr_fd("Error\nDouble definition of ", 2);
		write(2, name, ft_strlen(name));
		write(2, ".\n", 2);
		cleanup_parsing(game, fd);
		return(0);
	}
	return (1);
}

void init_struct(t_game *game)
{
	*game = (t_game){0};
}

int	check_textures(t_game *game)
{
	if (!game->no_texture || !game->so_texture || !game->ea_texture
		|| !game->we_texture || !game->f_already_def || !game->c_already_def)
	{
		ft_putstr_fd("Error\nMissing texture or color.\n", 2);
		return (1);
	}
	return (0);
}

void check_unknown_id(char *line, t_game *game, int fd)
{
    int i;

    i = 0;
    while ((line[i] == ' ' || line[i] == '\t') && line[i])
        i++;
    if (line[i])
    {
        ft_putstr_fd("Error\nUnknown identifier.\n", 2);
        free(line);
        cleanup_parsing(game, fd);
        exit(1);
    }
}
