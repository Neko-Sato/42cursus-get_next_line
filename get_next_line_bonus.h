/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:21:06 by hshimizu          #+#    #+#             */
/*   Updated: 2025/09/08 03:25:55 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define GROWTH_FACTOR 1.5

typedef struct s_vector
{
	void			*data;
	size_t			size;
	size_t			capa;

}					t_vector;

typedef struct s_fdlist
{
	int				fd;
	t_vector		save;
	struct s_fdlist	*next;
}					t_fdlist;

char				*get_next_line(int fd);
ssize_t				ft_gnl(int fd, t_vector *res, t_vector *save);

void				*ft_memchr(const void *s, int c, size_t n);
void				*ft_memcpy(void *dst, const void *src, size_t n);
int					vector_assign(t_vector *vec, void *buffer, size_t size);
int					vector_reserve(t_vector *vec, size_t size);
t_vector			*fdlist_get(t_fdlist **head, int fd);
void				fdlist_remove(t_fdlist **head, int fd);

#endif
