/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: kgagliar <kgagliar@student.42.fr>          +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2025/09/13 12:46:06 by kgagliar          #+#    #+#             */
/*   Updated: 2025/09/13 12:46:06 by kgagliar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include "lib/libft/libft.h"
# include <signal.h>
# include <stdlib.h>
# include <sys/types.h>
# include <unistd.h>

# define BIT_0 SIGUSR1
# define BIT_1 SIGUSR2

typedef struct s_data
{
	unsigned char	byte;
	int				bit_count;
}	t_data;

void	handle_signal(int sig);
void	send_char(pid_t pid, unsigned char c);
void	send_string(pid_t pid, const char *str);

#endif
