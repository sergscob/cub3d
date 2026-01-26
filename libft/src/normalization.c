/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normalization.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 17:09:56 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 12:52:53 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

float	normalization(float min_to, float max_to, float max_from, float value)
{
	float	max_minus_min;
	float	max_minus_min_div_max_from;

	max_minus_min = max_to - min_to;
	max_minus_min_div_max_from = max_minus_min / max_from;
	return (max_minus_min_div_max_from * value + (max_to
			- max_minus_min_div_max_from * max_from));
}
