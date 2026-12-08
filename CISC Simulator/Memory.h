#pragma once
#include "utils.h"

class Memory {
private:
	uint16_t mem[0x10000];
	uint16_t stack_base;
	uint16_t stack_size;
	uint16_t SP;
	
	void load_fetch_window(uint16_t*,uint16_t);
public:
	Memory(std::string path, uint16_t st_base, uint16_t st_size);
	void run();
	void pop_and_send();
	void push();
};
