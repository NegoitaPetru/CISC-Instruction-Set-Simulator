#pragma once
#include "utils.h"
#include "CPU.h"

class Decode : public CPU {
private:
	instruction instr;
	uint16_t fetch_window_buff[4] = {};
	MPI_Comm comm;

	void instruction_decode();
public:
	Decode(MPI_Comm);
	void run();
};