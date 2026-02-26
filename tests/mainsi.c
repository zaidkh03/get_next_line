/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mainsi.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalkhali <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 18:13:43 by zalkhali          #+#    #+#             */
/*   Updated: 2024/10/31 18:15:29 by zalkhali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <string.h>

int	main(void)
{
	char	*line;

	while ((line = get_next_line(0)) != NULL)
	{
		if (strcmp("1\n", line) == 0)
			break ;
		printf("%s", line);
		free(line);
	}
	free(line);
	return (0);
}
