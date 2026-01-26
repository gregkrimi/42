#ifndef MINITALK_H
# define MINITALK_H

//POSIX_C_SOURCE sert à dire aux headers de t’exposer ces API.
//#define _POSIX_C_SOURCE 199309L
//#define _XOPEN_SOURCE 700
#define _DEFAULT_SOURCE

#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <stdbool.h>
#include "ft_printf/ft_printf.h"
#include <limits.h>



enum
{
	ready,
	busy,
};

void Signal(int, void *, bool);
#endif