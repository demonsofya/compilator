#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

#include "../diff_struct.h"
#include "counting_offsets.h"
#include "string.h"
// Тут мы разделяем функции и переменные
extern int curr_function_variable_offset;  // это переменная задает текущее смещение последней переменной в функции

void CountOffsets(Tree_t *tree) {
    CountFunctionParamsOffsets(tree->root);
}

void CountFunctionParamsOffsets(Node_t *node) {
    
    assert(node);

    if (node->type == NewFuncType) {
        CountFunctionParamsOffsets(node->left);
        CountFunctionParamsOffsets(node->right);

        return;
    }

    int params_count = 0;
    Node_t *curr_param_node = node->right;
    while (curr_param_node != NULL) {
        params_count++;

        variables_array[curr_param_node->value.variable_index_in_array].variable_bp_offset = 8 * (params_count + 1); // counting offset of 1st param
        curr_param_node = curr_param_node->left;
        if (curr_param_node == NULL)
            break;
    }

    curr_function_variable_offset = -1;
    CountFunctionVariablesOffsets(node->left);
}

void CountFunctionVariablesOffsets(Node_t *node) {

    if (node == NULL || node->type != VariableType)
        return;

    if (node->parent->type == FunctionCallType)
    for (int i = 0; i < functions_count; i++)
        if (GET_VARIABLE_HASH(node) == functions_array[i]->function_hash)
            if (strcmp(GET_VARIABLE_NAME(node), functions_array[i]->function_name) == 0) {
                node->value.function_index_in_array = i;
                node->type = FunctionType;

                return;
            }

    variables_array[node->value.variable_index_in_array].variable_bp_offset = curr_function_variable_offset * 8;
    curr_function_variable_offset--;
}