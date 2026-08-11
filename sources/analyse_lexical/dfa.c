/**
 * 
 *  Deterministic Finite Automaton conversion using subset construction
 *  Multiple state NFA, epsilon
 *
 *  gchinaul@student.42nice.fr
 *  2026 42 ft_lex
 */

#include "dfa.h"

typedef struct DfaActual DfaActual;

struct DfaActual {

    DfaState    *dfa_state;
    struct  DfaActual *next;
};

static int
NFA_already_present(State **tab, int count, State *state) {

    int i;
    i = 0;

    while (i < count) {
    
        if (tab[i] == state)
            return (1);
        i++;
    }

    return (0);
}

static void
NFA_sorting_deterministic_comparaison(State **tab, int count) {

    State *tmp;
    int i, j;
    i = 0;

    while (i < count) {
    
        j = 0;
        while (j < count - i - 1) {

            if (tab[j] > tab[j + 1]) {

                tmp = tab[j];
                tab[j] = tab[j + 1];
                tab[j + 1] = tmp;
            }
            j++;
        }
        i++;
    }
}

static int
epsilon_closure(State *state, State ***nfa_tab_ptr, int *count, int *capacity) {

    State **new_tab;

    if (!state || NFA_already_present(*nfa_tab_ptr, *count, state))
        return (0);

    if (*count >= *capacity) {

        new_tab = realloc(*nfa_tab_ptr, (*capacity * 2) * sizeof(State *));

        if (!new_tab) {
            return (-1);
        }

        *capacity *= 2;
        *nfa_tab_ptr = new_tab;
    }

    (*nfa_tab_ptr)[(*count)++] = state;

    if (state->symbol == choice_state) {

        if (epsilon_closure(state->transition_out, nfa_tab_ptr, count, capacity) == -1) {
            return (-1);
        }

        if (epsilon_closure(state->transition_out_branch, nfa_tab_ptr, count, capacity) == -1) {
            return (-1);
        }
    }

    return (0);
}

static int
NFA_accept_character(State *state, unsigned char character) {

    if (state->symbol == character) {
        return (1);
    }

    if (state->symbol == class_state) {

        return ((state->class_bits[character / 8] & (1 << (character % 8))) != 0);
    }

    return (0);
}

void
free_dfa(DfaTransitionTable *dfa) {

    DfaState *current;
    DfaState *next;

    if (!dfa)
        return ;

    current = dfa->states;

    while (current) {

        next = current->next;

        if (current->nfa_tab_ptr) {

            free(current->nfa_tab_ptr);
        }

        free(current);
        current = next;
    }

    free(dfa);
}


