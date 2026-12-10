#pragma once
#include "utils.h"
#include "CPU.h"

class Decode : public CPU {
private:
	instruction instr;
	MPI_Comm comm;
	queue<uint16_t> fetch_queue;

	void load_fetched_words(uint16_t *fw);
	void instruction_decode();
public:
	Decode(MPI_Comm);
	void run();
};