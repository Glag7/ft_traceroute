#ifndef SPECS_H
# define SPECS_H

#include <stddef.h>

typedef struct specs_s
{
	size_t	nprobes;
	size_t	max_hops;
	size_t	first_ttl;
	size_t	probe_wait;
	size_t	sim_probes;
}	specs_t;

#define HELP_IDX 0

#endif 
