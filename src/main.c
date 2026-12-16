#include <stdio.h>
#include <signal.h>
#include <string.h>
#include "const.h"
#include "parse_args.h"

volatile sig_atomic_t	g_flag = 0;

/*
static ssize_t	get_specs(int argc, char **argv, opts_t *opts, specs_t *specs)
{
	ssize_t n = 0;
	
	specs->verbose = false;
	specs->count = -1ULL;
	specs->interval = 1;
	specs->timeout = -1ULL;
	
	parse_set_accepted("?vqicwf", opts);
	parse_set_parsing('c', &specs->count, wr_strtol, opts);
	parse_set_parsing('i', &specs->interval, wr_strtol, opts);
	parse_set_parsing('w', &specs->timeout, wr_strtol_max, opts);
	n = parse_args(argc, argv, opts);
	specs->verbose = opts['v'].pos;
	specs->quiet = opts['q'].pos;
	if (opts['f'].pos)
	{
		specs->interval = 0;
		specs->quiet = true;
	}
	return n;
}
*/
void	set_flag(int sig)
{
	(void)sig;
	g_flag = sig;
}

static int	set_sigaction()
{
	struct sigaction	sig;

	memset(&sig, 0, sizeof(sig));
	sig.sa_handler = set_flag;
	return sigaction(SIGINT, &sig, NULL);
}

int	main(int argc, char **argv)
{
	opts_t	*opts = parse_init_opts();
	ssize_t n = 0;//get_specs(argc, argv, opts, &specs);
	int 	sock;
	int		ret = 1;
	
	g_flag = 0;
	if (n == -1)
		return 1;
	if (opts['?'].pos)
	{
		printf("%s\n", HELP_MSG);
		return 0;
	}
	if (*argv == NULL)
	{
		dprintf(2, "%s: missing host operand\n", PROG_NAME);
		return 1;
	}
	printf("%s\n", HELP_MSG);
}
