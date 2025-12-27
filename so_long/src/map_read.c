/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_read.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aochi <aochi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/27 17:00:00 by aochi             #+#    #+#             */
/*   Updated: 2024/12/27 17:00:00 by aochi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	sl_count_lines(char *s)
{
	int	i;
	int	count;

	i = 0;
	count = 1;
	if (!s || s[0] == '\0')
		return (0);
	while (s[i])
	{
		if (s[i] == '\n')
			count++;
		i++;
	}
	return (count);
}

static char	*sl_strndup(char *s, int len)
{
	char	*dup;
	int		i;

	dup = (char *)ft_calloc(len + 1, sizeof(char));
	if (!dup)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dup[i] = s[i];
		i++;
	}
	return (dup);
}

static int	sl_fill_lines(char **arr, char *s)
{
	int	i;
	int	start;
	int	idx;

	i = 0;
	start = 0;
	idx = 0;
	while (s[i])
	{
		if (s[i] == '\n')
		{
			arr[idx] = sl_strndup(s + start, i - start);
			if (!arr[idx])
				return (0);
			idx++;
			start = i + 1;
		}
		i++;
	}
	arr[idx] = sl_strndup(s + start, i - start);
	if (!arr[idx])
		return (0);
	return (1);
}

int	sl_has_ber(char *path)
{
	size_t	len;

	len = ft_strlen(path);
	if (len <= 4)
		return (0);
	if (ft_strncmp(path + len - 4, ".ber", 4) != 0)
		return (0);
	return (1);
}

int	sl_has_empty_line(char *s)
{
	int	i;

	if (!s || s[0] == '\0')
		return (1);
	if (s[0] == '\n')
		return (1);
	i = 0;
	while (s[i])
	{
		if (s[i] == '\n' && s[i + 1] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	**sl_split_lines(char *s, int *height)
{
	char	**arr;
	int		lines;

	lines = sl_count_lines(s);
	if (lines == 0)
		return (NULL);
	arr = (char **)ft_calloc(lines + 1, sizeof(char *));
	if (!arr)
		return (NULL);
	if (!sl_fill_lines(arr, s))
	{
		sl_free_split(arr);
		return (NULL);
	}
	*height = lines;
	return (arr);
}

static char	*sl_append_buf(char *s, char *buf, ssize_t len)
{
	char	*new_str;
	size_t	old_len;

	old_len = ft_strlen(s);
	new_str = (char *)ft_calloc(old_len + len + 1, sizeof(char));
	if (!new_str)
		return (NULL);
	ft_memcpy(new_str, s, old_len);
	ft_memcpy(new_str + old_len, buf, len);
	return (new_str);
}

static char	*sl_read_error(int fd, char *data)
{
	if (data)
		free(data);
	if (fd >= 0)
		close(fd);
	return (NULL);
}

char	*sl_read_file(char *path)
{
	int		fd;
	char	buffer[BUFFER_SIZE];
	char	*data;
	char	*tmp;
	ssize_t	rd;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (NULL);
	data = ft_strdup("");
	if (!data)
		return (sl_read_error(fd, NULL));
	rd = 1;
	while (rd > 0)
	{
		rd = read(fd, buffer, BUFFER_SIZE);
		if (rd < 0)
			return (sl_read_error(fd, data));
		if (rd > 0)
		{
			tmp = sl_append_buf(data, buffer, rd);
			free(data);
			data = tmp;
			if (!data)
				return (sl_read_error(fd, NULL));
		}
	}
	close(fd);
	return (data);
}
