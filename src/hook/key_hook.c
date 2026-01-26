/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgibrat <dgibrat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:47 by dgibrat           #+#    #+#             */
/*   Updated: 2026/01/26 12:33:18 by dgibrat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	key_press(int key, t_data *data)
{
	data->key[key] = 1;
	return (0);
}

int	key_release(int key, t_data *data)
{
	data->key[key] = 0;
	return (0);
}