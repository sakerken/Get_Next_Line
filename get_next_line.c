/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sakerken <sakerken@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/02 15:02:16 by ubuntu            #+#    #+#             */
/*   Updated: 2024/06/06 04:49:31 by sakerken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	ft_read(int fd, char **st_file)
{
	char	*buff;
	char	*tmp;
	int		buff_size;

	buff = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (buff == NULL)
		return (-1);
	buff_size = read(fd, buff, BUFFER_SIZE);
	while (buff_size > 0)
	{
		buff[buff_size] = '\0';
		tmp = ft_strjoin(*st_file, buff, 0, 0);
		free(*st_file);
		*st_file = tmp;
		if (tmp == NULL)
		{
			free(buff);
			return (-1);
		}
		if (ft_strchr(buff, '\n'))
			break ;
		buff_size = read(fd, buff, BUFFER_SIZE);
	}
	free(buff);
	return (buff_size);
}

static int	new_st_file(char **st_file, char *p)
{
	char	*tmp;

	if (p != NULL)
	{
		tmp = ft_strdup(p + 1);
		if (tmp == NULL)
		{
			free(*st_file);
			*st_file = NULL;
			return (0);
		}
		free(*st_file);
		*st_file = tmp;
	}
	else
	{
		free(*st_file);
		*st_file = NULL;
	}
	return (1);
}

static char	*extract_line(char **st_file, int len)
{
	char	*str;
	int		j;

	j = 0;
	str = malloc(sizeof(char) * (len + 1));
	if (str == NULL)
		return (NULL);
	while (j < len)
	{
		str[j] = (*st_file)[j];
		j++;
	}
	str[j] = '\0';
	return (str);
}

static char	*free_file(char **st_file)
{
	if (*st_file)
	{
		free(*st_file);
		*st_file = NULL;
	}
	return (NULL);
}

char	*get_next_line(int fd)
{
	int			buff_size;
	static char	*st_file;
	char		*str;
	int			len;
	char		*p;

	if (fd < 0 || BUFFER_SIZE <= 0 || BUFFER_SIZE > INT_MAX - 1)
		return (NULL);
	buff_size = ft_read(fd, &st_file);
	if (buff_size < 0 || (buff_size == 0 && (!st_file || !*st_file)))
		return (free_file(&st_file));
	p = ft_strchr(st_file, '\n');
	if (p)
		len = ft_strchr(st_file, '\n') - st_file + 1;
	else
		len = ft_strlen(st_file);
	str = extract_line(&st_file, len);
	if (str == NULL)
		return (free_file(&st_file));
	if (new_st_file(&st_file, p) == 0)
	{
		free(str);
		return (NULL);
	}
	return (str);
}

// #include <sys/types.h>
// #include <sys/stat.h> 
// #include <fcntl.h>

// int	main(void)
// {
// 	int		fd;
// 	char 	*str;
// 	fd = open ("giant_line.txt", O_RDONLY);
// 	while ((str = get_next_line(fd)) != NULL) 
// 	{
// 		printf("line = %s\n", str);
// 		free(str);
//     }
// }
