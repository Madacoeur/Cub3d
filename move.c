/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamroun <aamroun@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:00:17 by aamroun           #+#    #+#             */
/*   Updated: 2026/12/20 15:38:31 by aamroun          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// vrai si le joueur ne peut pas se trouver en (x, y)
// on garde une petite marge autour de lui pour ne pas coller au mur
static int	blocked(t_config *config, double x, double y)
{
	return (is_wall(config, (int)(x - WALL_MARGIN), (int)(y - WALL_MARGIN))
		|| is_wall(config, (int)(x + WALL_MARGIN), (int)(y - WALL_MARGIN))
		|| is_wall(config, (int)(x - WALL_MARGIN), (int)(y + WALL_MARGIN))
		|| is_wall(config, (int)(x + WALL_MARGIN), (int)(y + WALL_MARGIN)));
}

// essaie de deplacer le joueur de (dx, dy)
// x et y sont testes separement : contre un mur, on glisse le long
static void	try_move(t_game *game, double dx, double dy)
{
	t_player	*p;

	p = &game->player;
	if (!blocked(&game->config, p->pos_x + dx, p->pos_y))
		p->pos_x += dx;
	if (!blocked(&game->config, p->pos_x, p->pos_y + dy))
		p->pos_y += dy;
}

// fait tourner dir et plane du meme angle (en radians)
// angle positif = vers la droite (car l'axe y descend)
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

// bouge / tourne le joueur selon les touches enfoncees
// dt = temps ecoule depuis l'image precedente (en secondes)
void	update_player(t_game *game, double dt)
{
	t_player	*p;
	double		speed;

	p = &game->player;
	// vitesse en cases par seconde * temps ecoule = distance de ce tour
	speed = MOVE_SPEED * dt;
	// w / s : dans le sens du regard, ou a l'oppose
	if (game->keys.w)
		try_move(game, p->dir_x * speed, p->dir_y * speed);
	if (game->keys.s)
		try_move(game, -p->dir_x * speed, -p->dir_y * speed);
	// a / d : perpendiculaire au regard (gauche = (dir_y, -dir_x))
	if (game->keys.a)
		try_move(game, p->dir_y * speed, -p->dir_x * speed);
	if (game->keys.d)
		try_move(game, -p->dir_y * speed, p->dir_x * speed);
	// fleches : rotation
	if (game->keys.left)
		rotate_player(p, -ROT_SPEED * dt);
	if (game->keys.right)
		rotate_player(p, ROT_SPEED * dt);
}
