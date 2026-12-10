#pragma once
#include "utils.h"
#include "CPU.h"

class Fetch : public CPU{
private:
	uint16_t f_cache[64] = {};
	fw fw_block;
//	uint16_t fetch_window_buf[4] = {};
	MPI_Comm comm;

	void display_fw();
public:
	Fetch(MPI_Comm);
	void get_fw(MPI_Status);
	void run();

	//To be done:
	uint16_t check_cache();
};