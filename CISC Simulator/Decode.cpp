#include "Decode.h"

Decode::Decode(MPI_Comm comm)
{
	this->comm = comm;
}
void Decode::reset_instr()
{
	instr.operation = 0;

	instr.src1 = 0;
	instr.src1_value = 0;
	instr.is_src1_address = false;
	instr.src1_needs_store = false;
	instr.src1_needs_load = false;

	instr.src2 = 0;
	instr.src2_value = 0;
	instr.is_src2_address = false;
	instr.src2_needs_load = false;
}
void Decode::display_instruction(instruction instr)
{
	string operation;
	string src1;
	string src2;
	switch (instr.operation)
	{
	case opcode_add:
		operation = "ADD";
		break;

	case opcode_sub:
		operation = "SUB";
		break;

	case opcode_mov:
		operation = "MOV";

		break;

	case opcode_mul:
		operation = "MUL";
		break;

	case opcode_div:
		operation = "DIV";
		break;

	case opcode_cmp:
		operation = "CMP";
		break;

	case opcode_jmp:
		operation = "JMP";
		break;

	case opcode_je:
		operation = "JE";
		break;

	case opcode_jl:
		operation = "JL";
		break;

	case opcode_jg:
		operation = "JG";
		break;

	case opcode_jz:
		operation = "JZ";
		break;

	case opcode_call:
		operation = "CALL";
		break;

	case opcode_ret:
		operation = "RET";
		break;

	case opcode_end_sim:
		operation = "END_SIM";
		break;

	case opcode_push:
		operation = "PUSH";
		break;

	case opcode_pop:
		operation = "POP";
		break;


	}
	switch (instr.src1)
	{
	case enc_null:

		src1 = "NULL";

		break;

	case enc_imm:
		src1 = "IMM";
		break;

	case enc_address:
		src1 = "ADDR";
		break;

	case enc_sp_reg:
		src1 = "SP";
		break;

	case enc_stack_base:
		src1 = "STACK_BASE";
		break;

	case enc_stack_size:
		src1 = "STACK_SZ";

		break;

	case enc_r0:
		src1 = "R0";
		break;

	case enc_r1:
		src1 = "R1";
		break;

	case enc_r2:
		src1 = "R2";
		break;

	case enc_r3:
		src1 = "R3";
		break;

	case enc_r4:
		src1 = "R4";
		break;

	case enc_r5:
		src1 = "R5";
		break;

	case enc_r6:
		src1 = "R6";
		break;

	case enc_r7:
		src1 = "R7";
		break;

	case enc_addr_r0:
		src1 = "ADDR_R0";
		break;

	case enc_addr_r1:
		src1 = "ADDR_R1";
		break;

	case enc_addr_r2:
		src1 = "ADDR_R2";
		break;

	case enc_addr_r3:
		src1 = "ADDR_R3";
		break;

	case enc_addr_r4:
		src1 = "ADDR_R4";
		break;

	case enc_addr_r5:
		src1 = "ADDR_R5";
		break;

	case enc_addr_r6:
		src1 = "ADDR_R6";
		break;

	case enc_addr_r7:
		src1 = "ADDR_R7";
		break;
	}
	switch (instr.src2)
	{
	case enc_null:

		src2 = "NULL";

		break;

	case enc_imm:
		src2 = "IMM";
		break;

	case enc_address:
		src2 = "ADDR";
		break;

	case enc_sp_reg:
		src2 = "SP";
		break;

	case enc_stack_base:
		src2 = "STACK_BASE";
		break;

	case enc_stack_size:
		src2 = "STACK_SZ";

		break;

	case enc_r0:
		src2 = "R0";
		break;

	case enc_r1:
		src2 = "R1";
		break;

	case enc_r2:
		src2 = "R2";
		break;

	case enc_r3:
		src2 = "R3";
		break;

	case enc_r4:
		src2 = "R4";
		break;

	case enc_r5:
		src2 = "R5";
		break;

	case enc_r6:
		src2 = "R6";
		break;

	case enc_r7:
		src2 = "R7";
		break;

	case enc_addr_r0:
		src2 = "ADDR_R0";
		break;

	case enc_addr_r1:
		src2 = "ADDR_R1";
		break;

	case enc_addr_r2:
		src2 = "ADDR_R2";
		break;

	case enc_addr_r3:
		src2 = "ADDR_R3";
		break;

	case enc_addr_r4:
		src2 = "ADDR_R4";
		break;

	case enc_addr_r5:
		src2 = "ADDR_R5";
		break;

	case enc_addr_r6:
		src2 = "ADDR_R6";
		break;

	case enc_addr_r7:
		src2 = "ADDR_R7";
		break;
	}
	cout << "[DE] INSTRUCTION DECODED: " << operation << " " << src1 << " " << src2 << endl;
}
void Decode::load_fetched_words(uint16_t *fw)
{
	for (int i = 0; i < 4; i++)
	{
		//cout << "[DE] PUSHING fw[" << i << "] = " << hex << fw[i] << endl;
		fetch_queue.push(fw[i]);
	}
}
void Decode::instruction_decode()
{
	uint16_t word = 0;
	uint16_t auxxx=0;
	bool is_header = true;
	bool param1_occupied = false;
	// numarul de cuvinte posibile destinate instructiunii (1-3)
	uint16_t num_needed_words = 3;

	reset_instr();
	
	while(num_needed_words)
	{
		//cout << "num_needed_words = " << dec << num_needed_words << endl;
		//cout << "[DE] f_queue.front: "<<hex<< fetch_queue.front() << endl;
		word = fetch_queue.front();
		fetch_queue.pop();

		//header
		if (is_header == true)
		{
			is_header = false;

			//opcode
			
			instr.operation = (word >> 10);

			/*
			switch (word >> 10)
			{
			case opcode_add:
				instr.operation = opcode_add;
				break;

			case opcode_sub:
				instr.operation = opcode_sub;
				break;

			case opcode_mov:
				instr.operation = "MOV";
				
				break;

			case opcode_mul:
				instr.operation = "MUL";
				break;

			case opcode_div:
				instr.operation = "DIV";
				break;

			case opcode_cmp:
				instr.operation = "CMP";
				break;

			case opcode_jmp:
				instr.operation = "JMP";
				break;

			case opcode_je:
				instr.operation = "JE";
				break;

			case opcode_jl:
				instr.operation = "JL";
				break;

			case opcode_jg:
				instr.operation = "JG";
				break;

			case opcode_jz:
				instr.operation = "JZ";
				break;

			case opcode_call:
				instr.operation = "CALL";
				break;

			case opcode_ret:
				instr.operation = "RET";
				break;

			case opcode_end_sim:
				instr.operation = "END_SIM";
				break;

			case opcode_push:
				instr.operation = "PUSH";
				break;

			case opcode_pop:
				instr.operation = "POP";
				break;


			}
			*/
			//src1
			switch ((word >> 5) & src_mask)
			{
			case enc_null:
				// in cazul in care este ilegal, EXCEPTIE WRONG ENCODING
				// acum facem logica teoretica
				instr.src1 = enc_null;
				instr.src1_value = 0;
				num_needed_words--;				
				param1_occupied = true;

				break;

			case enc_imm:
				instr.src1 = enc_imm;
				break;

			case enc_address:
				instr.src1 = enc_address;
				instr.src1_needs_load = true;
				instr.src1_needs_store = true;
				break;

			case enc_sp_reg:
				//????
				instr.src1 = enc_sp_reg;
				instr.src1_needs_store = true;
				break;

			case enc_stack_base:
				//????
				instr.src1 = enc_stack_base;
				instr.src1_needs_store = true;
				break;

			case enc_stack_size:
				//????
				instr.src1 = enc_stack_size;
				instr.src1_needs_store = true;

				break;

			case enc_r0:
				instr.src1 = enc_r0;
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r1:
				instr.src1 = enc_r1;
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r2:
				instr.src1 = enc_r2;
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r3:
				instr.src1 = enc_r3;
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r4:
				instr.src1 = enc_r4;
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r5:
				instr.src1 = enc_r5;
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r6:
				instr.src1 = enc_r6;
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r7:
				instr.src1 = enc_r7;
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_addr_r0:
				instr.src1 = enc_addr_r0;
				num_needed_words--;
				instr.src1_needs_load = true;
				instr.src1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r1:
				instr.src1 = enc_addr_r1;
				num_needed_words--;
				instr.src1_needs_load = true;
				instr.src1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r2:
				instr.src1 = enc_addr_r2;
				num_needed_words--;
				instr.src1_needs_load = true;
				instr.src1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r3:
				instr.src1 = enc_addr_r3;
				num_needed_words--;
				instr.src1_needs_load = true;
				instr.src1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r4:
				instr.src1 = enc_addr_r4;
				num_needed_words--;
				instr.src1_needs_load = true;
				instr.src1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r5:
				instr.src1 = enc_addr_r5;
				num_needed_words--;
				instr.src1_needs_load = true;
				instr.src1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r6:
				instr.src1 = enc_addr_r6;
				num_needed_words--;
				instr.src1_needs_load = true;
				instr.src1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r7:
				instr.src1 = enc_addr_r7;
				num_needed_words--;
				instr.src1_needs_load = true;
				instr.src1_needs_store = true;
				param1_occupied = true;
				break;
			}
			//////////////////////////////////////////////////////////////////
			//src2
			switch (word & src_mask)
			{
			case enc_null:
				// in cazul in care este ilegal, EXCEPTIE WRONG ENCODING
				// acum facem logica teoretica
				instr.src2 = enc_null;
				instr.src2_value = 0;
				num_needed_words--;
				break;

			case enc_imm:
				instr.src2 = enc_imm;
				break;

			case enc_address:
				instr.src2 = enc_address;
				instr.src2_needs_load = true;
				break;

				//////////nu vom avea nevoie de urmatoarele 3, sa ramana in posteritate :))
			case enc_sp_reg:
				//????
				instr.src2 = enc_sp_reg;
				break;

			case enc_stack_base:
				//????
				instr.src2 = enc_stack_base;
				break;

			case enc_stack_size:
				//????
				instr.src2 = enc_stack_size;

				break;

			case enc_r0:
				instr.src2 = enc_r0;
				num_needed_words--;
				break;

			case enc_r1:
				instr.src2 = enc_r1;
				num_needed_words--;
				break;

			case enc_r2:
				instr.src2 = enc_r2;
				num_needed_words--;
				break;

			case enc_r3:
				instr.src2 = enc_r3;
				num_needed_words--;
				break;

			case enc_r4:
				instr.src2 = enc_r4;
				num_needed_words--;
				break;

			case enc_r5:
				instr.src2 = enc_r5;
				num_needed_words--;
				break;

			case enc_r6:
				instr.src2 = enc_r6;
				num_needed_words--;
				break;

			case enc_r7:
				instr.src2 = enc_r7;
				num_needed_words--;
				break;

			case enc_addr_r0:
				instr.src2 = enc_addr_r0;
				num_needed_words--;
				instr.src2_needs_load = true;
				break;

			case enc_addr_r1:
				instr.src2 = enc_addr_r1;
				num_needed_words--;
				instr.src2_needs_load = true;
				break;

			case enc_addr_r2:
				instr.src2 = enc_addr_r2;
				num_needed_words--;
				instr.src2_needs_load = true;
				break;

			case enc_addr_r3:
				instr.src2 = enc_addr_r3;
				num_needed_words--;
				instr.src2_needs_load = true;
				break;

			case enc_addr_r4:
				instr.src2 = enc_addr_r4;
				num_needed_words--;
				instr.src2_needs_load = true;
				break;

			case enc_addr_r5:
				instr.src2 = enc_addr_r5;
				num_needed_words--;
				instr.src2_needs_load = true;
				break;

			case enc_addr_r6:
				instr.src2 = enc_addr_r6;
				num_needed_words--;
				instr.src2_needs_load = true;
				break;

			case enc_addr_r7:
				instr.src2 = enc_addr_r7;
				num_needed_words--;
				instr.src2_needs_load = true;
				break;
			}


		}
		//op_params (1-2)
		else
		{
			if (num_needed_words == 2)
			{
				instr.src1_value = word;
				param1_occupied = true;
			}
			else if (num_needed_words == 1)
			{
				if (param1_occupied == false)
				{
					instr.src1_value = word;
				}
				else
				{
					instr.src2_value = word;
				}
			}
		}

		num_needed_words--;

	}
}
void Decode::run()
{
	uint16_t fetch_window_buff[4] = {};
	uint16_t fetch_window_dummy[4] = {};

	MPI_Status status;
	MPI_Request req[4] = {MPI_REQUEST_NULL,MPI_REQUEST_NULL, MPI_REQUEST_NULL, MPI_REQUEST_NULL };
	int idx_req = 0; // Pozitia req care s-a terminat 
	bool is_running = true;
	bool is_stopping = false;

	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_START, comm, &req[0]);
	// Load Fetch
	MPI_Irecv(fetch_window_buff, 4, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE_OK, MPI_COMM_WORLD, &req[1]);
	MPI_Irecv(fetch_window_dummy, 4, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE_DUMMY, MPI_COMM_WORLD, &req[2]);

	// Pentru finalizare
	MPI_Irecv(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_STOP, MPI_COMM_WORLD, &req[3]);// FE

	while (is_running)
	{

		MPI_Waitany(4, req, &idx_req, &status);

		if (status.MPI_TAG == TAG_STOP)
		{
			
			MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_STOP, comm);// ca un ack
			MPI_Send(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_STOP, MPI_COMM_WORLD);// ca un ack
			MPI_Send(NULL, 0, MPI_UINT16_T, EXEC_PROC, TAG_STOP, MPI_COMM_WORLD);

			for (int i = 0; i < 4; i++)
			{
				if (req[i] != MPI_REQUEST_NULL)
				{
					MPI_Cancel(&req[i]);
					MPI_Wait(&req[i], &status);
				}
			}
			cout << "[DE] DE STOPPED!" << endl;
			is_running = false;
		}
		else
		{
			switch (status.MPI_TAG)
			{
			case TAG_START:
				//cout << "[DE] Am primit activare de la CPU" << endl;
				// nu cred ca e necesar sa refacem cererea de mpi_start
				break;

				// am primit de la Fetch FW
			case TAG_FE_DE_OK:
				//cout << "[DE] Am primit FW-ul de la Fetch" << endl;

				// Trimitem confirmare ca am primit FW-ul
				MPI_Send(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_DE_ACK_FE, MPI_COMM_WORLD);
				//cout << "[DE] Am trimis confirmare lui Fetch ca am primit fw-ul si ca poate reincepe" << endl;

				// load la fw
				load_fetched_words(fetch_window_buff);

				// Decodam
				instruction_decode();
				if (is_stopping == false)
				{
					display_instruction(instr);
				}
				if (instr.operation == opcode_end_sim)
				{
					is_stopping = true;
				}
				



				// Trimitem lui EXEC instr decodata
				MPI_Send(&instr, sizeof(instr), MPI_BYTE, EXEC_PROC, TAG_DE_EXEC, MPI_COMM_WORLD);
				//cout << "[DE] Am trimis instructiunea decodificata la EXECUTE" << endl;

				// (1)
								// ce e mai jos poate fi coborat la -> (1)

				// aici e nevoie de stall, blocarea lui FE/FE & DE. Are loc la salturi
				// deoarece n-avem habar care e IP-ul de care va avea nevoie Fetch pentru FW
				// daca stim care e valoarea sursei (src1) i-l vom trimite lui Decode
				//		aceasta situatie are loc cand src1 = imm
				if (
					instr.operation == opcode_jmp ||
					instr.operation == opcode_je ||
					instr.operation == opcode_jl ||
					instr.operation == opcode_jz ||
					instr.operation == opcode_jg)
				{
					// daca e imm
					if (instr.src1 == enc_imm)
					{
						// trimitem lui fetch sa se blocheze (faza cu dummy)
						cout << "[DE] AVEM UN SALT CU UN IMMEDIATE = " << instr.src1_value << ". IL TRIMITEM LUI FETCH SA FACA FE DE UNDE TREBUIE DE ACUM" << endl;
						MPI_Send(&instr.src1_value, 1, MPI_UINT16_T, FETCH_PROC, TAG_DE_FW_REFUSE, MPI_COMM_WORLD);
					
					}
					// daca e adresa/registru?. Hai sa cerem de la CPU registrii sa fie totul ok
					else if (instr.src1_needs_load == true || instr.src1 == enc_r0 || instr.src1 == enc_r1 || instr.src1 == enc_r2 || instr.src1 == enc_r3 || instr.src1 == enc_r4 || instr.src1 == enc_r5 || instr.src1 == enc_r6 || instr.src1 == enc_r7)
					{
						// ne blocam/asteptam pana cand ne trimite EXEC noul IP calculat
						//MPI_Recv(...);

						// trimitem lui fetch sa se blocheze
						//MPI_Send(&instr.param1_value, 1, MPI_UINT16_T, FETCH_PROC, TAG_DE_FW_REFUSE, MPI_COMM_WORLD);
					}
				}
				// daca e instructiune neormala
				else
				{
					// trimitem lui Fetch ca ne poate aduce urmatorul FW
					MPI_Send(&instr.src1_value, 1, MPI_UINT16_T, FETCH_PROC, TAG_DE_FW_ACCEPT, MPI_COMM_WORLD);
					//cout << "[DE] I-am trimis lui FETCH ca accept primirea FW" << endl;
				}

				// Trimitem lui CPU confirmare ca am terminat
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_DE_CYCLE, comm);

				MPI_Irecv(fetch_window_buff, 4, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE_OK, MPI_COMM_WORLD, &req[idx_req]);
				break;


				// vedem daca o sa mai avem nevoie de dummy. putem schimba metodologia de stall a lui fetch?
			case TAG_FE_DE_DUMMY:

				//cout << "[DE] Am primit FW-ul DUMMY de la Fetch" << endl;

				// Trimitem confirmare ca am primit FW-ul
				MPI_Send(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_DE_ACK_FE, MPI_COMM_WORLD);
				//cout << "[DE] Am trimis confirmare lui Fetch" << endl;

				// TBD : Decodam
				instruction_decode();
				if (is_stopping == false)
				{
					display_instruction(instr);
				}
				if (instr.operation == opcode_end_sim)
				{
					is_stopping = true;
				}

				// Trimitem lui EXEC instr decodata
				MPI_Send(NULL, 0, MPI_UINT16_T, EXEC_PROC, TAG_DE_EXEC, MPI_COMM_WORLD);
				//cout << "[DE] Am trimis instructiunea decodificata la EXECUTE" << endl;

				// (1)
								// ce e mai jos poate fi coborat la -> (1)

				// aici e nevoie de stall, blocarea lui FE/FE & DE. Are loc la salturi
				// deoarece n-avem habar care e IP-ul de care va avea nevoie Fetch pentru FW
				// daca stim care e valoarea sursei (src1) i-l vom trimite lui Decode
				//		aceasta situatie are loc cand src1 = imm
				if (
					instr.operation == opcode_jmp ||
					instr.operation == opcode_je ||
					instr.operation == opcode_jl ||
					instr.operation == opcode_jz ||
					instr.operation == opcode_jg)
				{
					// daca e imm
					if (instr.src1 == enc_imm)
					{
						// trimitem lui fetch sa se blocheze (faza cu dummy)
						//MPI_Send(&instr.param1_value, 1, MPI_UINT16_T, FETCH_PROC, TAG_DE_FW_REFUSE, MPI_COMM_WORLD);
					}
					// daca e adresa/registru?. Hai sa cerem de la CPU registrii sa fie totul ok
					else if (instr.src1_needs_load == true || instr.src1 == enc_r0 || instr.src1 == enc_r1 || instr.src1 == enc_r2 || instr.src1 == enc_r3 || instr.src1 == enc_r4 || instr.src1 == enc_r5 || instr.src1 == enc_r6 || instr.src1 == enc_r7)
					{
						// ne blocam/asteptam pana cand ne trimite EXEC noul IP calculat
						//MPI_Recv(...);

						// trimitem lui fetch sa se blocheze
						//MPI_Send(&instr.param1_value, 1, MPI_UINT16_T, FETCH_PROC, TAG_DE_FW_REFUSE, MPI_COMM_WORLD);
					}
				}
				// daca e instructiune neormala
				else
				{
					// trimitem lui Fetch ca ne poate aduce urmatorul FW
					MPI_Send(&instr.src1_value, 1, MPI_UINT16_T, FETCH_PROC, TAG_DE_FW_ACCEPT, MPI_COMM_WORLD);
					//cout << "[DE] I-am trimis lui FETCH ca accept primirea FW" << endl;
				}

				MPI_Irecv(fetch_window_dummy, 4, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE_DUMMY, MPI_COMM_WORLD, &req[idx_req]);

				// Trimitem lui CPU confirmare ca am terminat
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_DE_CYCLE, comm);

				break;

			}
		}

	}
}