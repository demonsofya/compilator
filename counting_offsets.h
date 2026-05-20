#ifndef COUNTING_OFFSETS_H_INCLUDED
#define COUNTING_OFFSETS_H_INCLUDED

#include "../diff_struct.h"

void CountOffsets(Tree_t *tree);
void CountFunctionParamsOffsets(Node_t *node);
void CountFunctionVariablesOffsets(Node_t *node);

#endif