/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamroun <aamroun@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 19:48:41 by aamroun           #+#    #+#             */
/*   Updated: 2026/11/14 12:00:00 by aamroun          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	init_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (1);
	game->win = mlx_new_window(game->mlx, WIN_WIDTH, WIN_HEIGHT, "cub3D");
	if (!game->win)
		return (1);
	// cree une image vide de la taille de la fenetre (on dessinera dedans)
	game->screen.ptr = mlx_new_image(game->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!game->screen.ptr)
		return (1);
	// recupere l'adresse des pixels + remplit bpp, line_len et endian
	game->screen.addr = mlx_get_data_addr(game->screen.ptr,
			&game->screen.bpp, &game->screen.line_len, &game->screen.endian);
	if (!game->screen.addr)
		return (1);
	// on note la taille nous-memes (la mlx ne le fait pas)
	game->screen.width = WIN_WIDTH;
	game->screen.height = WIN_HEIGHT;
	return (0);
}

int	close_game(t_game *game)
{
	free_game(game);
	exit(0);
	return (0);
}

// appelee par la mlx quand une touche est enfoncee
int	key_press(int keycode, t_game *game)
{
	if (keycode == XK_Escape)
		close_game(game);
	// w a s d et fleches : on retient juste que la touche est enfoncee
	set_key(&game->keys, keycode, 1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_game	game;
	int		fd;

	// parsing de la binome : remplit game (textures, couleurs, map)
	// en cas d'erreur il affiche le message et libere deja tout
	init_struct(&game);
	if (map_exist(argc, argv, &fd))
		return (1);
	if (read_map(fd, &game))
		return (1);
	// position et orientation de depart du joueur (lues dans la map)
	init_player(&game);
	if (init_game(&game))
		exit_error(&game, "mlx initialisation failed");
	// charge les 4 fichiers .xpm (erreur si un chemin est faux)
	if (load_textures(&game))
		exit_error(&game, "cannot load a wall texture (NO, SO, WE or EA)");
	// 2 = touche enfoncee, 3 = touche relachee, 10 = perte du focus
	mlx_hook(game.win, 2, 1L << 0, key_press, &game);
	mlx_hook(game.win, 3, 1L << 1, key_release, &game);
	mlx_hook(game.win, 10, 1L << 21, focus_out, &game);
	mlx_hook(game.win, 17, 0, close_game, &game);
	// la mlx appellera render() en boucle, des qu'elle n'a rien a faire
	mlx_loop_hook(game.mlx, render, &game);
	mlx_loop(game.mlx);
	return (0);
}
