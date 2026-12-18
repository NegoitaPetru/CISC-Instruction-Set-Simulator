#pragma once
#include "mpi.h"
#include <iostream>
#include <string>
#include <stdint.h>
#include <fstream>
#include <queue>
#include <array>

// Processes
#define MEMORY_PROC 1
#define CPU_PROC 0
using namespace std;

constexpr int FETCH_PROC = 0;
constexpr int LS_PROC = 1;
constexpr int DECODE_PROC = 2;
constexpr int EXEC_PROC = 3;

// Tags: format 0x00
// byte 1: sender specifier (0 -> CPU | 1 -> MEM | 2 -> FETCH | 3 -> LS | 4 -> DECODE | 5 -> EXECUTE)
// byte 2: destination specifier TBD
constexpr int TAG_STOP = 0x00;
constexpr int TAG_START = 0x01;
constexpr int TAG_CPU_SEND_REGS = 0x02;

constexpr int TAG_MEM_FW = 0x10;
constexpr int TAG_MEM_MEM = 0x11;
constexpr int TAG_MEM_STORE = 0x12;


constexpr int TAG_FE_REQ_FW = 0x20;
constexpr int TAG_FE_CYCLE = 0x21;
constexpr int TAG_FE_DE_OK = 0x22;
constexpr int TAG_FE_DE_DUMMY = 0x23;



constexpr int TAG_DE_ACK_FE = 0x30;
constexpr int TAG_DE_EXEC = 0x31;
constexpr int TAG_DE_CYCLE = 0x32;
constexpr int TAG_DE_FW_REFUSE = 0x33;
constexpr int TAG_DE_FW_ACCEPT = 0x34;



constexpr int TAG_LS_REQ_FW = 0x40;
constexpr int TAG_LS_REQ_MEM = 0x41;
constexpr int TAG_LS_FW = 0x42;
constexpr int TAG_LS_MEM = 0x43;
constexpr int TAG_LS_STORE = 0x44;
constexpr int TAG_LS_CYCLE = 0x45;


constexpr int TAG_EXEC_STOP = 0x50;
constexpr int TAG_EXEC_REQ_MEM = 0x51;
constexpr int TAG_EXEC_MEM_STORE = 0x52;
constexpr int TAG_EXEC_CYCLE = 0x53;
constexpr int TAG_EXEC_GET_REGS = 0x54;
//constexpr int TAG_EXEC_SEND_REGS = 0x55;

// src1/src2 encodings
constexpr uint16_t enc_null = 0b00000;
constexpr uint16_t enc_imm = 0b00001;
constexpr uint16_t enc_address = 0b00010;
constexpr uint16_t enc_sp_reg = 0b00011;
constexpr uint16_t enc_stack_base = 0b00100;
constexpr uint16_t enc_stack_size = 0b00101;

constexpr uint16_t enc_r0 = 0b01000;
constexpr uint16_t enc_r1 = 0b01001;
constexpr uint16_t enc_r2 = 0b01010;
constexpr uint16_t enc_r3 = 0b01011;
constexpr uint16_t enc_r4 = 0b01100;
constexpr uint16_t enc_r5 = 0b01101;
constexpr uint16_t enc_r6 = 0b01110;
constexpr uint16_t enc_r7 = 0b01111;

constexpr uint16_t enc_addr_r0 = 0b11000;
constexpr uint16_t enc_addr_r1 = 0b11001;
constexpr uint16_t enc_addr_r2 = 0b11010;
constexpr uint16_t enc_addr_r3 = 0b11011;
constexpr uint16_t enc_addr_r4 = 0b11100;
constexpr uint16_t enc_addr_r5 = 0b11101;
constexpr uint16_t enc_addr_r6 = 0b11110;
constexpr uint16_t enc_addr_r7 = 0b11111;

// opcode encodings
constexpr uint16_t opcode_add = 0b000001;
constexpr uint16_t opcode_sub = 0b000010;
constexpr uint16_t opcode_mov = 0b000011;
constexpr uint16_t opcode_mul = 0b000100;
constexpr uint16_t opcode_div = 0b000101;
constexpr uint16_t opcode_cmp = 0b000110;

constexpr uint16_t opcode_jmp = 0b000111;
constexpr uint16_t opcode_je = 0b001001;
constexpr uint16_t opcode_jl = 0b001010;
constexpr uint16_t opcode_jg = 0b001011;
constexpr uint16_t opcode_jz = 0b001100;

constexpr uint16_t opcode_call = 0b001101;
constexpr uint16_t opcode_ret = 0b001110;
constexpr uint16_t opcode_end_sim = 0b001111;

constexpr uint16_t opcode_push = 0b010000;
constexpr uint16_t opcode_pop = 0b010001;


struct registers
{
	uint16_t clock;

	uint16_t R0, R1, R2, R3, R4, R5, R6, R7;
	uint16_t FLAGS;
	uint16_t IP;
};
struct fw
{
	uint16_t fetch_window_buff[4] = {};
	//uint16_t IP = 0;
	// normal o sa fie FWP = 0xfff0 identic cu IP
	// pana implementam salturile :
	uint16_t FWP = 0; //FETCH WINDOW POINTER
};
struct instruction
{
	uint16_t operation;

	uint16_t src1;
	uint16_t src1_value;
	//daca src1/dest este adresa, atunci e nevoie si de LOAD si de STORE (unde e cazul)
	bool is_src1_address = false;
	bool src1_needs_store = false;
	bool src1_needs_load = false;

	uint16_t src2;
	uint16_t src2_value;
	bool is_src2_address = false;
	bool src2_needs_load = false;
};
struct store_unit
{
	uint16_t store_address;
	uint16_t value;
};


uint16_t load_to_memory(uint16_t* mem, const std::string& path);
