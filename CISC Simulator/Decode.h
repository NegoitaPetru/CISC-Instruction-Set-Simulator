#pragma once
#include "utils.h"
#include "CPU.h"

enum instr_masks {
	src_mask = (1u << 5)-1,
};
class Decode : public CPU {
private:
	instruction instr;
	MPI_Comm comm;
	queue<uint16_t> fetch_queue;

	void reset_instr();
	void load_fetched_words(uint16_t *fw);
	void instruction_decode();
	void display_instruction(instruction);
public:
	Decode(MPI_Comm);
	void run();
};