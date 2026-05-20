#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "../diff_struct.h"
#include "lib/tree/diff_dump.h"
#include "nasm_back.h"
#include "math.h"

#define OUTPUT_FILE_NAME "compiler_output.asm"
// написать прогу числа фибоначчи
// один параметр: принимает число, возвращает число
// fn = f(n-1) + f(n-2)
// f1 = f2 = 1;

#define SYNTAX_ERROR { fprintf(stderr, "SYNTAX ERROR from " __FILE__ ":%d:0 at %s\n\n", __LINE__, __FUNCTION__); assert(NULL); }
// объектный код фигачим на DSL
// паттерн-проектирование -> посещает все узлы данных и просто менять вызываемые функции в какой-то ноде конкретной
void CreateAsmFile(Tree_t *tokens_graph) {

    assert(tokens_graph);

    FILE *asm_file_ptr =  fopen(OUTPUT_FILE_NAME, "w");
    PrintAsmHeader(asm_file_ptr);
    PrintAsmFunc(asm_file_ptr, tokens_graph->root);
    PrintAsmEnd(asm_file_ptr);

    fclose(asm_file_ptr);
}

void PrintAsmHeader(FILE *asm_file_ptr) {

    assert(asm_file_ptr);

    fprintf(asm_file_ptr, "extern GetStdHandle\n"
                          "extern WriteConsoleA\n"
                          "extern ReadConsoleA\n"
                          "extern ExitProcess\n\n"
                          "extern SQRT\n"
                          "extern OUT_FUNCTION\n"
                          "extern IN_FUNCTION\n\n"
                          "global _start\n\n\n"
                          "section .data\n");
    //for (int i = 0; i < variables_count; i++)
    //    fprintf(asm_file_ptr, "dq %s\n", variables_array[i].variable_name);

    fprintf(asm_file_ptr, "STD_INPUT_HANDLE equ -10\n"
                          "STD_OUTPUT_HANDLE equ -11\n\n"
                          "BUFFER_SIZE equ 100\n"
                          "buffer_for_input   times BUFFER_SIZE db 0\n"
                          "buffer_for_output  times BUFFER_SIZE db 0\n\n"
                          "section .text\n");
    fprintf(asm_file_ptr, "_start:\n"
                          "call MAIN\n"
                          "xor rcx, rcx\n"
                          "call ExitProcess\n\n\n");
}

void PrintAsmEnd(FILE *asm_file_ptr) {

    assert(asm_file_ptr);

    fprintf(asm_file_ptr, "hlt");
}

void PrintAsmNode(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {

    assert(asm_file_ptr);
    assert(node);
    assert(curr_function_struct);
    
    switch(node->type) {
        case EmptyOperatorType:
            PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
            PrintAsmNode(asm_file_ptr, node->right, curr_function_struct);
            return;

        case NumberType:
            fprintf(asm_file_ptr, "mov rax, %.0lf ;pushing number\n", round(node->value.num_type_value)); // потому что мой процессор работает только на интах
            return;

        case VariableType:
            MovAsmVariableInAx(asm_file_ptr, node, curr_function_struct);
            return;

        case OperationType:
            PrintAsmOperation(asm_file_ptr, node, curr_function_struct);
            return;

        case ComparisonOperatorType:
            PrintAsmComparison(asm_file_ptr, node, curr_function_struct);
            return;

        case ControlStructureType:
            switch(GET_CONTROL_STRUCTURE_TYPE(node)) {
                case IfOperator:
                    PrintIfStructure(asm_file_ptr, node, curr_function_struct);
                    return;

                case BeginWhileCycle:
                    PrintWhileStructure(asm_file_ptr, node, curr_function_struct);
                    return;

                case ReturnOperator:
                    PrintReturnFromAsmFunc(asm_file_ptr, node, curr_function_struct);
                    return;

                case PrintOperator:
                    PrintOutAsm(asm_file_ptr, node, curr_function_struct);
                    return;

                case InVariableOperator:
                    PrintInAsm(asm_file_ptr, node, curr_function_struct);
                    return;

                case EqualizationOperator:
                    PrintAsmEqualization(asm_file_ptr, node, curr_function_struct);
                    return;

                default:
                    SYNTAX_ERROR;
            }

        case FunctionCallType:
            PrintFunctionCallAsm(asm_file_ptr, node, curr_function_struct);
            return;

        default:
            SYNTAX_ERROR;
    }
}

void PrintAsmFunc(FILE *asm_file_ptr, Node_t *node) {
    
    assert(asm_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "printing FUNC\n"));
    if (node->type == NewFuncType) {
        PrintAsmFunc(asm_file_ptr, node->left);
        PrintAsmFunc(asm_file_ptr, node->right);

        return;
    }

    if (node->type != FunctionType)
        SYNTAX_ERROR;

    fprintf(asm_file_ptr, "\n\n; starting new function\n\n"
                          "%s:\n", GET_FUNCTION_NAME(node));
    fprintf(asm_file_ptr, "push rbp\n"
                          "mov rbp, rsp\n");
    PrintAsmNode(asm_file_ptr, node->left, functions_array[node->value.function_index_in_array]);
    fprintf(asm_file_ptr, "mov rsp, rbp\n"
                          "pop rbp\n"
                          "ret\n", GET_FUNCTION_VARIABLES_COUNT(node) - GET_FUNCTION_PARAMS_COUNT(node));
}

void PrintFunctionCallAsm(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(asm_file_ptr);
    assert(node);
    
ON_DEBUG(fprintf(stderr, "printing CALL\n"));
    fprintf(asm_file_ptr, "\n\n\n;starting function call\n");

    Node_t *curr_empty_node = node->right;
    for (int i = 0; i < GET_FUNCTION_PARAMS_COUNT(node->left); i++) { // представим, что у маня есть миддл-энд и call вывзывает ноду типа функция а не хуй пойми что
        if (curr_empty_node->type == EmptyOperatorType)
            PrintAsmNode(asm_file_ptr, curr_empty_node->right, curr_function_struct);
        else    
            PrintAsmNode(asm_file_ptr, curr_empty_node, curr_function_struct);

        fprintf(asm_file_ptr, "\n\n;printing param num %d\n\n"
                              "push rax\n", i+1);

        curr_empty_node = curr_empty_node->left;
    }
    
    fprintf(asm_file_ptr, "call %s ;Calling function\n", GET_FUNCTION_NAME(node->left));
    fprintf(asm_file_ptr, "add rsp, 8*%d\n", GET_FUNCTION_PARAMS_COUNT(node->left));
}

void PrintAsmEqualization(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(asm_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "printing equalization\n"));

    PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);

    fprintf(asm_file_ptr, "push rax ; printing equalization\n", GET_VARIABLE_OFFSET(node->right));
}

void MovAsmVariableInAx(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {

    assert(asm_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "moving VARIABLE\n"));

    fprintf(asm_file_ptr, "mov rax, [rbp + %d] ; moving var %s in rax\n", GET_VARIABLE_OFFSET(node), GET_VARIABLE_NAME(node));
}

void PutRaxValueInVariable(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {

    assert(asm_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "moving VARIABLE\n"));

    fprintf(asm_file_ptr, "mov [rbp + %d], rax ; moving rax in var %s\n", GET_VARIABLE_OFFSET(node), GET_VARIABLE_NAME(node));
}

void PrintAsmOperation(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(asm_file_ptr);
    assert(node);

    static int divisions_number = 0;

ON_DEBUG(fprintf(stderr, "printing OPERATION\n"));

    if (GET_OPERATION_ASM_NAME(node) == NULL)
        SYNTAX_ERROR;
    
    if(GET_OPERATION_TYPE(node) == SquareRootOperation) {
        PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
        
        fprintf(asm_file_ptr, "call SQRT ; counting square root\n");
    
    /*} else if (GET_OPERATION_TYPE(node) == DivisionOperation || GET_OPERATION_TYPE(node) == MultiplicationOperation) {
        PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
        fprintf(asm_file_ptr, "push rax ;pushing first arg of division\n");
    
        PrintAsmNode(asm_file_ptr, node->right, curr_function_struct);
        fprintf(asm_file_ptr, "pop rbx  ;poping first arg of division\n"
                              "xchg rbx, rax\n" // rax - 1st arg, rbx - 2nd arg, div - only rbx 
                              "xor rdx, rdx\n"  // because div
                              "test rax, rax\n"
                              "jns not_signed_mul_div_%d\n"
                              "not rax\n"
                              "inc rax\n"
                              "test rbx, rbx\n"
                              "js signed_second_and_first_mul_div_operator_%d\n"
                              "%s rbx\n"
                              "dec rax\n"
                              "not rax\n"
                              "jmp end_mul_div_%d\n"
                              "signed_second_and_first_mul_div_operator_%d:\n"
                              "not rbx\n"
                              "inc rbx\n"
                              "%s rbx\n"
                              "jmp end_mul_div_%d\n"
                              "not_signed_mul_div_%d:\n"
                              "test rbx, rbx\n"
                              "js signed_only_second_div_mul_operator_%d\n"
                              "%s rbx\n"
                              "jmp end_mul_div_%d\n"
                              "signed_only_second_div_mul_operator_%d:\n"
                              "not rbx\n"
                              "inc rbx\n"
                              "%s rbx\n"
                              "dec rax\n"
                              "not rax\n"
                              "end_mul_div_%d:\n", divisions_number, divisions_number, GET_OPERATION_ASM_NAME(node), 
                                                   divisions_number, divisions_number, GET_OPERATION_ASM_NAME(node),
                                                   divisions_number, divisions_number, divisions_number, GET_OPERATION_ASM_NAME(node),
                                                   divisions_number, divisions_number, GET_OPERATION_ASM_NAME(node), divisions_number);
        divisions_number++;
    
    */
    } else if (GET_OPERATION_TYPE(node) == DivisionOperation) {
        PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
        fprintf(asm_file_ptr, "push rax ;pushing first arg of division\n");
    
        PrintAsmNode(asm_file_ptr, node->right, curr_function_struct);
        fprintf(asm_file_ptr, "pop rbx  ;poping first arg of division\n"
                              "xchg rbx, rax\n" // rax - 1st arg, rbx - 2nd arg, div - only rbx 
                              "xor rdx, rdx\n"
                              "cqo\n"  // because div
                              "idiv rbx\n");
   

    } else if (GET_OPERATION_TYPE(node) == MultiplicationOperation) {
        PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
        fprintf(asm_file_ptr, "push rax ;pushing first arg of division\n");
    
        PrintAsmNode(asm_file_ptr, node->right, curr_function_struct);
        fprintf(asm_file_ptr, "pop rbx  ;poping first arg of division\n"
                              "xchg rbx, rax\n" // rax - 1st arg, rbx - 2nd arg, div - only rbx 
                              "xor rdx, rdx\n"  // because div
                              "imul rbx\n");

    } else if (GET_OPERATION_ARGUMENTS_COUNT(node) == Binary) {
        PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
        fprintf(asm_file_ptr, "push rax ;pushing first arg of binary operation %s\n", GET_OPERATION_NAME(node));
        
        PrintAsmNode(asm_file_ptr, node->right, curr_function_struct);
        fprintf(asm_file_ptr, "pop rbx ;poping first arg of binary operation\n"
                              "xchg rbx, rax\n"); // итого в rax результат первого аргумента, в rbx второго
    
        fprintf(asm_file_ptr, "%s rax, rbx; printing operation\n", GET_OPERATION_ASM_NAME(node));
    
    } else
        SYNTAX_ERROR;
        // вообще-то едсинвтенный унарный должен быть корень
}

void PrintAsmComparison(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(asm_file_ptr);
    assert(node);

    PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
    fprintf(asm_file_ptr, "push rax ;first param of comparison\n");
    PrintAsmNode(asm_file_ptr, node->right, curr_function_struct);
    fprintf(asm_file_ptr, "pop rbx\n"
                          "cmp rbx, rax\n")

ON_DEBUG(fprintf(stderr, "printing COMPARISON\n"));

    switch(GET_COMPARISON_OPERATOR_TYPE(node)) {
        case EqualityComparison:
            fprintf(asm_file_ptr, "jne ");
            break;

        case LessComparison:
            fprintf(asm_file_ptr, "jge ");
            break;

        case LessOrEqualComparison:
            fprintf(asm_file_ptr, "jg ");
            break;

        case GreaterComparison:
            fprintf(asm_file_ptr, "jle ");
            break;   
        
        case GreaterOrEqualityComparison:
            fprintf(asm_file_ptr, "jl ");
            break;

        case DenialComparison:
            fprintf(asm_file_ptr, "je ");
            break;

        default:
            SYNTAX_ERROR;
    }
}

void PrintIfStructure(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(asm_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "printing IF\n"));

    static int if_number = 0;
    int curr_if_number = if_number;
    if_number++;
    fprintf(asm_file_ptr, "\n\n;starting IF\n");

    if (node->left->type == ComparisonOperatorType) {
        PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
        fprintf(asm_file_ptr, "end_if_%d\n"
                              "; jmping to end of of if\n", curr_if_number);

    } else {
        PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
        fprintf(asm_file_ptr, "cmp rax, 0\n",
                              "je end_if_%d\n", curr_if_number);   
    }    

    if (node->right->type == ControlStructureType && GET_CONTROL_STRUCTURE_TYPE(node->right) == IfElseOperator) {
ON_DEBUG(fprintf(stderr, "printing ELSE\n"));
        fprintf(asm_file_ptr, "\n;starting IF-ELSE\n");
        PrintAsmNode(asm_file_ptr, node->right->left, curr_function_struct);
        
        fprintf(asm_file_ptr, "jmp end_if_else_%d\n", curr_if_number);
        fprintf(asm_file_ptr, "end_if_%d:\n", curr_if_number);

        PrintAsmNode(asm_file_ptr, node->right->right, curr_function_struct);
        fprintf(asm_file_ptr, "end_if_else_%d:\n"
                              "\n;end of IF-ELSE\n\n", curr_if_number);

        return;
    }

    PrintAsmNode(asm_file_ptr, node->right, curr_function_struct);
    fprintf(asm_file_ptr, "end_if_%d:\n"
                          "\n;end of IF\n\n", curr_if_number);
}

void PrintWhileStructure(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(asm_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "printing WHILE\n"));

    static int while_number = 0;
    while_number++;
    fprintf(asm_file_ptr, "\n\n;starting WHILE\n"
                          "while_%d:\n", while_number);

    if (node->left->type == ComparisonOperatorType) {
        PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
        fprintf(asm_file_ptr, "end_while_%d:\n", while_number);

    } else {
        PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
        fprintf(asm_file_ptr, "cmp rax, 0\n",
                              "je end_while_%d\n", while_number);   
    }  

    PrintAsmNode(asm_file_ptr, node->right, curr_function_struct);
    fprintf(asm_file_ptr, "jmp while_%d\n"
                          "end_while_%d:\n"
                          "\n;end of WHILE\n\n", while_number, while_number);
}

void PrintReturnFromAsmFunc(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(asm_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "printing RETURN\n"));

    PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
    fprintf(asm_file_ptr, "mov rsp, rbp\n"
                          "pop rbp\n"
                          "ret\n", curr_function_struct->variables_count);
}

void PrintOutAsm(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(asm_file_ptr);
    assert(node);

    PrintAsmNode(asm_file_ptr, node->left, curr_function_struct);
    fprintf(asm_file_ptr, "call OUT_FUNCTION\n");
}

void PrintInAsm(FILE *asm_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(asm_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "printing IN\n"));

    fprintf(asm_file_ptr, "call IN_FUNCTION ; printing IN\n");
    PutRaxValueInVariable(asm_file_ptr, node->left, curr_function_struct);
}





