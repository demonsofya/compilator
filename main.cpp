#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

#include "lib/tree/diff_dump.h"
#include "../diff_struct.h"
#include "nasm_back.h"
#include "input_back.h"
#include "counting_offsets.h"
#include "pe_struct.h"

int main()
{
    system("chcp 1251");

    //printf("%s", TranslateWordToEnglish("люлю лшкю пюлс нвемэ днкцн юанаю"));

    //Tree_t *tree = GetGraph();
    //TreeDump(tree, __FILE__, __FUNCTION__, __LINE__, "Dump in main", 0);
    
    Tree_t *tree = GetBackendBaseFromFile();
    TreeDump(tree, __FILE__, __FUNCTION__, __LINE__, "Dump in main", 0);
    CountOffsets(tree);

    CreateAsmFile(tree);

    CreatePEFile(tree);
    fprintf(stderr, "Program ended");
    return 0;
}
