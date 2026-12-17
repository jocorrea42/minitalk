/* ************************************************************************** */


#include "minitalk.h"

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

	i = 7;
	while (i >= 0)
	{
		if (c & (1 << i))
		{
			if (kill(pid, SIGUSR1) == -1)
				return (1);
		}
		else if (kill(pid, SIGUSR2) == -1)
			return (1);
		usleep(1000);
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
	return (0);
}

int	main(int ac, char **argv)
{
	pid_t	pid;

	if (ac != 3)
	{
		ft_putstr_fd("Usage: ./client <pid> <message>\n", 2);
		return (1);
	}
	if (!parse_pid(argv[1], &pid))
	{
		ft_putstr_fd("Usage: ./client <pid> <message>\n", 2);
		return (1);
	}
	return (send(pid, argv[2]));
}
