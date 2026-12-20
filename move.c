/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamroun <aamroun@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:00:00 by aamroun           #+#    #+#             */
/*   Updated: 2026/11/25 12:00:00 by aamroun          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	blocked(t_game *game, double x, double y)
{
	return (is_wall(game, (int)(x - WALL_MARGIN), (int)(y - WALL_MARGIN))
		|| is_wall(game, (int)(x + WALL_MARGIN), (int)(y - WALL_MARGIN))
		|| is_wall(game, (int)(x - WALL_MARGIN), (int)(y + WALL_MARGIN))
		|| is_wall(game, (int)(x + WALL_MARGIN), (int)(y + WALL_MARGIN)));
}

static void	try_move(t_game *game, double dx, double dy)
{
	t_player	*p;

	p = &game->player;
	if (!blocked(game, p->pos_x + dx, p->pos_y))
		p->pos_x += dx;
	if (!blocked(game, p->pos_x, p->pos_y + dy))
		p->pos_y += dy;
}

static void	rotate_player(t_player *p, double angle)
{
	double	old_x;

	old_x = p->dir_x;
	p->dir_x = p->dir_x * cos(angle) - p->dir_y * sin(angle);
	p->dir_y = old_x * sin(angle) + p->dir_y * cos(angle);
	old_x = p->plane_x;
	p->plane_x = p->plane_x * cos(angle) - p->plane_y * sin(angle);
	p->plane_y = old_x * sin(angle) + p->plane_y * cos(angle);
}

void	update_player(t_game *game, double dt)
{
	t_player	*p;
	double		speed;

	p = &game->player;
	speed = MOVE_SPEED * dt;
	if (game->keys.w)
		try_move(game, p->dir_x * speed, p->dir_y * speed);
	if (game->keys.s)
		try_move(game, -p->dir_x * speed, -p->dir_y * speed);
	if (game->keys.a)
		try_move(game, p->dir_y * speed, -p->dir_x * speed);
	if (game->keys.d)
		try_move(game, -p->dir_y * speed, p->dir_x * speed);
	if (game->keys.left)
		rotate_player(p, -ROT_SPEED * dt);
	if (game->keys.right)
		rotate_player(p, ROT_SPEED * dt);
}
