#ifndef DFA_H
#define DFA_H

/**
  *  gchinaul@student.42nice.fr
  *  2026 42 ft_lex
  *
  */


#include "nfa.h"

typedef struct DfaState DfaState;

struct DfaState {

    int         id;
    int         matched_rule;
    int         state_of_nfa;
    int         transitions_ascii[256];
    State       **nfa_tab_ptr;
    DfaState    *next;

};

typedef struct {

    DfaState *states;
    int      state_count;

} DfaTransitionTable;

DfaTransitionTable *convert_nfa_to_dfa(State *regular_start);
void free_dfa(DfaTransitionTable *dfa);

#endif
