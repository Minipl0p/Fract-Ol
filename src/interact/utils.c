/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 15:37:11 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/19 09:50:44 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/fractol.h"

t_complex	pixel_to_complex(int x, int y, t_mlx_data *data)
{
	t_complex	z;
	double		scale_r;
	double		scale_i;

	scale_r = 1.0 / (0.5 * data->view.zoom * WIDTH);
	scale_i = 1.0 / (0.5 * data->view.zoom * HEIGHT);
	z.r = ((double)x - (WIDTH / 2.0)) * scale_r + data->view.center_r;
	z.i = ((double)y - (HEIGHT / 2.0)) * scale_i + data->view.center_i;
	return (z);
}

int	close_window(t_mlx_data *data)
{
	if (data->img.img_ptr)
		mlx_destroy_image(data->mlx_ptr, data->img.img_ptr);
	if (data->win_ptr)
		mlx_destroy_window(data->mlx_ptr, data->win_ptr);
	if (data->mlx_ptr)
	{
		mlx_destroy_display(data->mlx_ptr);
		free(data->mlx_ptr);
	}
	exit(0);
	return (0);
}
