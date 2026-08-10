/**
 *  Nondeterministic Finite Automaton implementation using State
 *  Thompson's construction and epsilon
 *
 *  gchinaul@student.42nice.fr
 *  2026 42 ft_lex
 *
 */

#include "nfa.h"

static State*
create_state(int symbol, State *t1, State *t2) {

    State *state = malloc(sizeof(*state));

    if (!state) {
        return (NULL);
    }

    state->symbol = symbol;
    state->last_visited = 0;
    state->transition_out = t1;
    state->transition_out_branch = t2;

    return (state);
}

static TransitionList*
unique_transition_list(State **output_ptr) {

    TransitionList *list = (TransitionList *)output_ptr;

    list->next = NULL;
    return (list);
}

static void
connects_all_pending_transitions(TransitionList *list, State *state) {

    TransitionList *next_pending;

    while (list) {

        next_pending = list->next;
        list->target_address = state;
        list = next_pending;
    }
}

static TransitionList*
group_transition_lists(TransitionList *l1, TransitionList *l2) {

    TransitionList *oldList = l1;

    while (l1->next) {

        l1 = l1->next;
    }

    l1->next = l2;
    return (oldList);
}

State *convert_to_nfa(char *regular) {


    return (0);
}

