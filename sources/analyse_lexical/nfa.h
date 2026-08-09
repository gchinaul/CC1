#pragma once
#ifndef NFA_H
#define NFA_H

#include "../libft/libft.h"

typedef struct State State;

State *convert_to_nfa(char *regular);

#endif
