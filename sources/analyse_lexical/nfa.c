/**
 *  Nondeterministic Finite Automato implementation using State
 *  epsilon used
 *
 *  gchinaul@student.42nice.fr
 *  2026 42 ft_lex
 *
 */

#include "nfa.h"

enum {

    final_state = 256,
    choice_state = 257,
    concatenation_state = 258,
    hook_state = 259
};

struct State {

    int     symbol;
    int     last_visited;
    State   *transition_out;
    State   *transition_out_branch;
};

State *convert_to_nfa(char *regular) {

    return (0);
}

