#include "../include/ft_ping.h"

int getlength(char *c){
    int i = 0;
    int l = 0;
    int clen = strlen(c);
    while( i < clen){
        if (c[i] != ' ')
            l++;
        i++;
    }
    if (l == 0){
        fprintf(stderr,"one of the argument is empty\n");
        exit(EXIT_FAILURE);
    }
    return (l);
}

char *ft_strip(char *string){
    int j = getlength(string);
    int i = 0;
    int k = 0;
    char *a = malloc(j+ 1);
    if (!a){
        fprintf(stderr,"Malloc failed\n");
        exit(EXIT_FAILURE);
    }
    int clen = strlen(string);
    while (i < clen){
        if (string[i] != ' '){
            a[k] = string[i];
            k++;
        }
        i++;
    }
    a[k] = '\0';
    return (a);
}

//dupliscate
// void has_invalid_duplicate_char(char *str, t_ping *pingo)
// {
//     char allflags[] = "vh?cstwi";
//     char nodup[] = "cstwi";
//     int dflags = 0;
//     int len = strlen(str);
//     if (len < 2 || str[0] != '-')
//         print_error(3, pingo, "ping: ", str, "Temporary failure in name resolution");
//     for (int i = 1; str[i]; i++){
//         if (!strchr(allflags, str[i]))
//             print_error(1, pingo, "a");//pingo
//         if (strchr(nodup, str[i])){

//             dflags += 1;
//             if (dflags > 1)
//                 print_error(3, pingo, "invalid argument: \'", str[i], "\'");

//         }
//         for (int j = i + 1; str[j]; j++)
//         {
//             if (str[i] == str[j] && strchr(nodup, str[j]))
//                 print_error(3, pingo, "invalid argument: \'", str[i], "\'");
//         }
//     }
// }

void has_invalid_duplicate_char(char *str, t_ping *pingo)
{
    char allflags[] = "vh?cstwi";
    char nodup[]  = "cstwi";
    int len = strlen(str);
    int dupflag = 0;

    if (len < 2 || str[0] != '-')
        print_error(3, pingo, "ping: ", str, "Temporary failure in name resolution");
    for (int i = 1; i < len ; i++) {
        char c = str[i];
        if (!strchr(allflags, c))
            print_error(3, pingo, "invalid flag: '", str+i, "'");
        if (strchr(nodup, c)) {
            dupflag += 1;
            if (dupflag > 1)
                print_error(3, pingo, "invalid argument: '", str, "'");
            for (int j = i + 1; j < len; j++) {
                if (c == str[j])
                    print_error(3, pingo, "invalid argument: '", str+i, "'");
            }
        }
    }
}

void is_all_num(char *c, t_ping *pingo){
    int i = 0;
    if (!c || !c[0])
        print_error(3, pingo, "invalid argument: \'", c, "\'");
    while (c[i] == ' ')
        i++;
    while(c[i])
    {
        if(c[i] < '0' || c[i] > '9')
            print_error(3, pingo, "invalid argument: \'", c, "\'");
        i++;
    }
    while(c[i] == ' ')
        i++;
    if (c[i])
        print_error(3, pingo, "invalid argument: \'", c, "\'");
}


