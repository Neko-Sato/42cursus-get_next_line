/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:16:33 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/14 21:46:29 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	const unsigned char	*us;

	us = s;
	while (n && *us != (unsigned char)c)
		(void)(us++, n--);
	if (!n)
		return (NULL);
	return ((void *)us);
}

static inline ssize_t	_finally(t_vector *res, t_vector *save, char *find)
{
	size_t	size;

	if (find)
		size = find - (char *)save->data + 1;
	else
		size = save->size;
	if (vector_assign(res, save->data, size))
		return (-1);
	ft_memcpy(save->data, &((char *)save->data)[size], save->size - size);
	save->size -= size;
	return (size);
}

ssize_t	ft_gnl(int fd, t_vector *res, t_vector *save)
{
	ssize_t	size;
	size_t	start;
	void	*find;

	start = 0;
	size = save->size;
	while (1)
	{
		find = ft_memchr(&((char *)save->data)[start], '\n', size);
		if (find)
			break ;
		start = save->size;
		if (vector_reserve(save, save->size + BUFFER_SIZE))
			return (-1);
		size = read(fd, &((char *)save->data)[save->size], BUFFER_SIZE);
		if (size < 0)
			return (-1);
		else if (size == 0)
			break ;
		save->size += size;
	}
	return (_finally(res, save, find));
}

static inline char	*_get_next_line_internal(int fd, t_vector *save)
{
	char		*res;
	ssize_t		size;
	t_vector	tmp;

	ft_memcpy(&tmp, &(t_vector){0}, sizeof(t_vector));
	size = ft_gnl(fd, &tmp, save);
	if (size <= 0)
		return (free(tmp.data), NULL);
	res = malloc(tmp.size + 1);
	if (!res)
		return (free(tmp.data), NULL);
	ft_memcpy(res, tmp.data, tmp.size);
	res[tmp.size] = '\0';
	return (free(tmp.data), res);
}

char	*get_next_line(int fd)
{
	static t_fdlist	*fdlist = NULL;
	char			*res;
	t_vector		*save;

	save = fdlist_get(&fdlist, fd);
	if (!save)
		return (NULL);
	res = _get_next_line_internal(fd, save);
	if (!save->size)
		fdlist_remove(&fdlist, fd);
	return (res);
}
