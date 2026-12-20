/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamroun <aamroun@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 12:00:00 by aamroun           #+#    #+#             */
/*   Updated: 2026/11/15 12:00:00 by aamroun          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_direction(t_player *player, double dir_x, double dir_y)
{
	player->dir_x = dir_x;
	player->dir_y = dir_y;
	player->plane_x = -dir_y * FOV_PLANE;
	player->plane_y = dir_x * FOV_PLANE;
}

void	init_player(t_game *game)
{
	int		px;
	int		py;
	char	dir;

	find_player(game, &py, &px);
	dir = game->map[py][px];
	game->player.pos_x = px + 0.5;
	game->player.pos_y = py + 0.5;
	if (dir == 'N')
		set_direction(&game->player, 0, -1);
	else if (dir == 'S')
		set_direction(&game->player, 0, 1);
	else if (dir == 'E')
		set_direction(&game->player, 1, 0);
	else
		set_direction(&game->player, -1, 0);
}
