#pragma once
#include "utils.h"
#include "CPU.h"

class Execute : public CPU {
private:
	instruction instr;
	MPI_Comm comm;
	void get_cpu_regs();
	void send_regs_to_cpu();
public:
	Execute(MPI_Comm);


	void run();


};