FLAGS=-g -Wshadow -Winit-self -Wredundant-decls -Wcast-align -Wundef -Wfloat-equal -Winline -Wunreachable-code -Wmissing-declarations -Wmissing-include-dirs -Wswitch-enum -Wswitch-default -Weffc++ -Wmain -Wextra -Wall -g -pipe -fexceptions -Wcast-qual -Wconversion -Wctor-dtor-privacy -Wempty-body -Wformat-security -Wformat=2 -Wignored-qualifiers -Wlogical-op -Wno-missing-field-initializers -Wnon-virtual-dtor -Woverloaded-virtual -Wpointer-arith -Wsign-promo -Wstack-usage=8192 -Wstrict-aliasing -Wstrict-null-sentinel -Wtype-limits -Wwrite-strings -Werror=vla -D_DEBUG -D_EJUDGE_CLIENT_SIDE

all: back

back : main.o input_back.o mathematics.o diff_dump.o diff.o buffer.o nasm_back.o counting_offsets.o pe_struct.o
	g++ main.o input_back.o mathematics.o diff_dump.o diff.o buffer.o nasm_back.o counting_offsets.o pe_struct.o -o back $(FLAGS)

main.o : main.cpp lib/tree/diff_dump.h ../diff_struct.h input_back.h nasm_back.h counting_offsets.h pe_struct.h
	g++ -c main.cpp $(FLAGS)

input_back.o : input_back.cpp ../diff_struct.h lib/onegin/buffer.h lib/tree/diff_dump.h input_back.h
	g++ -c input_back.cpp $(FLAGS)

nasm_back.o : nasm_back.cpp nasm_back.h ../diff_struct.h lib/tree/diff_dump.h 
	g++ -c nasm_back.cpp $(FLAGS)

diff.o : lib/tree/diff.cpp ../diff_struct.h lib/math/mathematics.h
	g++ -c lib/tree/diff.cpp $(FLAGS)

diff_dump.o : lib/tree/diff_dump.cpp lib/tree/diff_dump.h ../diff_struct.h
	g++ -c lib/tree/diff_dump.cpp $(FLAGS)

buffer.o : lib/onegin/buffer.cpp lib/onegin/buffer.h
	g++ -c lib/onegin/buffer.cpp $(FLAGS)

mathematics.o : lib/math/mathematics.cpp lib/math/mathematics.h
	g++ -c lib/math/mathematics.cpp $(FLAGS)

counting_offsets.o : counting_offsets.cpp counting_offsets.h ../diff_struct.h
	g++ -c counting_offsets.cpp $(FLAGS)

pe_struct.o : pe_struct.cpp pe_struct.h nasm_back.h ../diff_struct.h lib/tree/diff_dump.h 
	g++ -c pe_struct.cpp $(FLAGS)

.PHONY: clean

clean:
	del *.o