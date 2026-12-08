#pragma once
#include "utils.h"
#include "CPU.h"

class LoadStore : public CPU {
private:
	MPI_Comm comm;
public:
	LoadStore(MPI_Comm);
	void run();
};