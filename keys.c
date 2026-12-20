/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamroun <aamroun@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:00:00 by aamroun           #+#    #+#             */
/*   Updated: 2026/11/25 12:00:00 by aamroun          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

int	key_release(int keycode, t_game *game)
{
	set_key(&game->keys, keycode, 0);
	return (0);
}

int	focus_out(t_game *game)
{
	ft_bzero(&game->keys, sizeof(t_keys));
	return (0);
}
