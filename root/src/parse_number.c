/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_number.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hahel <hayat.ahel@learner.42.tech>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 08:34:32 by hahel             #+#    #+#             */
/*   Updated: 2026/11/30 09:10:55 by hahel            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static bool	is_decimal(const char *str)
{
	int	i;

	i = 0;
	if (str[0] == '\0')
		return (false);
	while (str[i] != '\0')
	{
		if (str[i] < '0' || str[i] > '9')
			return (false);
		i++;
	}
	return (true);
}

bool	parse_number(const char *str, int *out)
{
	int	total;
	int	i;
	int	digit;

	total = 0;
	i = 0;
	if (!is_decimal(str))
		return (false);
	while (str[i] != '\0')
	{
		digit = str[i] - '0';
		if (total > (INT_MAX - digit) / 10)
			return (false);
		else
			total = total * 10 + digit;
		i++;
	}
	*out = total;
	return (true);
}
