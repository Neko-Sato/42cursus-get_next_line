/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:13:03 by hshimizu          #+#    #+#             */
/*   Updated: 2025/09/07 17:11:54 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	unsigned char		*udst;
	const unsigned char	*usrc;

	udst = dst;
	usrc = src;
	while (n)
		*udst++ = (n--, *usrc++);
	return (dst);
}

int	vector_assign(t_vector *vec, void *buffer, size_t size)
{
	size_t	capa;
	char	*tmp;

	if (vec->capa < size)
	{
		capa = size * GROWTH_FACTOR;
		tmp = malloc(capa);
		if (!tmp)
			return (1);
		free(vec->data);
		ft_memcpy(vec, &(t_vector){tmp, size, capa}, sizeof(t_vector));
	}
	else
		vec->size = size;
	ft_memcpy(vec->data, buffer, size);
	return (0);
}

int	vector_reserve(t_vector *vec, size_t size)
{
	size_t	capa;
	char	*tmp;

	if (size < vec->size)
		return (-1);
	if (vec->capa >= size)
		return (0);
	capa = size * GROWTH_FACTOR;
	tmp = malloc(capa);
	if (!tmp)
		return (-1);
	ft_memcpy(tmp, vec->data, vec->size);
	free(vec->data);
	ft_memcpy(vec, &(t_vector){tmp, vec->size, capa}, sizeof(t_vector));
	return (0);
}
