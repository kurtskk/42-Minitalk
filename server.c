/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kgagliar <kgagliar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 12:47:52 by kgagliar          #+#    #+#             */
/*   Updated: 2025/09/13 12:47:52 by kgagliar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

t_data		g_data = {0, 0};

void	handle_signal(int sig)
{
	g_data.byte = g_data.byte << 1;
	if (sig == BIT_1)
		g_data.byte |= 1;
	g_data.bit_count++;
	if (g_data.bit_count == 8)
	{
		if (g_data.byte == '\0')
			ft_printf("\n");
		else
			ft_printf("%c", g_data.byte);
		g_data.byte = 0;
		g_data.bit_count = 0;
	}
}

int	main(void)
{
	struct sigaction	s_sa;
	pid_t				pid;

	pid = getpid();
	ft_printf("Server PID: %d\n", pid);
	s_sa.sa_handler = handle_signal;
	s_sa.sa_flags = 0;
	sigemptyset(&s_sa.sa_mask);
	sigaction(SIGUSR1, &s_sa, NULL);
	sigaction(SIGUSR2, &s_sa, NULL);
	while (1)
		pause();
	return (0);
}
