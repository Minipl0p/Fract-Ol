/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   palettes.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miniplop <miniplop@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 19:57:26 by miniplop          #+#    #+#             */
/*   Updated: 2025/12/19 09:50:28 by miniplop         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/fractol.h"

int	palette_gray(int i)
{
	return (rgb(i, i, i));
}

int	palette_red(int i)
{
	int	r;

	r = clamp(i * 2);
	return (rgb(r, 0, 0));
}

int	palette_rgb_shift(int i)
{
	int	r;
	int	g;
	int	b;

	r = i;
	g = 255 - i;
	b = clamp(i * 2);
	return (rgb(r, g, b));
}

int	palette_sin(int i)
{
	int	r;
	int	g;
	int	b;

	r = (int)(sin(0.1 * i) * 127 + 128);
	g = (int)(sin(0.1 * i + 2) * 127 + 128);
	b = (int)(sin(0.1 * i + 4) * 127 + 128);
	return (rgb(r, g, b));
}

int	palette_cos(int i)
{
	int	r;
	int	g;
	int	b;

	r = (int)(cos(0.1 * i) * 127 + 128);
	g = (int)(cos(0.1 * i + 2) * 127 + 128);
	b = (int)(cos(0.1 * i + 4) * 127 + 128);
	return (rgb(r, g, b));
}
