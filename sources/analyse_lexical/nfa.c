/**
 *  Nondeterministic Finite Automaton implementation using State
 *  Thompson's construction and epsilon
 *
 *  gchinaul@student.42nice.fr
 *  2026 42 ft_lex
 *
 */

#include "nfa.h"

void
free_memory_automaton(State *state) {

    if (!state)
        return;

    if (state->last_visited)
        return ;

    state->last_visited = 1;

    free_memory_automaton(state->transition_out);
    free_memory_automaton(state->transition_out_branch);

    free(state);
}

static void
cleanup_stack(SubAutomaton *stack, SubAutomaton *stack_ptr) {

    while (stack_ptr > stack) {
        free_memory_automaton((--stack_ptr)->entry_state);
    }

}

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

    if (!l1)
        return (l2);
    if (!l2)
        return (l1);

    while (l1->next) {

        l1 = l1->next;
    }

    l1->next = l2;
    return (oldList);
}

State*
convert_to_nfa(int *regular, int rule_id) {

    SubAutomaton stack[1000];
    SubAutomaton *stack_ptr;
    SubAutomaton epsilon1;
    SubAutomaton epsilon2;
    SubAutomaton epsilon;
    State *state;
    int class_len;
    int negated;
    int *ptr;
    int i;

    unsigned char character;


    State *match_state = create_state(final_state, NULL, NULL);

    SubAutomaton temp_variable;

    if (!regular || !match_state) {

        if (match_state)
            free(match_state);
        return (NULL);
    }

    match_state->rule_id = rule_id;

    stack_ptr = stack;
    ptr = (int *)regular;

    while (*ptr != postfix_end) {

        if (stack_ptr - stack >= 1000) {

            cleanup_stack(stack, stack_ptr);
            
            free(match_state);
            return (NULL);
        }

        switch(*ptr) {

            case concatenation_state:

                if (stack_ptr - stack < 2) {
                 
                    cleanup_stack(stack, stack_ptr);

                    free(match_state);
                    return (NULL);
                }

                epsilon2 = *--stack_ptr;
                epsilon1 = *--stack_ptr;

                connects_all_pending_transitions(epsilon1.out_state_transition, epsilon2.entry_state);
                temp_variable.entry_state = epsilon1.entry_state;
                temp_variable.out_state_transition = epsilon2.out_state_transition;
                
                *stack_ptr++ = temp_variable;
                break;

            case choice_state:

                if (stack_ptr - stack < 2) {
                 
                    cleanup_stack(stack, stack_ptr);

                    free(match_state);
                    return (NULL);
                }

                epsilon2 = *--stack_ptr;
                epsilon1 = *--stack_ptr;

                state = create_state(choice_state, epsilon1.entry_state, epsilon2.entry_state);

                if (!state) {

                    cleanup_stack(stack, stack_ptr);

                    free(match_state);
                    return (NULL);
                }

                temp_variable.entry_state = state;
                temp_variable.out_state_transition = group_transition_lists(epsilon1.out_state_transition, epsilon2.out_state_transition);

                *stack_ptr++ = temp_variable;
                break;

            case hook_state:

                if (stack_ptr - stack < 1) {
                 
                    cleanup_stack(stack, stack_ptr);

                    free(match_state);
                    return (NULL);
                }

                epsilon = *--stack_ptr;
                state = create_state(choice_state, epsilon.entry_state, NULL);

                if (!state) {

                    cleanup_stack(stack, stack_ptr);
                    
                    free(match_state);
                    return (NULL);
                }

                temp_variable.entry_state = state;
                temp_variable.out_state_transition = group_transition_lists(epsilon.out_state_transition, unique_transition_list(&state->transition_out_branch));

                *stack_ptr++ = temp_variable;
                break;

            case star_state:

                if (stack_ptr - stack < 1) {
                 
                    cleanup_stack(stack, stack_ptr);

                    free(match_state);
                    return (NULL);
                }

                epsilon = *--stack_ptr;
                state = create_state(choice_state, epsilon.entry_state, NULL);

                if (!state) {
                    cleanup_stack(stack, stack_ptr);
                    
                    free(match_state);
                    return (NULL);
                }

                connects_all_pending_transitions(epsilon.out_state_transition, state);

                temp_variable.entry_state = state;
                temp_variable.out_state_transition = unique_transition_list(&state->transition_out_branch);

                *stack_ptr++ = temp_variable;
                break;

            case plus_state:

                if (stack_ptr - stack < 1) {
                 
                    cleanup_stack(stack, stack_ptr);

                    free(match_state);
                    return (NULL);
                }

                epsilon = *--stack_ptr;
                state = create_state(choice_state, epsilon.entry_state, NULL);

                if (!state) {

                    cleanup_stack(stack, stack_ptr);
                    
                    free(match_state);
                    return (NULL);
                }

                connects_all_pending_transitions(epsilon.out_state_transition, state);

                temp_variable.entry_state = epsilon.entry_state;
                temp_variable.out_state_transition = unique_transition_list(&state->transition_out_branch);

                *stack_ptr++ = temp_variable;
                break;

            case class_state:

                class_len = *++ptr;
                negated = (class_len < 0);

                if (negated) {

                    class_len = -class_len;
                }

                state = create_state(class_state, NULL, NULL);

                if (!state) {

                    cleanup_stack(stack, stack_ptr);

                    free(match_state);
                    return (NULL);
                }

                i = 0;
                while (i < 32) {

                    state->class_bits[i] = 0;
                    i++;
                }

                if (class_len == 0) {

                    i = 0;
                    while (i < 32) {

                        state->class_bits[i] = 0xFF;
                        i++;
                    }
                }

                else {

                    i = 0;
                    while (i < class_len) {

                        ptr++;

                        character = (unsigned char)*ptr;
                        state->class_bits[character / 8] |= (1 << (character % 8));
                        i++;
                    }
                }

                if (negated) {

                    i = 0;
                    while (i < 32) {

                        state->class_bits[i] ^= 0xFF;
                        i++;
                    }
                }

                temp_variable.entry_state = state;
                temp_variable.out_state_transition = unique_transition_list(&state->transition_out);

                *stack_ptr++ = temp_variable;
                break;

            default:

                state = create_state(*ptr, NULL, NULL);

                if (!state) {

                    cleanup_stack(stack, stack_ptr);
                    
                    free(match_state);
                    return (NULL);
                }

                temp_variable.entry_state = state;
                temp_variable.out_state_transition = unique_transition_list(&state->transition_out);

                *stack_ptr++ = temp_variable;
                break;
        }

        ptr++;
    }

    if (stack_ptr != stack + 1) {

        cleanup_stack(stack, stack_ptr);
        
        free(match_state);
        return (NULL);
    }

    epsilon = *--stack_ptr;
    connects_all_pending_transitions(epsilon.out_state_transition, match_state);

    return (epsilon.entry_state);
}

State*
combine_nfa_rules(State **rule_starts, int rule_count) {

    State *root;
    int i;

    if (!rule_starts || rule_count <= 0) {
        return (NULL);
    }

    if (rule_count == 1) {
        return (rule_starts[0]);
    }

    root = rule_starts[rule_count - 1];

    i = rule_count - 2;

    while (i >= 0) {

        State *new_root = create_state(choice_state, rule_starts[i], root);

        if (!new_root) {
            return (NULL);
        }

        root = new_root;
        i--;
    }

    return (root);
}
