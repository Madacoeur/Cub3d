/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamroun <aamroun@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 12:00:00 by aamroun           #+#    #+#             */
/*   Updated: 2026/11/15 12:00:00 by aamroun          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= img->width || y >= img->height)
		return ;
	dst = img->addr + y * img->line_len + x * (img->bpp / 8);
	*(unsigned int *)dst = color;
}

static t_img	*pick_texture(t_game *game, t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			return (&game->tex[TEX_EA]);
		return (&game->tex[TEX_WE]);
	}
	if (ray->ray_dir_y > 0)
		return (&game->tex[TEX_SO]);
	return (&game->tex[TEX_NO]);
}

static int	get_tex_x(t_player *p, t_ray *ray, t_img *tex)
{
	double	wall_x;
	int		tex_x;

	if (ray->side == 0)
		wall_x = p->pos_y + ray->real_wall_dist * ray->ray_dir_y;
	else
		wall_x = p->pos_x + ray->real_wall_dist * ray->ray_dir_x;
	wall_x -= floor(wall_x);
	tex_x = (int)(wall_x * tex->width);
	if ((ray->side == 0 && ray->ray_dir_x < 0)
		|| (ray->side == 1 && ray->ray_dir_y > 0))
		tex_x = tex->width - tex_x - 1;
	return (tex_x);
}

static void	draw_wall(t_game *game, t_wall *w, int x)
{
	double	step;
	double	tex_pos;
	int		y;
	int		end;
	int		tex_y;

	step = (double)w->tex->height / w->line_h;
	y = w->start;
	if (y < 0)
		y = 0;
	end = w->end;
	if (end >= WIN_HEIGHT)
		end = WIN_HEIGHT - 1;
	tex_pos = (y - WIN_HEIGHT / 2 + w->line_h / 2) * step;
	while (y <= end)
	{
		tex_y = (int)tex_pos;
		if (tex_y >= w->tex->height)
			tex_y = w->tex->height - 1;
		tex_pos += step;
		put_pixel(&game->screen, x, y,
			get_tex_pixel(w->tex, w->tex_x, tex_y));
		y++;
	}
}

void	draw_column(t_game *game, t_ray *ray, int x)
{
	t_wall	w;
	int		y;

	if (ray->real_wall_dist < 0.0001)
		ray->real_wall_dist = 0.0001;
	w.line_h = (int)(WIN_HEIGHT / ray->real_wall_dist);
	w.start = WIN_HEIGHT / 2 - w.line_h / 2;
	w.end = WIN_HEIGHT / 2 + w.line_h / 2;
	w.tex = pick_texture(game, ray);
	w.tex_x = get_tex_x(&game->player, ray, w.tex);
	y = 0;
	while (y < w.start && y < WIN_HEIGHT)
		put_pixel(&game->screen, x, y++, rgb_to_int(game->ceiling_color));
	draw_wall(game, &w, x);
	y = w.end + 1;
	if (y < 0)
		y = 0;
	while (y < WIN_HEIGHT)
		put_pixel(&game->screen, x, y++, rgb_to_int(game->floor_color));
}
