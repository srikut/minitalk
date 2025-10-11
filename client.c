/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srikuto <srikuto@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 18:00:35 by srikuto           #+#    #+#             */
/*   Updated: 2025/10/07 14:06:46 by srikuto          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static volatile sig_atomic_t	g_ack;

static void	on_ack(int sig)
{
	(void)sig;
	g_ack = 1;
}

static int	parse_pid(const char *s, pid_t *out)
{
	long	n;

	if (!s || !*s)
		return (0);
	n = 0;
	while (*s)
	{
		if (!is_digit(*s))
			return (0);
		n = n * 10 + (*s - '0');
		if (n > INT_MAX || n <= 0)
			return (0);
		s++;
	}
	*out = (pid_t)n;
	return (1);
}

static int	send_char(pid_t pid, unsigned char c)
{
	int	bit;
	int	sig;

	bit = 0;
	while (bit < 8)
	{
		g_ack = 0;
		if ((c >> bit) & 1)
			sig = SIGUSR2;
		else
			sig = SIGUSR1;
		if (kill(pid, sig) == -1)
			return (0);
		while (!g_ack)
			pause();
		bit++;
	}
	return (1);
}

static int	send_str(pid_t pid, const char *s)
{
	while (*s)
	{
		if (!send_char(pid, (unsigned char)*s))
			return (0);
		s++;
	}
	return (send_char(pid, 0));
}

int	main(int argc, char **argv)
{
	pid_t				pid;
	struct sigaction	sa;

	if (argc != 3)
		return (putstr_fd("Error\n", 1), 1);
	if (!parse_pid(argv[1], &pid))
		return (putstr_fd("Error\n", 1), 1);
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = on_ack;
	if (sigaction(SIGUSR1, &sa, 0) == -1)
		return (putstr_fd("Error\n", 1), 1);
	if (!send_str(pid, argv[2]))
		return (putstr_fd("Error\n", 1), 1);
	return (0);
}
