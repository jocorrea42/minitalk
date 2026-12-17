/* ************************************************************************** */


#include "minitalk.h"

static pid_t	g_clientpid;

static void	rec(int n, pid_t pid)
{
	static int		i = 7;
	static char		c;

	if (i == -1 || pid != g_clientpid)
	{
		i = 7;
		c = 0;
		g_clientpid = pid;
	}
	if (n != 0)
		c = (c | (1 << i));
	i--;
	if (i == -1)
	{
		if (c == 0)
			write(1, "\n", 1);
		else
			write(1, &c, 1);
	}
	if (pid > 0)
		kill(pid, SIGUSR1);
}

static void	sig_handler(int sig, siginfo_t *info, void *ptr)
{
	(void)ptr;
	if (!info || info->si_pid <= 0)
		return ;
	if (sig == SIGUSR1)
		rec(1, info->si_pid);
	else
		rec(0, info->si_pid);
}

int	main(void)
{
	struct sigaction	act;

	g_clientpid = 0;
	act.sa_sigaction = sig_handler;
	act.sa_flags = SA_SIGINFO;
	sigemptyset(&act.sa_mask);
	sigaddset(&act.sa_mask, SIGUSR1);
	sigaddset(&act.sa_mask, SIGUSR2);
	if (sigaction(SIGUSR1, &act, NULL) == -1
		|| sigaction(SIGUSR2, &act, NULL) == -1)
	{
		ft_putstr_fd("Error setting up signals\n", 2);
		return (1);
	}
	ft_putnbr_fd(getpid(), 1);
	write(1, "\n", 1);
	while (1)
		pause();
	return (0);
}
