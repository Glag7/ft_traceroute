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
	parse_set_parsing('q', "queries", &specs->nprobes, wr_strtol, opts);
	parse_set_parsing('m', "max-hops", &specs->max_hops, wr_strtol, opts);
	parse_set_parsing('f', "first", &specs->first_ttl, wr_strtol, opts);
	parse_set_parsing('z', "sendwait", &specs->probe_wait, wr_strtod, opts);
	parse_set_parsing('N', "sim-queries", &specs->sim_probes, wr_strtol, opts);
	parse_set_parsing(HELP_IDX, "help", NULL, NULL, opts);
	opts[HELP_IDX].accepted = true;
	n = parse_args(argc, argv, opts);
	return n;
}

static int	check_specs(specs_t *specs)
{
	if (specs->nprobes > 10 || specs->nprobes == 0)
	{
		dprintf(2, "%s: no more than 10 probes per hop\n", PROG_NAME);
		return 1;
	}
	if (specs->max_hops > 255)
	{
		dprintf(2, "%s: max hops cannot be more than 255\n", PROG_NAME);
		return 1;
	}
	if (specs->first_ttl == 0)
		specs->first_ttl = -1ULL;
	if (specs->sim_probes == 0)
		specs->sim_probes = 1;
	if (specs->probe_wait < 0.)
	{
		dprintf(2, "%s: bad sendtime `%f' specified\n", PROG_NAME, specs->probe_wait);
		return 1;
	}
	return 0;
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
		if (argc == 1)
		{
			printf("%s\n", HELP_MSG);
			return 0;
		}
		dprintf(2, "%s: missing host operand\n", PROG_NAME);
		return 1;
	}
	if (argv[1] != NULL && argv[2] != NULL)
	{
		dprintf(2, "%s: too many args\n", PROG_NAME);
		return 1;
	}
	if (check_specs(&specs))
		return 1;
	//setsockopt(18, SOL_IP, IP_TTL, [6], 4)  = 0
	//si taille paquet < 28 = 28
	printf("%s\n", "abc");
	/*
	sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_ICMP);
	if (sock == -1)
	{
		dprintf(2, "%s: cannot open socket: %s\n", PROG_NAME, strerror(errno));
		return 2;
	}
	setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &ret, sizeof(ret));
	setsockopt(sock, IPPROTO_IP, IP_RECVTTL, &ret, sizeof(ret));
	if (set_sigaction())
	{
		dprintf(2, "%s: cannot set signal handler: %s\n", PROG_NAME, strerror(errno));
		close(sock);
		return 2;
	}
	ret = do_ping(argv, &specs, sock);
	close(sock);
	return ret;
	*/
}
