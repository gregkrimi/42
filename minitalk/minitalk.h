#ifndef MINITALK_H
# define MINITALK_H

//POSIX_C_SOURCE sert à dire aux headers de t’exposer ces API.
#define _POSIX_C_SOURCE 200809L
#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <stdbool.h>

void Signal(int, void *, bool);
#endif