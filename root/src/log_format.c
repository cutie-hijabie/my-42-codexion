/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log_format.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hahel <hayat.ahel@learner.42.tech>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:07:56 by hahel             #+#    #+#             */
/*   Updated: 2026/12/02 15:17:38 by hahel            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"
#include <stddef.h>

static bool	append_number(t_log_buffer *buffer, uint64_t value)
{
	uint64_t	remaining;
	size_t		digit_count;
	size_t		index;

	digit_count = 1;
	remaining = value;
	while (remaining >= 10)
	{
		remaining /= 10;
		digit_count++;
	}
	if (buffer->pos > buffer->capacity)
		return (false);
	if (digit_count > (buffer->capacity - buffer->pos))
		return (false);
	index = buffer->pos + digit_count;
	while (index > buffer->pos)
	{
		index--;
		buffer->data[index] = value % 10 + '0';
		value /= 10;
	}
	buffer->pos += digit_count;
	return (true);
}

static bool	append_text(t_log_buffer *buffer, const char *text)
{
	size_t	index;

	index = 0;
	if (buffer->pos > buffer->capacity)
		return (false);
	if (strlen(text) > buffer->capacity - buffer->pos)
		return (false);
	while (text[index] != '\0')
	{
		buffer->data[buffer->pos] = text[index];
		index++;
		buffer->pos++;
	}
	return (true);
}

bool	format_log(t_log_buffer *buffer, int64_t timestamp_ms, int coder_id,
		const char *message)
{
	if (timestamp_ms < 0 || coder_id < 1)
		return (false);
	buffer->pos = 0;
	if (!append_number(buffer, timestamp_ms))
		return (false);
	if (!append_text(buffer, " "))
		return (false);
	if (!append_number(buffer, coder_id))
		return (false);
	if (!append_text(buffer, " "))
		return (false);
	if (!append_text(buffer, message))
		return (false);
	if (!append_text(buffer, "\n"))
		return (false);
	return (true);
}
