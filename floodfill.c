/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   floodfill.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rzimaeva <rzimaeva@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 13:29:31 by rzimaeva          #+#    #+#             */
/*   Updated: 2026/11/26 11:50:14 by rzimaeva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	flood_fill(char **grid, t_game *game, int y, int x)
{
	if (y < 0 || y >= game->height || x < 0 || x >= game->width)
		return (0);
    if (x >= (int)ft_strlen(grid[y]))
		return (0);
	if (grid[y][x] == '1' || grid[y][x] == 'V')
		return (1);
	if (grid[y][x] == ' ')
		return (0);
	grid[y][x] = 'V';
	if (!flood_fill(grid, game, y - 1, x))
		return (0);
	if (!flood_fill(grid, game, y + 1, x))
		return (0);
	if (!flood_fill(grid, game, y, x - 1))
		return (0);
	if (!flood_fill(grid, game, y, x + 1))
		return (0);
	return (1);
}

int	find_player(t_game *game, int *py, int *px)
{
	int	y;
	int	x;

	*py = -1;
	*px = -1;
	y = 0;
	while (y < game->height && *py == -1)
	{
		x = 0;
		while (game->map[y][x])
		{
			if (character_pos(game->map[y][x]))
			{
				*py = y;
				*px = x;
				break ;
			}
			x++;
		}
		y++;
	}
	if (*py == -1 || *px == -1)
		return (0);
	return (1);
}

char	**copy_grid(t_game	*game)
{
	char	**grid;
	int		y;

	grid = malloc(sizeof(char *) * (game->height + 1));
	if (!grid)
		return (NULL);
	y = 0;
	while (y < game->height)
	{
		grid[y] = ft_strdup(game->map[y]);
		if (!grid[y])
		{
			while (--y >= 0)
				free(grid[y]);
			free(grid);
			return (NULL);
		}
		y++;
	}
	grid[game->height] = NULL;
	return (grid);
}

static int	check_isolated_zeros(char **grid, t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (grid[y][x])
		{
			if (grid[y][x] == '0' && !flood_fill(grid, game, y, x))
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}

int	map_closed_verif(t_game *game)
{
	char	**grid;
	int		py;
	int		px;
	int		is_closed;

	if (!find_player(game, &py, &px))
		return (ft_putstr_fd("Error\nInvalid map\n", 2), 0);
	grid = copy_grid(game);
	if (!grid)
		return (0);
	is_closed = flood_fill(grid, game, py, px);
	if (is_closed)
		is_closed = check_isolated_zeros(grid, game);
	free_grid(grid, game);
	if (!is_closed)
		ft_putstr_fd("Error\nMap is not closed\n", 2);
	return (is_closed);
}
