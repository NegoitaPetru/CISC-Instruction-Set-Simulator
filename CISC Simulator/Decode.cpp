#include "Decode.h"

Decode::Decode(MPI_Comm comm)
{
	this->comm = comm;
}
void Decode::display_instruction()
{
	cout << "[DE] INSTRUCTION DECODED: " << instr.operation << " " << instr.param1 << " " << instr.param2 << endl;
}
void Decode::load_fetched_words(uint16_t *fw)
{
	for (int i = 0; i < 4; i++)
	{
		cout << "[DE] PUSHING fw[" << i << "] = " << hex << fw[i] << endl;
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

	
	while(num_needed_words)
	{
		cout << "num_needed_words = " << dec << num_needed_words << endl;
		cout << "[DE] f_queue.front: "<<hex<< fetch_queue.front() << endl;
		word = fetch_queue.front();
		fetch_queue.pop();

		//header
		if (is_header == true)
		{
			is_header = false;

			//opcode
			switch (word >> 10)
			{
			case opcode_add:
				instr.operation = "ADD";
				break;

			case opcode_sub:
				instr.operation = "SUB";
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
			//src1
			switch ((word >> 5) & src_mask)
			{
			case enc_null:
				// in cazul in care este ilegal, EXCEPTIE WRONG ENCODING
				// acum facem logica teoretica
				instr.param1 = "NULL";
				num_needed_words--;				
				param1_occupied = true;

				break;

			case enc_imm:
				instr.param1 = "IMM";
				break;

			case enc_address:
				instr.param1 = "ADDR";
				instr.param1_needs_load = true;
				instr.param1_needs_store = true;
				break;

			case enc_sp_reg:
				//????
				instr.param1 = "SP_REG";
				instr.param1_needs_store = true;
				break;

			case enc_stack_base:
				//????
				instr.param1 = "STACK_BASE";
				instr.param1_needs_store = true;
				break;

			case enc_stack_size:
				//????
				instr.param1 = "STACK_SZ";
				instr.param1_needs_store = true;

				break;

			case enc_r0:
				instr.param1 = "R0";
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r1:
				instr.param1 = "R1";
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r2:
				instr.param1 = "R2";
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r3:
				instr.param1 = "R3";
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r4:
				instr.param1 = "R4";
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r5:
				instr.param1 = "R5";
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r6:
				instr.param1 = "R6";
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_r7:
				instr.param1 = "R7";
				num_needed_words--;
				param1_occupied = true;
				break;

			case enc_addr_r0:
				instr.param1 = "ADDR_R0";
				num_needed_words--;
				instr.param1_needs_load = true;
				instr.param1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r1:
				instr.param1 = "ADDR_R1";
				num_needed_words--;
				instr.param1_needs_load = true;
				instr.param1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r2:
				instr.param1 = "ADDR_R2";
				num_needed_words--;
				instr.param1_needs_load = true;
				instr.param1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r3:
				instr.param1 = "ADDR_R3";
				num_needed_words--;
				instr.param1_needs_load = true;
				instr.param1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r4:
				instr.param1 = "ADDR_R4";
				num_needed_words--;
				instr.param1_needs_load = true;
				instr.param1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r5:
				instr.param1 = "ADDR_R5";
				num_needed_words--;
				instr.param1_needs_load = true;
				instr.param1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r6:
				instr.param1 = "ADDR_R6";
				num_needed_words--;
				instr.param1_needs_load = true;
				instr.param1_needs_store = true;
				param1_occupied = true;
				break;

			case enc_addr_r7:
				instr.param1 = "ADDR_R7";
				num_needed_words--;
				instr.param1_needs_load = true;
				instr.param1_needs_store = true;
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
				instr.param2 = "NULL";
				num_needed_words--;
				break;

			case enc_imm:
				instr.param2 = "IMM";
				break;

			case enc_address:
				instr.param2 = "ADDR";
				instr.param2_needs_load = true;
				break;

				//////////nu vom avea nevoie de urmatoarele 3, sa ramana in posteritate :))
			case enc_sp_reg:
				//????
				instr.param2 = "SP_REG";
				break;

			case enc_stack_base:
				//????
				instr.param2 = "STACK_BASE";
				break;

			case enc_stack_size:
				//????
				instr.param2 = "STACK_SZ";

				break;

			case enc_r0:
				instr.param2 = "R0";
				num_needed_words--;
				break;

			case enc_r1:
				instr.param2 = "R1";
				num_needed_words--;
				break;

			case enc_r2:
				instr.param2 = "R2";
				num_needed_words--;
				break;

			case enc_r3:
				instr.param2 = "R3";
				num_needed_words--;
				break;

			case enc_r4:
				instr.param2 = "R4";
				num_needed_words--;
				break;

			case enc_r5:
				instr.param2 = "R5";
				num_needed_words--;
				break;

			case enc_r6:
				instr.param2 = "R6";
				num_needed_words--;
				break;

			case enc_r7:
				instr.param2 = "R7";
				num_needed_words--;
				break;

			case enc_addr_r0:
				instr.param2 = "ADDR_R0";
				num_needed_words--;
				instr.param2_needs_load = true;
				break;

			case enc_addr_r1:
				instr.param2 = "ADDR_R1";
				num_needed_words--;
				instr.param2_needs_load = true;
				break;

			case enc_addr_r2:
				instr.param2 = "ADDR_R2";
				num_needed_words--;
				instr.param2_needs_load = true;
				break;

			case enc_addr_r3:
				instr.param2 = "ADDR_R3";
				num_needed_words--;
				instr.param2_needs_load = true;
				break;

			case enc_addr_r4:
				instr.param2 = "ADDR_R4";
				num_needed_words--;
				instr.param2_needs_load = true;
				break;

			case enc_addr_r5:
				instr.param2 = "ADDR_R5";
				num_needed_words--;
				instr.param2_needs_load = true;
				break;

			case enc_addr_r6:
				instr.param2 = "ADDR_R6";
				num_needed_words--;
				instr.param2_needs_load = true;
				break;

			case enc_addr_r7:
				instr.param2 = "ADDR_R7";
				num_needed_words--;
				instr.param2_needs_load = true;
				break;
			}


		}
		//op_params (1-2)
		else
		{
			if (num_needed_words == 2)
			{
				instr.param1_value = word;
				param1_occupied = true;
			}
			else if (num_needed_words == 1)
			{
				if (param1_occupied == false)
				{
					instr.param1_value = word;
				}
				else
				{
					instr.param2_value = word;
				}
			}
		}

		num_needed_words--;

	}
}
void Decode::run()
{
	uint16_t fetch_window_buff[4] = {};

	MPI_Status status;
	MPI_Request req[4] = {};
	int idx_req = 0; // Pozitia req care s-a terminat 

	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_START, comm, &req[0]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_STOP, comm, &req[1]);

	// Load Fetch
	MPI_Irecv(fetch_window_buff, 4, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE_OK, MPI_COMM_WORLD, &req[2]);
	MPI_Irecv(fetch_window_buff, 4, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE_DUMMY, MPI_COMM_WORLD, &req[3]);

	while (true)
	{

		MPI_Waitany(4, req, &idx_req, &status);

		if (status.MPI_TAG == TAG_STOP)
		{
			break;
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
				cout << "[DE] Am primit FW-ul de la Fetch" << endl;

				// Trimitem confirmare ca am primit FW-ul
				MPI_Send(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_DE_ACK_FE, MPI_COMM_WORLD);
				cout << "[DE] Am trimis confirmare lui Fetch ca am primit fw-ul si ca poate reincepe" << endl;

				// load la fw
				load_fetched_words(fetch_window_buff);

				// Decodam
				instruction_decode();
				display_instruction();



				// Trimitem lui EXEC instr decodata
				MPI_Send(NULL, 0, MPI_UINT16_T, EXEC_PROC, TAG_DE_EXEC, MPI_COMM_WORLD);
				cout << "[DE] Am trimis instructiunea decodificata la EXECUTE" << endl;


				// (1)
								// ce e mai jos poate fi coborat la -> (1)

				// aici e nevoie de stall, blocarea lui FE/FE & DE. Are loc la salturi
				// deoarece n-avem habar care e IP-ul de care va avea nevoie Fetch pentru FW
				// daca stim care e valoarea sursei (src1) i-l vom trimite lui Decode
				//		aceasta situatie are loc cand src1 = imm
				if (
					instr.operation == "JMP" ||
					instr.operation == "JE" ||
					instr.operation == "JL" ||
					instr.operation == "JZ" ||
					instr.operation == "JG")
				{
					// daca e imm
					if (instr.param1 == "IMM")
					{
						// trimitem lui fetch sa se blocheze (faza cu dummy)
						//MPI_Send(&instr.param1_value, 1, MPI_UINT16_T, FETCH_PROC, TAG_DE_FW_REFUSE, MPI_COMM_WORLD);
					}
					// daca e adresa/registru?. Hai sa cerem de la CPU registrii sa fie totul ok
					else if (instr.param1_needs_load == true || instr.param1 == "R0" || instr.param1 == "R1" || instr.param1 == "R2" || instr.param1 == "R3" || instr.param1 == "R4" || instr.param1 == "R5" || instr.param1 == "R6" || instr.param1 == "R7")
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
					MPI_Send(&instr.param1_value, 1, MPI_UINT16_T, FETCH_PROC, TAG_DE_FW_ACCEPT, MPI_COMM_WORLD);
					cout << "[DE] I-am trimis lui FETCH ca accept primirea FW" << endl;
				}

				// Trimitem lui CPU confirmare ca am terminat
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_DE_CYCLE, comm);

				MPI_Irecv(fetch_window_buff, 4, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE_OK, MPI_COMM_WORLD, &req[idx_req]);
				break;


				// vedem daca o sa mai avem nevoie de dummy. putem schimba metodologia de stall a lui fetch?
			case TAG_FE_DE_DUMMY:

				cout << "[DE] Am primit FW-ul DUMMY de la Fetch" << endl;

				// Trimitem confirmare ca am primit FW-ul
				MPI_Send(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_DE_ACK_FE, MPI_COMM_WORLD);
				cout << "[DE] Am trimis confirmare lui Fetch" << endl;

				// TBD : Decodam
				instruction_decode();
				display_instruction();

				// Trimitem lui EXEC instr decodata
				MPI_Send(NULL, 0, MPI_UINT16_T, EXEC_PROC, TAG_DE_EXEC, MPI_COMM_WORLD);
				cout << "[DE] Am trimis instructiunea decodificata la EXECUTE" << endl;

				MPI_Irecv(fetch_window_buff, 4, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE_DUMMY, MPI_COMM_WORLD, &req[idx_req]);

				// Trimitem lui CPU confirmare ca am terminat
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_DE_CYCLE, comm);

				break;

			}
		}

	}
}