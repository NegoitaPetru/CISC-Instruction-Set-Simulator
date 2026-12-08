#pragma once
#include "utils.h"

enum Flag : uint16_t {
	FLAG_ZERO = 1u << 0,
	FLAG_EQUAL = 1u << 1,
	FLAG_GREATER = 1u <<2,
};

class CPU{
private:
	MPI_Comm steps;
	MPI_Status status;

	// s-ar putea sa dorim sa o facem generala, nu numai pentru EXEC. vedem
	void send_regs_status();
protected:
	registers regs;
public:
	virtual void display_regs();

	CPU();
	void reset();

	// Might do it virtual for fun
	void run(char *exec);

};