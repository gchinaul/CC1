#ifndef NFA_H
#define NFA_H
 
/**
  *  gchinaul@student.42nice.fr
  *  2026 42 ft_lex
  *
  */


#include <stdlib.h>

#include "../libft/libft.h"

enum {

     final_state = 256,
     choice_state = 257,
     concatenation_state = 258,
     hook_state = 259,
     star_state = 260,
     plus_state = 261,
     class_state = 262,
     postfix_end = 263
};

typedef struct State State;
typedef struct SubAutomaton SubAutomaton;
typedef union  TransitionList TransitionList;

struct State {

     int     rule_id;
     int     symbol;
     int     last_visited;
     State   *transition_out;
     State   *transition_out_branch;
     unsigned char class_bits[32];
};

struct SubAutomaton {

    State *entry_state;
    TransitionList *out_state_transition;
};

union TransitionList {

    TransitionList *next;
    State *target_address;

};

State *convert_to_nfa(int *regular, int rule_id);
State *combine_nfa_rules(State **rules_starts, int rule_count);
void free_memory_automaton(State *state);

#endif
