#ifndef CONST_H
# define CONST_H

# define PROG_NAME "ft_traceroute"
# define HELP_MSG "Usage:\n"\
"  traceroute [ -f first_ttl ] [ -m max_ttl ] [ -N squeries ] [ -q nqueries ] [ -z sendwait ] host [ packetlen ]\n"\
"Options:\n"\
"  -f first_ttl  --first=first_ttl\n"\
"                              Start from the first_ttl hop (instead from 1)\n"\
"  -m max_ttl  --max-hops=max_ttl\n"\
"                              Set the max number of hops (max TTL to be\n"\
"                              reached). Default is 30\n"\
"  -N squeries  --sim-queries=squeries\n"\
"                              Set the number of probes to be tried\n"\
"                              simultaneously (default is 16)\n"\
"  -q nqueries  --queries=nqueries\n"\
"                              Set the number of probes per each hop. Default is\n"\
"                              3\n"\
"  -z sendwait  --sendwait=sendwait\n"\
"                              Minimal time interval between probes (default 0).\n"\
"                              If the value is more than 10, then it specifies a\n"\
"                              number in milliseconds, else it is a number of\n"\
"                              seconds (float point values allowed too)\n"\
"  --help                      Read this help and exit\n"\
"\n"\
"Arguments:\n"\
"+     host          The host to traceroute to\n"\
"      packetlen     The full packet length (default is the length of an IP\n"\
"                    header plus 40). Can be ignored or increased to a minimal\n"\
"                    allowed value"\

#endif
