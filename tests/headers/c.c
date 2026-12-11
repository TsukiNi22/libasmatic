/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  @date 11/12/2026 by @author Tsukini

File Name:
##  @file c.c

File Description:
##  Compile test (ctest AsmaticH.CompilesAsC, -fsyntax-only): asmatic.h with
##  every section in C, before the headers of the libc declaring the same functions
\**************************************************************/

#include <asmatic.h> // nothing defined: every section

/* C library (strlen, exit: same declarations) */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* the functions of every section, called with their C types */
int asmatic_c_calls(void)
{
    const int items[] = {1, 2, 0};

    if (strlen("four") != 4 || arraylen(items, sizeof(items[0])) != 2)
        return ASMATIC_KO;
    return call_array(NULL) == ASMATIC_KO ? ASMATIC_OK : ASMATIC_KO;
}
