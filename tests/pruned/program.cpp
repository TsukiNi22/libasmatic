/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  @date 17/12/2026 by @author Tsukini

File Name:
##  @file program.cpp

File Description:
##  Program started by the _start of the libc (crt1.o) and linked with the
##  library without _start (libasmatic[_<mode>]-pruned.a): returns 0 when
##  the functions of libasmatic answer, 1 otherwise
\**************************************************************/

#define _String
#define _Array
#include <asmatic.h>

/* Program */
int main(void)
{
    const int64_t items[] = {1, 2, 3, 0};

    if (strlen("libasmatic") != 10)
        return 1;
    if (arraylen(items, sizeof(items[0])) != 3)
        return 1;
    return 0;
}
