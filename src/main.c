#include <stdio.h>
#include <signal.h>
#include <string.h>
#include "const.h"
#include "parse_args.h"
#include "specs.h"

#include "parsing_funcs.h"

volatile sig_atomic_t	g_flag = 0;

static ssize_t	get_specs(int argc, char **argv, opts_t *opts, specs_t *specs)
{
	ssize_t n = 0;
	
	parse_set_accepted("qmfzN", opts);
	parse_set_parsing('q', "queries", &specs->nprobes, wr_strtol, opts);//
	parse_set_parsing('m', "max-hops", &specs->max_hops, wr_strtol, opts);//
	parse_set_parsing('f', "first", &specs->first_ttl, wr_strtol, opts);//
	parse_set_parsing('z', "sendwait", &specs->probe_wait, wr_strtol, opts);//
	parse_set_parsing('N', "sim-queries", &specs->sim_probes, wr_strtol, opts);//
	parse_set_parsing(HELP_IDX, "help", NULL, NULL, opts);
	opts[HELP_IDX].accepted = true;
	n = parse_args(argc, argv, opts);
	return n;
}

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
	opts_t		*opts = parse_init_opts();
	specs_t	specs = {0};
	ssize_t 	n = get_specs(argc, argv, opts, &specs);
	int 		sock;
	int			ret = 1;
	
	//
	g_flag = 0;
	if (n == -1)
		return 1;
	if (opts[HELP_IDX].pos)
	{
		printf("%s\n", HELP_MSG);
		return 0;
	}
	if (*argv == NULL)
	{
		dprintf(2, "%s: missing host operand\n", PROG_NAME);
		return 1;
	}
	//setsockopt(18, SOL_IP, IP_TTL, [6], 4)  = 0
	printf("%s\n", "abc");
}
