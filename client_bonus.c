/* ************************************************************************** */


#include "minitalk.h"

static volatile sig_atomic_t	g_ack;

static void	sighandler(int sig)
{
	(void)sig;
	g_ack = 1;
}

static int	parse_pid(char *str, pid_t *pid)
{
	long long	value;
	int			i;

	if (!str[0])
		return (0);
	value = 0;
	i = 0;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		value = value * 10 + (str[i] - '0');
		if (value > 2147483647LL)
			return (0);
		i++;
	}
	if (value <= 0)
		return (0);
	*pid = (pid_t)value;
	return (1);
}

static int	send_char(pid_t pid, char c)
{
	int	i;
	int	waited;

	i = 7;
	while (i >= 0)
	{
		g_ack = 0;
		if (c & (1 << i))
		{
			if (kill(pid, SIGUSR1) == -1)
				return (1);
		}
		else if (kill(pid, SIGUSR2) == -1)
			return (1);
		waited = 0;
		while (!g_ack && waited < 10000)
		{
			usleep(100);
			waited++;
		}
		if (!g_ack)
			return (1);
		i--;
	}
	return (0);
}

static int	send(pid_t pid, char *str)
{
	int	i;

	if (pid <= 0 || (kill(pid, 0) == -1 && errno != EPERM))
	{
		ft_putstr_fd("Invalid PID\n", 2);
		return (1);
	}
	i = 0;
	while (1)
	{
		if (send_char(pid, str[i]))
		{
			ft_putstr_fd("Error sending signal\n", 2);
			return (1);
		}
		if (!str[i])
			break ;
		i++;
	}
	ft_putstr_fd("Message received successfully\n", 1);
	return (0);
}

int	main(int ac, char **argv)
{
	pid_t	pid;

	if (ac != 3)
	{
		ft_putstr_fd("Usage: ./client_bonus <pid> <message>\n", 2);
		return (1);
	}
	if (!parse_pid(argv[1], &pid))
	{
		ft_putstr_fd("Usage: ./client_bonus <pid> <message>\n", 2);
		return (1);
	}
	g_ack = 0;
	signal(SIGUSR1, sighandler);
	return (send(pid, argv[2]));
}
