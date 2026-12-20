/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamroun <aamroun@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:41:47 by aamroun           #+#    #+#             */
/*   Updated: 2026/12/20 15:39:23 by aamroun          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// note dans "keys" si une touche de jeu est enfoncee (1) ou relachee (0)
// on ne bouge pas ici : le mouvement se fait a chaque image (move.c)
void	set_key(t_keys *keys, int keycode, int value)
{
	if (keycode == XK_w)
		keys->w = value;
	else if (keycode == XK_a)
		keys->a = value;
	else if (keycode == XK_s)
		keys->s = value;
	else if (keycode == XK_d)
		keys->d = value;
	else if (keycode == XK_Left)
		keys->left = value;
	else if (keycode == XK_Right)
		keys->right = value;
}

// appelee par la mlx quand une touche est relachee
int	key_release(int keycode, t_game *game)
{
	set_key(&game->keys, keycode, 0);
	return (0);
}

// appelee quand la fenetre perd le focus (clic sur une autre fenetre)
// on "relache" tout, sinon le joueur continuerait d'avancer tout seul
int	focus_out(t_game *game)
{
	ft_bzero(&game->keys, sizeof(t_keys));
	return (0);
}
