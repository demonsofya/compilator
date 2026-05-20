#ifndef PE_STRUCT_H_INCLUDED
#define PE_STRUCT_H_INCLUDED

//typedef USHORT unsigned short;
//typedef unsigned short  WORD;  
//typedef unsigned int    DWORD;
//typedef unsigned long long QWORD;
#include <windows.h>
/*
struct image_dos_header_t {
    unsigned short magic_dos_num = 0x4d5a; // 'MZ'
    unsigned short const_header_body[12] = {0x9000, 0x0300, 0, 0x0400, 0, 0xFFFF, 0, 0xB800, 0,0, 0, 0x4000};
    unsigned short cost_reserved_header_body[17] = {};
    DWORD          dos_pe_header_offset = 0x80000000;
}; // full size 64 bytes


struct image_dos_header_command_t {
    unsigned short dos_command_begin[7] = {0xe1f, 0xba0e, 0xb4, 0x9cd, 0x21b8, 0x14c, 0xcd21};
    char dos_command_message[38] = {'T', 'h', 'i', 's', ' ', 'p', 'r', 'o', 'g', 'r', 'a', 'm', ' ', 'c', 'a', 'n', 'n', 'o', 't', 'b', 'e', ' ', 'r' , 'u', 'n', ' ', 'i', 'n', ' ', 'D', 'O', 'S', ' ', 'm', 'o', 'd', 'e'};
    unsigned short dos_command_end[6] = {0x2e0d, 0x0d0a, 0x2400};
};

struct image_file_header_t {
    DWORD pe_signature = 0x50450000;
    WORD  proc_architecture = 0x6486;
    WORD  sections_count = 0x0400;
    DWORD creating_time;
    DWORD symbol_table_ptr;
    DWORD symbols_number;
    WORD  size_of_optional_header = 0xF000;
    WORD  flags = 0x2602;
};

struct optional_file_header_t {

};
*/

struct image_dos_body_t {
    unsigned char body_program[64];
};

#define _PE(arg) fprintf(pe_file_ptr, "%c", (unsigned char)arg);fflush(pe_file_ptr); // printing 1 byte = 8 bit

#define _RAX 0b000
#define _RBX 0b011
#define _RCX 0b001
#define _RDX 0b010
#define _RBP 0b101
#define _RSP 0b100
#define _RSI 0b110
#define _RDI 0b111

#define _MOD_REG    0b11        // rax
#define _MOD_MEM    0b00        // [rax]
#define _MOD_DISP8  0b01        // [rax + disp8]
#define _MOD_DISP32 0b10        // [rax + disp32] 

#define _OPC_ADD 0b000
#define _OPC_OR  0b001
#define _OPC_AND 0b100
#define _OPC_SUB 0b101
#define _OPC_XOR 0b110
#define _OPC_CMP 0b111

#define _TEST(r1, r2) _PE(0x48);_PE(0x85);_PE(0b11);_PE(r2);_PE(r1);

#define _MOV_RR(r1, r2) _PE(0x48);_PE(0x89);_PE(_MOD_REG<<6|r2<<3|r1);
#define _MOV_RM(r1, r2) _PE(0x48);_PE(0x8B);_PE(_MOD_MEM<<6|r1<<3|r2); // mov rax, [rax]
#define _MOV_MR(r1, r2) _PE(0x48);_PE(0x89);_PE(_MOD_MEM<<6|r2<<3|r1); // mov [rax], rax
#define _MOV_RN(r, num) _PE(0xB8|r);\
                        _PE((num)&0xFF);_PE((num>>8)&0xFF);_PE((num>>16)&0xFF);_PE((num>>24)&0xFF);

#define _PUSH_R(r)      _PE(0x50|r);
#define _PUSH_NUM(num)  _PE(0x6A);_PE(num);

#define _POP(r)         _PE(0x58|r);

#define _RET()          _PE(0xC3)

#define _CQO()          _PE(0x48);_PE(0x99);

//#define _NUM_8_32(num)  {if ((unsigned int)num <= 0xFF) {_PE(0x83);_PE(_MOD_REG<<6|0b000000|r);_PE(num);} else {_PE(0x81);_PE(_MOD_REG<<6|0b000000|r);_NUM32(num);}}
#define _NUM32(num)     _PE((num)&0xFF);_PE((num>>8)&0xFF);_PE((num>>16)&0xFF);_PE((num>>24)&0xFF);
                        
//-----------------------ARITHMETIC-----------------------//
#define _ADD_RR(r1, r2) _PE(0x48);_PE(0x01);_PE(_MOD_REG<<6|r2<<3|r1);
#define _SUB_RR(r1, r2) _PE(0x48);_PE(0x29);_PE(_MOD_REG<<6|r2<<3|r1);
#define _XOR_RR(r1, r2) _PE(0x48);_PE(0x31);_PE(_MOD_REG<<6|r2<<3|r1);
#define _XCHG(r1, r2)   _PE(0x48);_PE(0x87);_PE(_MOD_REG<<6|r2<<3|r1);

#define _ADD_RN(r, num) _PE(0x48);{if (abs(num) <= 0xEF) {_PE(0x83);_PE(_MOD_REG<<6|0b000000|r);_PE(num);} else {_PE(0x81);_PE(_MOD_REG<<6|0b000000|r);_NUM32(num);}}
#define _SUB_RN(r, num) _PE(0x48);{if (abs(num) <= 0xEF) {_PE(0x83);_PE(_MOD_REG<<6|0b101000|r);_PE(num);} else {_PE(0x81);_PE(_MOD_REG<<6|0b101000|r);_NUM32(num);}}

#define _INC(r)         _PE(0x48);_PE(0xFF);_PE(_MOD_REG<<6|0b000000|r);
#define _DEC(r)         _PE(0x48);_PE(0xFF);_PE(_MOD_REG<<6|0b001000|r);
#define _NOT(r)         _PE(0x48);_PE(0xF7);_PE(_MOD_REG<<6|0b010000|r);
#define _AND(r)         _PE(0x48);_PE(0x21);_PE(_MOD_REG<<6|0b000000|r);

#define _CMP_RR(r1, r2) _PE(0x48);_PE(0x39);_PE(_MOD_REG<<6|r2<<3|r1);
#define _CMP_RN(r, num) _PE(0x48);{if (abs(num) <= 0xEF) {_PE(0x83);_PE(_MOD_REG<<6|0b000000|r);_PE(num);} else {_PE(0x81);_PE(_MOD_REG<<6|0b111000|r);_NUM32(num);}}
// добавить cmp rn

#define _MUL(r)         _PE(0x48);_PE(0xF7);_PE(_MOD_REG<<6|0b100000|r);
#define _IMUL(r)        _PE(0x48);_PE(0xF7);_PE(_MOD_REG<<6|0b101000|r);
#define _DIV(r)         _PE(0x48);_PE(0xF7);_PE(_MOD_REG<<6|0b110000|r);
#define _IDIV(r)        _PE(0x48);_PE(0xF7);_PE(_MOD_REG<<6|0b111000|r);
#define _IMUL(r)        _PE(0x48);_PE(0xF7);_PE(_MOD_REG<<6|0b101000|r);
#define _IDIV(r)        _PE(0x48);_PE(0xF7);_PE(_MOD_REG<<6|0b111000|r);
//--------------------------------------------------------//

#define _32ADDR(rel32) _PE((rel32)&0xFF);_PE((rel32>>8)&0xFF);_PE((rel32>>16)&0xFF);_PE((rel32>>24)&0xFF);


#define _CALL(rel32)    _PE(0xE8); \
                        _32ADDR(rel32)

//-----------------------JMP------------------------------//
#define _JMP(rel32)     _PE(0xE9); \
                        _32ADDR(rel32)


#define _JE(rel32)      _PE(0x0F);_PE(0x84);_32ADDR(rel32)
#define _JNE(rel32)     _PE(0x0F);_PE(0x85);_32ADDR(rel32)
#define _JZ(rel32)  _JE(rel32)
#define _JNZ(rel32) _JNE(rel32)


#define _JA(rel32)      _PE(0x0F);_PE(0x87);_32ADDR(rel32)
#define _JB(rel32)      _PE(0x0F);_PE(0x82);_32ADDR(rel32)
#define _JAE(rel32)     _PE(0x0F);_PE(0x83);_32ADDR(rel32)
#define _JBE(rel32)     _PE(0x0F);_PE(0x86);_32ADDR(rel32)
#define _JNAE(rel32) _JB(rel32)
#define _JNBE(rel32) _JA(rel32)
#define _JNA(rel32)  _JBE(rel32)
#define _JNB(rel32)  _JAE(rel32)


#define _JG(rel32)      _PE(0x0F);_PE(0x8F); \
                        _32ADDR(rel32)
#define _JL(rel32)      _PE(0x0F);_PE(0x8C); \
                        _32ADDR(rel32)
#define _JGE(rel32)     _PE(0x0F);_PE(0x8D); \
                        _32ADDR(rel32)
#define _JLE(rel32)     _PE(0x0F);_PE(0x8E); \
                        _32ADDR(rel32)
#define _JNGE(rel32) _JL(rel32)
#define _JNLE(rel32) _JG(rel32)
#define _JNG(rel32)  _JLE(rel32)
#define _JNL(rel32)  _JGE(rel32)


#define _JS(rel32)      _PE(0x0F);_PE(0x88); \
                        _32ADDR(rel32)
#define _JNS(rel32)     _PE(0x0F);_PE(0x89); \
                        _32ADDR(rel32)


#define _JO(rel32)      _PE(0x0F);_PE(0x80); \
                        _32ADDR(rel32)
#define _JNO(rel32)     _PE(0x0F);_PE(0x81); \
                        _32ADDR(rel32)
//--------------------------------------------------------//

const int ERROR_GOAL_ADDRESS_NUM = 666;

struct label_t {
    const char* label_name;
    int* positions_in_out_file_array;
    //int* self_address_array; // label's ip array
    int goal_address = ERROR_GOAL_ADDRESS_NUM;
    int address_array_size;
};

struct labels_array_t {
    int labels_count;
    label_t** labels_array;
};

IMAGE_DOS_HEADER CreateDosHeader();
image_dos_body_t CreateDosBody(FILE *file_lib_ptr);
IMAGE_NT_HEADERS CreateImagePEHeader(FILE *file_lib_ptr);
IMAGE_FILE_HEADER CreateImageFileHeader(FILE *file_lib_ptr);
IMAGE_OPTIONAL_HEADER CreateImageOptionalHeader(FILE *file_lib_ptr);
IMAGE_SECTION_HEADER* CreateImageSectionHeader(FILE *file_lib_ptr);

label_t* CreateNewLabel(const char *curr_label_name, int label_pos);
void AddNewLabel(const char *curr_label_name, int label_pos);
void AddLabelGoalAddress(const char *curr_label_name, int goal_address);
void PutLabelsAddressesInFile(FILE *pe_file_ptr);

void CreatePEFile(Tree_t *tokens_graph);
void CreatePEHeader(FILE *pe_file_ptr);
void PrintPeEnd(FILE *pe_file_ptr);

void PrintPENode(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);

void PrintPEFunc(FILE *pe_file_ptr, Node_t *node);
void PrintFunctionCallPE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);

void PrintPEEqualization(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);
void MovPEVariableInAx(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);
void PutRaxValueInVariablePE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);

void PrintPEOperation(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);
void PrintPEComparison(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);

void PrintIfStructurePE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);
void PrintWhileStructurePE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);

void PrintReturnFromPEFunc(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);

void PrintOutPE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);
void PrintInPE(FILE *pe_file_ptr, Node_t *node, Function_t *curr_function_struct);

#endif