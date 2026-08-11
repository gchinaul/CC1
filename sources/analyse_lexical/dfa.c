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

static void
free_dfa_queue(DfaActual *node) {

    DfaActual *next;

    while (node) {

        next = node->next;
        free(node);
        node = next;

    }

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

DfaTransitionTable*
convert_nfa_to_dfa(State *regular_start) {

    DfaTransitionTable  *table;
    DfaActual           *queue_head;
    DfaActual           *queue_tail;
    DfaActual           *node;
    DfaActual           *new_node;
    DfaState            *init_dfa;
    DfaState            *current_dfa;
    DfaState            *new_dfa;
    DfaState            *existing;
    DfaState            *found;
    DfaState            *iterativ;
    State               **nfa_subset;
    State               **next_subset;
    State               *nfa_s;
    State               *target;
    int                 state_counter;
    int                 cap;
    int                 count;
    int                 i;
    int                 symbol;
    int                 next_cap;
    int                 next_count;
    int                 match;
    int                 k;
    int                 j;

    queue_head = NULL;
    queue_tail = NULL;
    state_counter = 0;

    table = malloc(sizeof(DfaTransitionTable));
    if (!table) {
        return (NULL);
    }

    table->states = NULL;
    table->state_count = 0;

    cap = 16;
    count = 0;
    nfa_subset = malloc(cap * sizeof(State *));

    if (!nfa_subset) {

        free(table);
        return (NULL);
    }

    if (epsilon_closure(regular_start, &nfa_subset, &count, &cap) == -1) {

        free(nfa_subset);
        free(table);

        return (NULL);
    }

    NFA_sorting_deterministic_comparaison(nfa_subset, count);

    init_dfa = malloc(sizeof(DfaState));
    if (!init_dfa) {

        free(nfa_subset);
        free(table);

        return (NULL);
    }

    init_dfa->id = state_counter++;
    init_dfa->matched_rule = -1;

    init_dfa->state_of_nfa = count;
    init_dfa->nfa_tab_ptr = nfa_subset;
    init_dfa->next = NULL;

    i = 0;
    while (i < 256) {

        init_dfa->transitions_ascii[i] = -1;
        i++;
    }

    i = 0;
    while (i < count) {

        if (nfa_subset[i]->symbol == final_state) {

            if (init_dfa->matched_rule == -1 || nfa_subset[i]->rule_id < init_dfa->matched_rule) {
                init_dfa->matched_rule = nfa_subset[i]->rule_id;
            }
        }
        i++;
    }

    table->states = init_dfa;
    table->state_count = 1;

    new_node = malloc(sizeof(DfaActual));
    if (!new_node) {

        free_dfa(table);
        return (NULL);
    }

    new_node->dfa_state = init_dfa;
    new_node->next = NULL;
    queue_head = new_node;
    queue_tail = new_node;

    while (queue_head) {

        node = queue_head;
        queue_head = queue_head->next;

        if (!queue_head) {
            queue_tail = NULL;
        }

        current_dfa = node->dfa_state;
        free(node);

        symbol = 0;
        while (symbol < 256) {

            next_cap = 16;
            next_count = 0;
            next_subset = malloc(next_cap * sizeof(State *));

            if (!next_subset) {

                free_dfa_queue(queue_head);
                free_dfa(table);
                return (NULL);
            }

            i = 0;
            while (i < current_dfa->state_of_nfa) {

                nfa_s = current_dfa->nfa_tab_ptr[i];

                if (NFA_accept_character(nfa_s, (unsigned char)symbol)) {

                    target = nfa_s->transition_out;

                    if (target) {

                        if (epsilon_closure(target, &next_subset, &next_count, &next_cap) == -1) {

                            free(next_subset);
                            free_dfa_queue(queue_head);
                            free_dfa(table);

                            return (NULL);
                        }
                    }
                }
                i++;
            }

            if (next_count == 0) {

                free(next_subset);
            }

            else {

                NFA_sorting_deterministic_comparaison(next_subset, next_count);

                existing = table->states;
                found = NULL;

                while (existing) {

                    if (existing->state_of_nfa == next_count) {

                        match = 1;
                        k = 0;

                        while (k < next_count) {

                            if (existing->nfa_tab_ptr[k] != next_subset[k]) {

                                match = 0;
                                break;
                            }

                            k++;
                        }

                        if (match) {

                            found = existing;
                            break;
                        }
                    }

                    existing = existing->next;
                }

                if (found) {

                    current_dfa->transitions_ascii[symbol] = found->id;
                    free(next_subset);
                }

                else {

                    new_dfa = malloc(sizeof(DfaState));

                    if (!new_dfa) {

                        free(next_subset);
                        free_dfa_queue(queue_head);
                        free_dfa(table);

                        return (NULL);
                    }

                    new_dfa->id = state_counter++;
                    new_dfa->matched_rule = -1;
                    new_dfa->state_of_nfa = next_count;
                    new_dfa->nfa_tab_ptr = next_subset;
                    new_dfa->next = NULL;

                    j = 0;
                    while (j < 256) {

                        new_dfa->transitions_ascii[j] = -1;
                        j++;
                    }

                    j = 0;
                    while (j < next_count) {

                        if (next_subset[j]->symbol == final_state) {

                            if (new_dfa->matched_rule == -1 || next_subset[j]->rule_id < new_dfa->matched_rule) {
                                new_dfa->matched_rule = next_subset[j]->rule_id;
                            }

                        }

                        j++;
                    }

                    iterativ = table->states;

                    while (iterativ->next) {
                        iterativ = iterativ->next;
                    }

                    iterativ->next = new_dfa;
                    table->state_count++;

                    current_dfa->transitions_ascii[symbol] = new_dfa->id;

                    new_node = malloc(sizeof(DfaActual));

                    if (!new_node) {

                        free_dfa_queue(queue_head);
                        free_dfa(table);

                        return (NULL);
                    }

                    new_node->dfa_state = new_dfa;
                    new_node->next = NULL;

                    if (!queue_head) {

                        queue_head = new_node;
                        queue_tail = new_node;
                    }

                    else {

                        queue_tail->next = new_node;
                        queue_tail = new_node;
                    }
                }
            }

            symbol++;
        }
    }

    return (table);
}

