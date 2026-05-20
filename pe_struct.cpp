#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

#include "../diff_struct.h"
#include "lib/tree/diff_dump.h"
#include "math.h"

#include "nasm_back.h"
#include "pe_struct.h"

IMAGE_DOS_HEADER CreateDosHeader() {
    IMAGE_DOS_HEADER image_dos_header = {};
    
    image_dos_header.e_magic    = 0x5A4D;   // magic number 'MZ'
    image_dos_header.e_cblp     = 0x90;
    image_dos_header.e_cp       = 0x3;
    image_dos_header.e_cparhdr  = 0x4;
    image_dos_header.e_maxalloc	= 0xFFFF;
    image_dos_header.e_sp		= 0xB8;
    image_dos_header.e_lfarlc	= 0x40;
    image_dos_header.e_lfanew   = 0x80;	    // смещение до PE заголовка

    return image_dos_header;
}


image_dos_body_t CreateDosBody(FILE *file_lib_ptr) {
    image_dos_body_t image_dos_body = {};

    unsigned char buffer[14] = "";
    fseek(file_lib_ptr, 0x40, SEEK_SET);

    //fread(buffer, 1, 14, file_lib_ptr);
    fread(image_dos_body.body_program, 1, 14, file_lib_ptr);
    const char message[40] = "Hello my name is Sofya and prog cant be";
    memcpy(image_dos_body.body_program + 14, message, strlen(message));

    fseek(file_lib_ptr, 0x74, SEEK_SET);
    fread(image_dos_body.body_program + 52, 1,  0x80 - 0x74, file_lib_ptr);

    return image_dos_body;
}


IMAGE_NT_HEADERS CreateImagePEHeader(FILE *file_lib_ptr) {   //24 bytes
    IMAGE_NT_HEADERS image_pe_header = {};
    
    image_pe_header.Signature = 0x4550; // signature 'PE'
    image_pe_header.FileHeader = CreateImageFileHeader(file_lib_ptr);
    image_pe_header.OptionalHeader = CreateImageOptionalHeader(file_lib_ptr);

    return image_pe_header;
}

IMAGE_FILE_HEADER CreateImageFileHeader(FILE *file_lib_ptr) {
    IMAGE_FILE_HEADER image_file_header = {};

    fseek(file_lib_ptr, 0x84, SEEK_SET);
    fread(&image_file_header, 1, sizeof(IMAGE_FILE_HEADER), file_lib_ptr);
    
    //image_file_header.Machine           = 0x8664;
    //image_file_header.NumberOfSections	= 0x4;
    // ptr to symbol table
    // number of symbols 
    //image_file_header.SizeOfOptionalHeader = 0xF0;
    //image_file_header.Characteristics   = 0x0226;

    return image_file_header;
}

IMAGE_OPTIONAL_HEADER CreateImageOptionalHeader(FILE *file_lib_ptr) {
    IMAGE_OPTIONAL_HEADER image_optional_header = {};

    fseek(file_lib_ptr, 0x98, SEEK_SET);
    fread(&image_optional_header, 1, sizeof(IMAGE_OPTIONAL_HEADER), file_lib_ptr);
    
    image_optional_header.Magic                 = 0x20B;
    //image_optional_header.AddressOfEntryPoint   = 0x1000;
    //image_optional_header.SectionAlignment	
    
    return image_optional_header;
}

const int SECTIONS_NUMBER = 4;

IMAGE_SECTION_HEADER* CreateImageSectionHeader(FILE *file_lib_ptr) {

    assert(file_lib_ptr);

    static IMAGE_SECTION_HEADER image_section_header_array[SECTIONS_NUMBER] = {};

    fseek(file_lib_ptr, 0x188, SEEK_SET);
    fread(&image_section_header_array, 1, sizeof(IMAGE_SECTION_HEADER) * SECTIONS_NUMBER, file_lib_ptr);

    return image_section_header_array;
}

//-------------------------------------------------------------
//-------------------------------------------------------------

const char *const OUTPUT_PE_FILE_NAME = "compiler_pe_output.exe";

labels_array_t LABELS = {};

label_t* CreateNewLabel(const char *curr_label_name, int label_pos) {

    assert(curr_label_name);

    label_t *new_label = (label_t *) calloc(1, sizeof(label_t));

    new_label->label_name                       = curr_label_name;
    new_label->address_array_size               = 1;
    new_label->positions_in_out_file_array      = (int *) calloc(1, sizeof(int));
    new_label->positions_in_out_file_array[0]   = label_pos;

    return new_label;
}

void AddNewLabel(const char *curr_label_name, int label_pos) {

    assert(curr_label_name);

    int curr_labels_count = LABELS.labels_count;

    for (int i = 0; i < curr_labels_count; i++) {
        if ((strcmp(curr_label_name, LABELS.labels_array[i]->label_name)) == 0) {
            int curr_label_addr_count = LABELS.labels_array[i]->address_array_size;
            LABELS.labels_array[i]->positions_in_out_file_array = (int *) realloc(LABELS.labels_array[i]->positions_in_out_file_array, 
                                                                                  curr_label_addr_count + 1);
            
            LABELS.labels_array[i]->positions_in_out_file_array[curr_label_addr_count] = label_pos;
            LABELS.labels_array[i]->address_array_size += 1;

            return;
        }
    }
    
    LABELS.labels_array = (label_t **) realloc(LABELS.labels_array, (curr_labels_count + 1) * sizeof(label_t *));
    label_t *new_label = CreateNewLabel(curr_label_name, label_pos);

    LABELS.labels_array[curr_labels_count] = new_label;
    LABELS.labels_count++;

    return;
}

// смотрим куда надо прыгать, т.е. единственный и неповторимый оригинальный адрес метки
void AddLabelGoalAddress(const char *curr_label_name, int goal_address) {

    assert(curr_label_name);

    int curr_labels_count = LABELS.labels_count;

    for (int i = 0; i < curr_labels_count; i++) {
        if ((strcmp(curr_label_name, LABELS.labels_array[i]->label_name)) == 0) {
            
            LABELS.labels_array[i]->goal_address = goal_address;
            return;
        }
    }

    LABELS.labels_array = (label_t **) realloc(LABELS.labels_array, (curr_labels_count + 1) * sizeof(label_t *));
    label_t *new_label = (label_t *) calloc(1, sizeof(label_t));
        
    new_label->goal_address = goal_address;
    new_label->label_name = curr_label_name;

    LABELS.labels_array[curr_labels_count] = new_label;
    LABELS.labels_count++;

    return;
}

void PutLabelsAddressesInFile(FILE *pe_file_ptr) {

    assert(pe_file_ptr);

    for (int i = 0; i < LABELS.labels_count; i++) {
        for (int j = 0; j < LABELS.labels_array[i]->address_array_size; j++) {

            fseek(pe_file_ptr, LABELS.labels_array[i]->positions_in_out_file_array[j], SEEK_SET);
            _32ADDR(LABELS.labels_array[i]->goal_address - LABELS.labels_array[i]->positions_in_out_file_array[j]);
        }
    }
}

//-------------------------------------------------------------

void CreatePEFile(Tree_t *tokens_graph) {
    
    assert(tokens_graph);

    FILE *pe_file_ptr =  fopen(OUTPUT_PE_FILE_NAME, "wb");
    //fseek(pe_file_ptr, 0, SEEK_SET);

    for (int i = 0; i < 0x1C00; i++) {
        fprintf(pe_file_ptr, "%c", 0);
    }
    fseek(pe_file_ptr, 0, SEEK_SET);

    CreatePEHeader(pe_file_ptr);
    fseek(pe_file_ptr, 0x555, SEEK_SET);
    PrintPEFunc(pe_file_ptr, tokens_graph->root);
    PrintPeEnd(pe_file_ptr);

    fclose(pe_file_ptr);
}


void CreatePEHeader(FILE *pe_file_ptr) {

    assert(pe_file_ptr);

    FILE *file_lib_ptr = fopen("in_out_lib.exe", "rb");

    IMAGE_DOS_HEADER dos_header     = CreateDosHeader();
    image_dos_body_t dos_body       = CreateDosBody(file_lib_ptr);
    IMAGE_NT_HEADERS image_header   = CreateImagePEHeader(file_lib_ptr);
    IMAGE_SECTION_HEADER *section_header_array = CreateImageSectionHeader(file_lib_ptr);

    fwrite(&dos_header,             1, sizeof(IMAGE_DOS_HEADER),                        pe_file_ptr);
    
    fseek(pe_file_ptr, 0x40, SEEK_SET);
    fwrite(&dos_body,               1, sizeof(image_dos_body_t),                        pe_file_ptr);
    
    fseek(pe_file_ptr, 0x80, SEEK_SET);
    fwrite(&image_header,           1, sizeof(IMAGE_NT_HEADERS),                        pe_file_ptr);
    
    fseek(pe_file_ptr, 0x188, SEEK_SET);
    fwrite(section_header_array,    1, sizeof(IMAGE_SECTION_HEADER) * SECTIONS_NUMBER,  pe_file_ptr);
    
    fflush(pe_file_ptr);

    fseek(file_lib_ptr, 0x400, SEEK_SET); 
    fseek(pe_file_ptr, 0x400, SEEK_SET);        // start of .test = 400

    unsigned char lib_buffer[0x155] = {};
    fread(lib_buffer, 1, 0x155, file_lib_ptr); //copying in-out lib to file + it has jump table
    fwrite(lib_buffer, 1, 0x155, pe_file_ptr);

    fflush(pe_file_ptr);
    fclose(file_lib_ptr);
    //jmp table addrs: 0x400, 0x405, 0x410 
}

void PrintPeEnd(FILE *pe_file_ptr) {

    assert(pe_file_ptr);

    FILE *file_lib_ptr = fopen("in_out_lib.exe", "rb");

    fseek(file_lib_ptr, 0x800, SEEK_SET); 
    fseek(pe_file_ptr, 0x800, SEEK_SET);        // start of .test = 400
    
    unsigned char lib_buffer[0x1B40] = {};
    fread(lib_buffer, 1, 0x1B40 - 0x800, file_lib_ptr); //copying in-out lib to file + it has jump table
    fwrite(lib_buffer, 1, 0x1B40 - 0x800, pe_file_ptr);

    fflush(pe_file_ptr);
    fclose(file_lib_ptr);
}

#define SYNTAX_ERROR { fprintf(stderr, "SYNTAX ERROR from " __FILE__ ":%d:0 at %s\n\n", __LINE__, __FUNCTION__); assert(NULL); }

void PrintPENode(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {

    assert(pe_file_ptr);
    assert(node);
    assert(curr_function_struct);
    
    switch(node->type) {
        case EmptyOperatorType:
            PrintPENode(pe_file_ptr, node->left, curr_function_struct);
            PrintPENode(pe_file_ptr, node->right, curr_function_struct);
            return;

        case NumberType:
            //int curr_num = round(node->value.num_type_value);
            _MOV_RN(_RAX, (int)round(node->value.num_type_value));
            //fprintf(pe_file_ptr, "mov rax, %.0lf ;pushing number\n", round(node->value.num_type_value)); // потому что мой процессор работает только на интах
            return;

        case VariableType:
            MovPEVariableInAx(pe_file_ptr, node, curr_function_struct);
            return;

        case OperationType:
            PrintPEOperation(pe_file_ptr, node, curr_function_struct);
            return;

        case ComparisonOperatorType:
            PrintPEComparison(pe_file_ptr, node, curr_function_struct);
            return;

        case ControlStructureType:
            switch(GET_CONTROL_STRUCTURE_TYPE(node)) {
                case IfOperator:
                    PrintIfStructurePE(pe_file_ptr, node, curr_function_struct);
                    return;

                case BeginWhileCycle:
                    PrintWhileStructurePE(pe_file_ptr, node, curr_function_struct);
                    return;

                case ReturnOperator:
                    PrintReturnFromPEFunc(pe_file_ptr, node, curr_function_struct);
                    return;

                case PrintOperator:
                    PrintOutPE(pe_file_ptr, node, curr_function_struct);
                    return;

                case InVariableOperator:
                    PrintInPE(pe_file_ptr, node, curr_function_struct);
                    return;

                case EqualizationOperator:
                    PrintPEEqualization(pe_file_ptr, node, curr_function_struct);
                    return;

                default:
                    SYNTAX_ERROR;
            }

        case FunctionCallType:
            PrintFunctionCallPE(pe_file_ptr, node, curr_function_struct);
            return;

        default:
            SYNTAX_ERROR;
    }
}

void PrintPEFunc(FILE *pe_file_ptr, Node_t *node) { // надо родить 
                                                     // надо сделать подсчет адресов функций и как-нибудь там считать байты, а потом второй проходкой подставить адреса
    assert(pe_file_ptr);
    assert(node);
ON_DEBUG(fprintf(stderr, "printing FUNC\n"));
    if (node->type == NewFuncType) {
        PrintPEFunc(pe_file_ptr, node->left);
        PrintPEFunc(pe_file_ptr, node->right);

        return;
    }

    if (node->type != FunctionType)
        SYNTAX_ERROR;

    AddLabelGoalAddress(GET_FUNCTION_NAME(node), ftell(pe_file_ptr));
    _PUSH_R(_RBP);
    _MOV_RR(_RBP, _RSP);
    //fprintf(asm_file_ptr, "push rbp\n"
    //                      "mov rbp, rsp\n");
    PrintPENode(pe_file_ptr, node->left, functions_array[node->value.function_index_in_array]);
    _MOV_RR(_RSP, _RBP);
    _RET();
    //fprintf(asm_file_ptr, "mov rsp, rbp\n"
    //                      "pop rbp\n"
    //                      "ret\n", GET_FUNCTION_VARIABLES_COUNT(node) - GET_FUNCTION_PARAMS_COUNT(node));
}

void PrintFunctionCallPE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(pe_file_ptr);
    assert(node);
    
ON_DEBUG(fprintf(stderr, "printing CALL\n"));

    Node_t *curr_empty_node = node->right;
    for (int i = 0; i < GET_FUNCTION_PARAMS_COUNT(node->left); i++) { // представим, что у маня есть миддл-энд и call вывзывает ноду типа функция а не хуй пойми что
        if (curr_empty_node->type == EmptyOperatorType)
            PrintPENode(pe_file_ptr, curr_empty_node->right, curr_function_struct);
        else    
            PrintPENode(pe_file_ptr, curr_empty_node, curr_function_struct);

        _PUSH_R(_RAX); // pushing curr param
        //fprintf(asm_file_ptr, "\n\n;printing param num %d\n\n"
        //                      "push rax\n", i+1);

        curr_empty_node = curr_empty_node->left;
    } 
    
    _CALL(0);
    AddNewLabel(GET_FUNCTION_NAME(node->left), (int)ftell(pe_file_ptr));

    _ADD_RN(_RSP, 8*GET_FUNCTION_PARAMS_COUNT(node->left));
    //fprintf(asm_file_ptr, "call %s ;Calling function\n", GET_FUNCTION_NAME(node->left));
    //fprintf(asm_file_ptr, "add rsp, 8*%d\n", GET_FUNCTION_PARAMS_COUNT(node->left));
}

void PrintPEEqualization(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(pe_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "printing equalization, %s:%d\n", OUTPUT_PE_FILE_NAME, ftell(pe_file_ptr)));

    PrintPENode(pe_file_ptr, node->left, curr_function_struct);

    _PUSH_R(_RAX);
}

void MovPEVariableInAx(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {

    assert(pe_file_ptr);
    assert(node);
    
ON_DEBUG(fprintf(stderr, "moving VARIABLE, %s:%d\n", OUTPUT_PE_FILE_NAME, ftell(pe_file_ptr)));

    _ADD_RN(_RBP, GET_VARIABLE_OFFSET(node));
    _MOV_RM(_RAX, _RBP);
    _SUB_RN(_RBP, GET_VARIABLE_OFFSET(node));
}

void PutRaxValueInVariablePE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {

    assert(pe_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "moving VARIABLE\n"));

    _ADD_RN(_RBP, GET_VARIABLE_OFFSET(node));
    _MOV_MR(_RBP, _RAX);
    _SUB_RN(_RBP, GET_VARIABLE_OFFSET(node));
    //fprintf(asm_file_ptr, "mov [rbp + %d], rax ; moving rax in var %s\n", GET_VARIABLE_OFFSET(node), GET_VARIABLE_NAME(node));
}

void PrintPEOperation(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(pe_file_ptr);
    assert(node);

    static int divisions_number = 0;

ON_DEBUG(fprintf(stderr, "printing OPERATION, %s:%d\n", OUTPUT_PE_FILE_NAME, ftell(pe_file_ptr)));

    if (GET_OPERATION_ASM_NAME(node) == NULL)
        SYNTAX_ERROR;

    if (GET_OPERATION_TYPE(node) == SquareRootOperation) {
        
        PrintPENode(pe_file_ptr, node->left, curr_function_struct);
        _CALL(12); 
        return;
    }

    PrintPENode(pe_file_ptr, node->left, curr_function_struct);
    _PUSH_R(_RAX);

    PrintPENode(pe_file_ptr, node->right, curr_function_struct);
    _POP(_RBX);
    _XCHG(_RAX, _RBX);

    switch(GET_OPERATION_TYPE(node)) {
        case MultiplicationOperation:
            _IMUL(_RBX);
            break;

        case DivisionOperation: 
            _CQO();
            _IDIV(_RBX);
            break;
        
        case AddictionOperation:
            _ADD_RR(_RAX, _RBX);
            break;

        case SubstractionOperation:
            _SUB_RR(_RAX, _RBX);
            break;

        default:
            SYNTAX_ERROR;
    }
/*   
    if(GET_OPERATION_TYPE(node) == SquareRootOperation) {
        PrintPENode(pe_file_ptr, node->left, curr_function_struct);
        
        _CALL(12); //calling sqrt
    
    } else if (GET_OPERATION_TYPE(node) == MultiplicationOperation) {
        PrintPENode(pe_file_ptr, node->left, curr_function_struct);
        _PUSH_R(_RAX);
    
        PrintPENode(pe_file_ptr, node->right, curr_function_struct);
        _POP(_RBX);
        _XCHG(_RAX, _RBX);
        _IMUL(_RBX);
    
    } else if (GET_OPERATION_TYPE(node) == DivisionOperation) {
        PrintPENode(pe_file_ptr, node->left, curr_function_struct);
        _PUSH_R(_RAX);

        PrintPENode(pe_file_ptr, node->right, curr_function_struct);
        _POP(_RBX);
        _XCHG(_RAX, _RBX);
        _CQO();
        _IDIV(_RBX);

    } else if (GET_OPERATION_ARGUMENTS_COUNT(node) == Binary) {
        PrintPENode(pe_file_ptr, node->left, curr_function_struct);
        
        fprintf(pe_file_ptr, "push rax ;pushing first arg of binary operation %s\n", GET_OPERATION_NAME(node));
        
        PrintPENode(pe_file_ptr, node->right, curr_function_struct);
        fprintf(pe_file_ptr, "pop rbx ;poping first arg of binary operation\n"
                              "xchg rbx, rax\n"); // итого в rax результат первого аргумента, в rbx второго
    
        switch (GET_OPERATION_TYPE(node)) {
            case 
        }
        fprintf(pe_file_ptr, "%s rax, rbx; printing operation\n", GET_OPERATION_ASM_NAME(node));
    
    } else
        SYNTAX_ERROR;
        // вообще-то едсинвтенный унарный должен быть корень */
}

void PrintPEComparison(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(pe_file_ptr);
    assert(node);

    PrintPENode(pe_file_ptr, node->left, curr_function_struct);
    _PUSH_R(_RAX);          //first param of comparison
    
    PrintPENode(pe_file_ptr, node->right, curr_function_struct);
    _POP(_RBX);             // second param of comparison
    _CMP_RR(_RBX, _RAX);    // comparing

ON_DEBUG(fprintf(stderr, "printing COMPARISON, %s:%d\n", OUTPUT_PE_FILE_NAME, ftell(pe_file_ptr)));

    switch(GET_COMPARISON_OPERATOR_TYPE(node)) {
        case EqualityComparison:
            _JNE(0);
            break;

        case LessComparison:
            _JGE(0);
            break;

        case LessOrEqualComparison:
            _JG(0);
            break;

        case GreaterComparison:
            _JLE(0);
            break;   
        
        case GreaterOrEqualityComparison:
            _JL(0);
            break;

        case DenialComparison:
            _JE(0);
            break;

        default:
            SYNTAX_ERROR;
    }
}

void PrintIfStructurePE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(pe_file_ptr);
    assert(node);
    
ON_DEBUG(fprintf(stderr, "printing IF\n"));

    static int if_number = 0;
    int curr_if_number = if_number;
    if_number++;

    char *label_name_string = (char *) calloc(100, sizeof(char));
    sprintf(label_name_string, "end_if_%d", curr_if_number);

    if (node->left->type == ComparisonOperatorType) {
        PrintPENode(pe_file_ptr, node->left, curr_function_struct);

        AddNewLabel(label_name_string, (int)(ftell(pe_file_ptr) - 4)); // 4 bytes is address above current

    } else {
        PrintPENode(pe_file_ptr, node->left, curr_function_struct);
        
        _CMP_RN(_RAX, 0);
        _JE(0);
        AddNewLabel(label_name_string, (int)(ftell(pe_file_ptr) - 4));
    }    

    if (node->right->type == ControlStructureType && GET_CONTROL_STRUCTURE_TYPE(node->right) == IfElseOperator) {
ON_DEBUG(fprintf(stderr, "printing ELSE, %s:%d\n", OUTPUT_PE_FILE_NAME, ftell(pe_file_ptr)));
        PrintPENode(pe_file_ptr, node->right->left, curr_function_struct);
        
        char *if_else_label_string = (char *) calloc(100, sizeof(char));
        sprintf(if_else_label_string, "end_if_else_%d", curr_if_number);
        _JMP(0);
        
        AddNewLabel(if_else_label_string, (int)(ftell(pe_file_ptr) - 4));
        AddLabelGoalAddress(label_name_string, (int)(ftell(pe_file_ptr)));

        PrintPENode(pe_file_ptr, node->right->right, curr_function_struct);
        AddLabelGoalAddress(if_else_label_string, (int)(ftell(pe_file_ptr)));

        return;
    }

    PrintPENode(pe_file_ptr, node->right, curr_function_struct);
    AddLabelGoalAddress(label_name_string, (int)(ftell(pe_file_ptr)));
}

void PrintWhileStructurePE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(pe_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "printing WHILE, %s:%d\n", OUTPUT_PE_FILE_NAME, ftell(pe_file_ptr)));

    static int while_number = 0;
    while_number++;

    char *label_while_start_name_string = (char *) calloc(100, sizeof(char));
    char *label_while_end_name_string   = (char *) calloc(100, sizeof(char));
    sprintf(label_while_start_name_string, "while_%d", while_number);
    sprintf(label_while_end_name_string, "end_while_%d", while_number);

    AddNewLabel(label_while_start_name_string, (int)ftell(pe_file_ptr));

    if (node->left->type == ComparisonOperatorType) {
        PrintPENode(pe_file_ptr, node->left, curr_function_struct);
        AddNewLabel(label_while_end_name_string, (int)(ftell(pe_file_ptr) - 4));
        //fprintf(asm_file_ptr, "end_while_%d:\n", while_number);

    } else {
        PrintPENode(pe_file_ptr, node->left, curr_function_struct);

        _CMP_RN(_RAX, 0);
        _JE(0);
        AddNewLabel(label_while_end_name_string, (int)(ftell(pe_file_ptr) - 4));
        //fprintf(asm_file_ptr, "cmp rax, 0\n",
        //                      "je end_while_%d\n", while_number);   
    }  

    PrintPENode(pe_file_ptr, node->right, curr_function_struct);
    
    _JMP(0);
    AddNewLabel(label_while_end_name_string, (int)ftell(pe_file_ptr));
    //fprintf(asm_file_ptr, "jmp while_%d\n"
    //                      "end_while_%d:\n"
    //                      "\n;end of WHILE\n\n", while_number, while_number);
}

void PrintReturnFromPEFunc(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(pe_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "printing RETURN, %s:%d\n", OUTPUT_PE_FILE_NAME, ftell(pe_file_ptr)));

    _MOV_RR(_RSP, _RBP);
    _POP(_RBP);
    _RET(); //return
}

void PrintOutPE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(pe_file_ptr);
    assert(node);

    PrintPENode(pe_file_ptr, node->left, curr_function_struct);
    _CALL(5);
}

void PrintInPE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct) {
    
    assert(pe_file_ptr);
    assert(node);

ON_DEBUG(fprintf(stderr, "printing IN\n"));

    _CALL(7);
    PutRaxValueInVariablePE(pe_file_ptr, node->left, curr_function_struct);
}
 