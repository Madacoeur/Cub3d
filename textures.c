/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamroun <aamroun@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:00:00 by aamroun           #+#    #+#             */
/*   Updated: 2026/11/25 12:00:00 by aamroun          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	load_one(t_game *game, t_img *tex, char *path)
{
	tex->ptr = mlx_xpm_file_to_image(game->mlx, path,
			&tex->width, &tex->height);
	if (!tex->ptr)
		return (1);
	tex->addr = mlx_get_data_addr(tex->ptr, &tex->bpp,
			&tex->line_len, &tex->endian);
	if (!tex->addr)
		return (1);
	return (0);
}

int	load_textures(t_game *game)
{
	char	*paths[4];
	int		i;

	paths[TEX_NO] = game->no_texture;
	paths[TEX_SO] = game->so_texture;
	paths[TEX_WE] = game->we_texture;
	paths[TEX_EA] = game->ea_texture;
	i = 0;
	while (i < 4)
	{
		if (load_one(game, &game->tex[i], paths[i]))
			return (1);
		i++;
	}
	return (0);
}

int	get_tex_pixel(t_img *tex, int x, int y)
{
	char	*src;

	src = tex->addr + y * tex->line_len + x * (tex->bpp / 8);
	return (*(unsigned int *)src);
}

int	rgb_to_int(int rgb[3])
{
	return ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
}
