#include "Execute.h"

Execute::Execute(MPI_Comm comm)
{
	this->comm = comm;
}

void Execute::get_cpu_regs()
{
	MPI_Status status;

	// Trimitem cerere catre CPU pentru regs
	MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_EXEC_GET_REGS, comm);

	// Asteptam sa primim copia lui CPU
	MPI_Recv(&this->regs, sizeof(this->regs), MPI_BYTE, CPU_PROC, TAG_CPU_SEND_REGS, comm, &status);

}
void Execute::send_regs_to_cpu()
{
	MPI_Send(&this->regs, sizeof(this->regs), MPI_BYTE, CPU_PROC, TAG_EXEC_CYCLE, comm);
}
void Execute::run()
{
	MPI_Status status;
	MPI_Request req[3] = {MPI_REQUEST_NULL, MPI_REQUEST_NULL, MPI_REQUEST_NULL };
	int idx_req = 0; // Pozitia req care s-a terminat 
	bool is_running = true;
	bool is_stopping = false;

	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_START, comm, &req[0]);

	// Load Exec
	//MPI_Irecv(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_LS_MEM, MPI_COMM_WORLD, &req[1]);

	// Decode cu instr
	MPI_Irecv(&instr, sizeof(instr), MPI_BYTE, DECODE_PROC, TAG_DE_EXEC, MPI_COMM_WORLD, &req[1]);

	// Pentru finalizare
	MPI_Irecv(NULL, 0, MPI_UINT16_T, MPI_ANY_SOURCE, TAG_STOP, MPI_COMM_WORLD, &req[2]); // DECODE


	while (is_running)
	{
		MPI_Waitany(3, req, &idx_req, &status);

		if (is_stopping == true)
		{
			if (status.MPI_TAG == TAG_DE_EXEC)
			{
				MPI_Irecv(&instr, sizeof(instr), MPI_BYTE, DECODE_PROC, TAG_DE_EXEC, MPI_COMM_WORLD, &req[1]);
			}
			else if (status.MPI_TAG == TAG_STOP)
			{
				MPI_Send(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_STOP, MPI_COMM_WORLD);
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_STOP, comm);
				for (int i = 0; i < 3; i++)
				{
					if (req[i] != MPI_REQUEST_NULL)
					{
						MPI_Cancel(&req[i]);
						MPI_Wait(&req[i], &status);
					}
				}
				is_running = false;
				//cout << "[EXEC] EXEC STOPPED!" << endl;
			}
		}
		else if(is_stopping == false)
		{
			switch (status.MPI_TAG)
			{
			case TAG_START:
				//cout << "[EXEC] Am primit activare de la CPU" << endl;
				// nu cred ca e necesar sa refacem cererea de mpi_start
				break;
			
			// Primim de la Decode instructiunea
			case TAG_DE_EXEC:
				
				//cout << "[EXEC] Am primit instructiunea decodificata de la Decode!" << endl;


				// Luam de la cpu registrii
				get_cpu_regs();

				// src1 : null - folosim direct instr.

				// src1 : adresa
				if(instr.src1 == enc_address) // daca instructiunea are nevoie de LOAD pentru src1 (adresa)
				{
					MPI_Send(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_EXEC_REQ_MEM, MPI_COMM_WORLD);

					//Asteptam sa primim locatia din memorie
					MPI_Recv(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_LS_MEM, MPI_COMM_WORLD, &status);
					//cout << "[EXEC] Am primit valoarea de la adresa X din memorie care este: Y" << endl;

					//MPI_Irecv(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_LS_MEM, MPI_COMM_WORLD, &req[idx_req]);

				}
				else // daca primul operand este registru, salvam intr-un pointer adresa registrului
				{

				}

				if (instr.param2_needs_load == true) // daca instructiunea are nevoie de LOAD pentru src2 (adresa)
				{
					MPI_Send(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_EXEC_REQ_MEM, MPI_COMM_WORLD);

					//Asteptam sa primim locatia din memorie
					MPI_Recv(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_LS_MEM, MPI_COMM_WORLD, &status);
					//cout << "[EXEC] Am primit valoarea de la adresa X din memorie care este: Y" << endl;
				}
				else if (instr.param2 >= 0b01000 && instr.param2 <= 0b01111)// daca al doilea operand este registru, salvam intr-un pointer adresa registrului
				{

				}

				uint16_t* src1 = new uint16_t;
				src1 = &regs.R0;

				// TBD : executam instr
				switch (instr.operation)
				{
				case opcode_add:
					//select_src(instr.param1);
					if (instr.src1 == enc_r0)
					{
						src1 += instr.param2_value;
					}
					else if (instr.src1 == enc_r1)
					{

					}
					break;

				case opcode_sub:
					break;

				case opcode_mov:
					if (instr.src1 == enc_r0)
					{
						*src1 = instr.param2_value;
					}
					else if (instr.src1 == enc_r1)
					{
						regs.R1 = instr.param2_value;
					}
					break;

				case opcode_mul:
					break;

				case opcode_div:
					break;

				case opcode_cmp:
					break;

				case opcode_jmp:
					break;

				case opcode_je:
					break;

				case opcode_jl:
					break;

				case opcode_jg:
					break;

				case opcode_jz:
					break;

				case opcode_call:
					break;

				case opcode_ret:
					break;

				case opcode_end_sim:
					MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_EXEC_STOP, comm);
					is_stopping = true;
					break;

				case opcode_push:
					break;

				case opcode_pop:
					break;
				}
				// PENTRU VREM CA EXEC SA AIBA CONTROL ASUPRA IP. MOMENTAN LOGICA PENTRU JUMP-URI NU E FACUTA
				// SIMPLIFICAM ACTUALIZAREA IP (MOMENTAN) PRIN:
				if (
					instr.operation == opcode_jmp ||
					instr.operation == opcode_je ||
					instr.operation == opcode_jl ||
					instr.operation == opcode_jz ||
					instr.operation == opcode_jg)
				{
				}
				else
				{
					regs.IP += 2;
				}


				if (1 == 0) // daca instructiunea face STORE in memorie
				{
					MPI_Send(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_EXEC_MEM_STORE, MPI_COMM_WORLD);

					// Daca vrem confirmare ca s-a actualizat cu succes locatia de memorie folosim
					// TAG_MEM_STORE_OK si TAG_MEM_STORE_FAILED prin doua irecv cu un waitany care
					// in caz negativ anunta CPU de fail si trimite un flag numit ceva gen TAG_LS_STOP...

				}
				
				///////////////////////// DE STERS
				/*if (i == 4)
				{
					MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_EXEC_STOP, comm);
				}
				else i++;*/
				///////////////////////////////////
				

				// Trimitem lui CPU confirmare ca am terminat + registrii
				send_regs_to_cpu();
				MPI_Irecv(&instr, sizeof(instr), MPI_BYTE, DECODE_PROC, TAG_DE_EXEC, MPI_COMM_WORLD, &req[idx_req]);

				break;
			}
		}
	}
}