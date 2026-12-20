/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamroun <aamroun@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 12:00:00 by aamroun           #+#    #+#             */
/*   Updated: 2026/11/15 12:00:00 by aamroun          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// heure actuelle en secondes (avec les microsecondes apres la virgule)
static double	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec + tv.tv_usec / 1000000.0);
}

// temps ecoule depuis l'image precedente, en secondes
// sert a avancer a la meme vitesse quel que soit le pc
static double	get_delta_time(t_game *game)
{
	double	now;
	double	dt;

	now = get_time();
	dt = now - game->last_time;
	game->last_time = now;
	// 1re image, ou fenetre restee figee : on limite le saut
	if (dt > 0.1)
		dt = 0.1;
	return (dt);
}

// dessine une image complete puis l'affiche dans la fenetre
// appelee en boucle par la mlx (mlx_loop_hook dans main.c)
int	render(t_game *game)
{
	t_ray	ray;
	int		x;

	// 0. on bouge le joueur selon les touches enfoncees
	update_player(game, get_delta_time(game));
	// 1. pour chaque colonne : un rayon, puis on dessine la colonne
	x = 0;
	while (x < WIN_WIDTH)
	{
		cast_ray(game, &ray, x);
		draw_column(game, &ray, x);
		x++;
	}
	// 2. on envoie toute l'image a la fenetre, coin haut gauche en (0, 0)
	mlx_put_image_to_window(game->mlx, game->win, game->screen.ptr, 0, 0);
	return (0);
}
