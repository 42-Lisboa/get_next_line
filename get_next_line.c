/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcosta-a <jcosta-a@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 16:08:18 by jcosta-a          #+#    #+#             */
/*   Updated: 2026/05/11 19:27:40 by jcosta-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*storage;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	storage = read2store(storage, fd);
	if (!storage)
		return (NULL);
	line = extract2line(storage);
	if (!line || line[0] == '\0')
	{
		free(line);
		free(storage);
		storage = NULL;
		return (NULL);
	}
	storage = up2store(storage, line);
	return (line);
}
// --------------------------------------------------------------------------
// 20. if (fd < 0 || BUFFE...	>>>	If parameters are invalid
// 23. if (!storage)			>>>	If error on read or end of file at first
// 26. if (!line || line[0]...	>>>	If there was nothing inside the file
// 30. storage = NULL; 			>>>	Free all and set the static var to NULL
// 33. storage = up2store...	>>>	Update storage with what's left
// --------------------------------------------------------------------------

char	*read2store(char *storage, int fd)
{
	char	*temp;
	char	*buffer_r;
	int		bytes_read;

	if (!storage)
		storage = ft_strdup("");
	buffer_r = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!buffer_r)
		return (NULL);
	bytes_read = 1;
	while (bytes_read > 0 && !ft_strchr(storage, '\n'))
	{
		bytes_read = read(fd, buffer_r, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(storage), free(buffer_r), storage = NULL, NULL);
		buffer_r[bytes_read] = '\0';
		temp = storage;
		storage = ft_strjoin(storage, buffer_r);
		free(temp);
	}
	free(buffer_r);
	if (bytes_read == 0 && (!storage || *storage == '\0'))
		return (free(storage), storage = NULL, NULL);
	return (storage);
}
// --------------------------------------------------------------------------
// 50. if (!storage)			>>>	Init storage as empty string if NULL
// 53. if (!buffer_r)			>>>	If malloc fails, abort
// 56. while (bytes_read > 0...	>>>	Keep reading until newline or EOF
// 59. if (bytes_read == -1)	>>>	If read() fails, free all and return NULL
// 63. storage = ft_strjoin...	>>>	Append buffer contents to storage
// 67. if (bytes_read == 0...	>>>	If EOF and nothing stored, return NULL
// --------------------------------------------------------------------------

char	*extract2line(char *storage)
{
	char	*line;
	int		len_line;

	if (ft_strchr(storage, '\n'))
		len_line = ft_strchr(storage, '\n') - storage + 1;
	else
		len_line = ft_strlen(storage);
	line = ft_substr(storage, 0, len_line);
	if (!line)
		return (NULL);
	return (line);
}
// --------------------------------------------------------------------------
// 85. if (ft_strchr...)		>>>	If newline found, include it in the line
// 87. else len_line = ...		>>>	Else take all (last line without newline)
// 89. line = ft_substr...		>>>	Extract the line from storage
// 90. if (!line)				>>>	If allocation failed, return NULL
// --------------------------------------------------------------------------

char	*up2store(char *storage, char *line)
{
	int		len_line;
	char	*temp;

	temp = storage;
	len_line = ft_strlen(line);
	storage = ft_substr(storage, len_line, ft_strlen(&storage[len_line]));
	free(temp);
	if (!storage || *storage == '\0')
	{
		free(storage);
		storage = NULL;
	}
	return (storage);
}
// --------------------------------------------------------------------------
// 106. temp = storage			>>>	Save pointer to free old storage later
// 108. storage = ft_substr...	>>>	Slice storage to what's past the line
// 109. free(temp)				>>>	Free the old storage
// 110. if (!storage || ...		>>>	If nothing left, clean up and set NULL
// --------------------------------------------------------------------------
//
// -------------------------------------------------------
// Read:	read(int fildes, void *buf, size_t nbyte);
// -------------------------------------------------------
// fildes:	file descriptor;
// buf:		where the function will save the read content;
// nbyte:	how many bytes the read shoul perform;
// returns:	the total bytes read.
//
// --------------------------------------------------------------------------
// <<<<<<<<<<<<<<<<<<<<<<<<<<  To create test.txt  >>>>>>>>>>>>>>>>>>>>>>>>>>
// --------------------------------------------------------------------------
// echo -e "Hello\nNow line 2\nNow line 3\nNo new line at end" > test.txt
// -D BUFFER_SIZE=10 get_next_line.c get_next_line_utils.c -o programa
//
/* 
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	// fd = 0; // To test stdin
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		// printf("%s\n", line); // To test other character
		free(line);
	}
	close(fd);
	return (0);
} */
