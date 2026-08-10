#pragma once
#ifndef REGEX_H
#define REGEX_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../libft/libft.h"

struct {
     int number_alternatives;
     int number_atom;
 
 }   tab[100], *ptr;

char *convert_to_postfix(char *regular);

#endif
