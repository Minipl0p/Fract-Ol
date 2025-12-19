/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 16:45:25 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/19 09:51:28 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/fractol.h"

static void	key_move(int key, t_mlx_data *data)
{
	double	move;

	move = 0.05 / data->view.zoom;
	if (key == XK_Up)
		data->view.center_i -= move;
	if (key == XK_Down)
		data->view.center_i += move;
	if (key == XK_Left)
		data->view.center_r -= move;
	if (key == XK_Right)
		data->view.center_r += move;
}

static void	key_const_move(int key, t_mlx_data *data)
{
	double	delta;

	delta = 0.01;
	if (data->fractal_type == 1 && key == XK_k)
		data->c.i += delta;
	if (data->fractal_type == 1 && key == XK_j)
		data->c.i -= delta;
	if (data->fractal_type == 1 && key == XK_h)
		data->c.r -= delta;
	if (data->fractal_type == 1 && key == XK_l)
		data->c.r += delta;
}

static int	key_hook(int key, t_mlx_data *data)
{
	if (key == XK_p)
	{
		data->index_palette++;
		if (data->index_palette > 7)
			data->index_palette = 0;
		data->cur_palette = data->palette[data->index_palette];
	}
	key_move(key, data);
	key_const_move(key, data);
	if (key == XK_o)
		data->view.zoom *= 0.8;
	if (key == XK_i)
		data->view.zoom *= 1.2;
	if (key == XK_Escape)
		close_window(data);
	draw(data);
	return (0);
}

static int	mouse_hook(int button, int x, int y, t_mlx_data *data)
{
	t_complex	cursor;

	if (button == 4)
	{
		cursor = pixel_to_complex(x, y, data);
		data->view.zoom *= 0.8;
		data->view.center_r = cursor.r;
		data->view.center_i = cursor.i;
	}
	if (button == 5)
	{
		cursor = pixel_to_complex(x, y, data);
		data->view.zoom *= 1.20;
		data->view.center_r = cursor.r;
		data->view.center_i = cursor.i;
	}
	draw(data);
	return (0);
}

void	init_hooks(t_mlx_data *data)
{
	mlx_hook(data->win_ptr, 17, 0, close_window, data);
	mlx_key_hook(data->win_ptr, key_hook, data);
	mlx_mouse_hook(data->win_ptr, mouse_hook, data);
}
