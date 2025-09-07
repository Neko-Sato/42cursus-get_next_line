/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:16:33 by hshimizu          #+#    #+#             */
/*   Updated: 2025/09/07 17:10:42 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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
	while (1)
	{
		find = ft_memchr(&((char *)save->data)[start], '\n', save->size
				- start);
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

char	*get_next_line(int fd)
{
	static t_vector	save;
	ssize_t			size;
	t_vector		tmp;
	char			*res;

	tmp = (t_vector){0};
	res = NULL;
	while (1)
	{
		size = ft_gnl(fd, &tmp, &save);
		if (size <= 0)
			break ;
		res = malloc(tmp.size + 1);
		if (!res)
			break ;
		ft_memcpy(res, tmp.data, tmp.size);
		res[tmp.size] = '\0';
		break ;
	}
	if (!save.size)
	{
		free(save.data);
		ft_memcpy(&save, &(t_vector){0}, sizeof(t_vector));
	}
	return (free(tmp.data), res);
}
