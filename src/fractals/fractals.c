/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractals.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 09:38:52 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/19 10:03:45 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/fractol.h"

int	burning(double cr, double ci, int max_iter)
{
	double		zr;
	double		zi;
	t_complex	z2;
	double		tmp;
	int			i;

	zr = 0.0;
	zi = 0.0;
	z2.r = 0.0;
	z2.i = 0.0;
	i = 0;
	while (i < max_iter && z2.r + z2.i < 4.0)
	{
		zr = fabs(zr);
		zi = fabs(zi);
		z2.r = zr * zr;
		z2.i = zi * zi;
		tmp = z2.r - z2.i * zi + cr;
		zi = 2.0 * zr * zi + ci;
		zr = tmp;
		i++;
	}
	return (i);
}

int	julia(double zr, double zi, double cr, double ci)
{
	int		i;
	double	tmp;
	double	z_r;
	double	z_i;

	i = 0;
	while (i < 100)
	{
		z_r = zr * zr;
		z_i = zi * zi;
		if (z_r + z_i >= 4.0)
			return (i);
		tmp = z_r - z_i + cr;
		zi = 2.0 * zr * zi + ci;
		zr = tmp;
		i++;
	}
	return (100);
}

int	mandelbrot(double cr, double ci, int max)
{
	int		i;
	double	zr;
	double	zi;
	double	zr2;
	double	zi2;

	zr = 0.0;
	zi = 0.0;
	i = 0;
	while (i < max)
	{
		zr2 = zr * zr;
		zi2 = zi * zi;
		if (zr2 + zi2 > 4.0)
			return (i);
		zi = 2.0 * zr * zi + ci;
		zr = zr2 - zi2 + cr;
		i++;
	}
	return (max);
}
