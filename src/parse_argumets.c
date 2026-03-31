#include "../include/ft_ping.h"

// typedef struct s_flags{
//     int verbose; // -v
//     int help; // -h
//     int count; // -c
//     int size; // -s
//     int ttl; // -t
//     int timeout; // -W

//     char *host; // adress

// }t_flags;

// typedef struct s_ping{
//     char *c flags;
//     struct sockadr_in addr;
//     int sockfd;
// }t_ping;

void init_t_ping(t_ping *p)
{
    p->flags.verbose = 0; // -v
    p->flags.help = 0; // -?

    p->flags.count = -1; // -c
    p->flags.size = -1; // -s
    p->flags.ttl = -1; // -t
    p->flags.timeout = -1; // -W
    p->flags.interval = -1;// -i

    p->flags.host = NULL;
    p->sockfd = -1;
    p->seq = 0;

    p->flags.last_argument= '\0';

    p->stats.max_rtt = 0.0;
    p->stats.min_rtt = 1e9;
    p->stats.total_rtt = 0.0;
    p->stats.avg_rtt = 0.0;
}

int handle_last_flag(char *c, t_ping *pingo)
{
    //check if it's a valid var

    is_all_num(c, pingo);
    int num = atoi(c);
    if (num < 0)
        print_error(3, pingo, "invalid argument: \'", c, "\'");
    if (pingo->flags.last_argument == 'c')
        pingo->flags.count = num;
    else if (pingo->flags.last_argument == 's')
        pingo->flags.size = num;
    else if (pingo->flags.last_argument == 't')
        pingo->flags.ttl = num;
    else if (pingo->flags.last_argument == 'W')
        pingo->flags.timeout = num;
    else if (pingo->flags.last_argument == 'i')
        pingo->flags.interval = num;
    pingo->flags.last_argument = '\0';
    return 0;
}


int handle_flag(char *c, t_ping *pingo)
{
    int len = strlen(c);
    int flag = 0;
    has_invalid_duplicate_char(c, pingo);
    int i = 1;
    while(i < len){
        if (c[i] == 'v') 
            pingo->flags.verbose = 1;
        else if (c[i] == '?' || c[i] == 'h') 
            pingo->flags.help = 1;
        else{
            pingo->flags.last_argument = c[i];
            flag = 1;
        }
        i++;
    }
    return (flag);
}

void parse_host(char *c, t_ping *pingo)
{
    while (*c && *c == ' ')
        c++;

    if (*c == '-') // leading dash after spaces => invalid host
        print_error(2, pingo, "ft_ping: usage error", "Invalid argument");

    char *normalized = normalize_ip(c);
    if (normalized){
        pingo->flags.host = normalized;
    }
    else {
        pingo->flags.host = strdup(c);
    }
}


void parse_args(int ac, char **av, t_ping *pingo)
{
    if (ac < 2)
    print_error(2, pingo, "ft_ping: usage error", "Destination address required");
    init_t_ping(pingo);
    int i = 1;
    int flag = 0;
    while(i < ac){
        if(flag == 1)
            flag = handle_last_flag (av[i], pingo);
        else if (av[i][0] == '-')
            flag = handle_flag(av[i], pingo);
        else 
            parse_host(av[i], pingo);
        i++;
    }
    if (flag == 1)
        print_error(2, pingo, "ft_ping: usage error", "Option requires an argument -- ");
    if (pingo->flags.host == NULL)
        print_error(2, pingo, "ft_ping: usage error", "Destination address required");
}