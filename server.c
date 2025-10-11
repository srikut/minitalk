/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srikuto <srikuto@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 00:00:00 by you               #+#    #+#             */
/*   Updated: 2025/10/07 13:58:10 by srikuto          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	handle_bit(int sig, siginfo_t *info, void *ucontext)
{
	static unsigned char	c;
	static int				bit;

	(void)ucontext;
	if (sig == SIGUSR2)
		c |= (unsigned char)(1u << bit);
	bit++;
	if (bit == 8)
	{
		if (c == '\0')
			write(1, "\n", 1);
		else
			write(1, &c, 1);
		c = 0;
		bit = 0;
	}
	if (info && info->si_pid > 0)
		kill(info->si_pid, SIGUSR1);
}

static void	put_pid(void)
{
	char	buf[32];
	int		i;
	long	n;

	n = (long)getpid();
	i = 31;
	buf[i--] = '\n';
	buf[i--] = '0' + (n % 10);
	n /= 10;
	while (n > 0)
	{
		buf[i--] = '0' + (n % 10);
		n /= 10;
	}
	write(1, "PID: ", 5);
	write(1, buf + i + 1, 31 - i);
}

int	main(void)
{
	struct sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;
	sigaddset(&sa.sa_mask, SIGUSR1);
	sigaddset(&sa.sa_mask, SIGUSR2);
	sa.sa_sigaction = handle_bit;
	if (sigaction(SIGUSR1, &sa, 0) == -1 || sigaction(SIGUSR2, &sa, 0) == -1)
		return (1);
	put_pid();
	while (1)
		pause();
	return (0);
}
