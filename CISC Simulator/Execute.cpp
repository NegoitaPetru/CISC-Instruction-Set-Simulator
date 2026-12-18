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
	uint16_t* src1_buff = new uint16_t{ 0 };
	uint16_t* src2_buff = new uint16_t{ 0 };
	uint16_t temp_u16_result_buffer = 0;
	uint32_t temp_u32_result_buffer = 0;
	store_unit su;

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
				//src1_buff = nullptr;
				//src2_buff = nullptr;
				
				// Luam de la cpu registrii
				get_cpu_regs();

				temp_u16_result_buffer = 0;
				temp_u32_result_buffer = 0;

				//src1
				if (instr.src1 == enc_null)
				{
					*src1_buff = 0;
				}
				else if (instr.src1 == enc_imm)
				{
					*src1_buff = instr.src1_value;
				}
				else if(instr.src1 == enc_address) // daca instructiunea are nevoie de LOAD pentru src1 (adresa)
				{
					MPI_Send(&instr.src1_value, 1, MPI_UINT16_T, LS_PROC, TAG_EXEC_REQ_MEM, MPI_COMM_WORLD);

					//Asteptam sa primim locatia din memorie
					MPI_Recv(&src1_buff, 1, MPI_UINT16_T, LS_PROC, TAG_LS_MEM, MPI_COMM_WORLD, &status);
					//cout << "[EXEC] Am primit valoarea de la adresa X din memorie care este: Y" << endl;

				}
				else if ((instr.src1 >= enc_addr_r0) && (instr.src1 <= enc_addr_r7))
				{
					switch (instr.src1)
					{
					case enc_addr_r0:
						instr.src1_value = regs.R0;
						break;

					case enc_addr_r1:
						instr.src1_value = regs.R1;
						break;

					case enc_addr_r2:
						instr.src1_value = regs.R2;
						break;

					case enc_addr_r3:
						instr.src1_value = regs.R3;
						break;

					case enc_addr_r4:
						instr.src1_value = regs.R4;
						break;

					case enc_addr_r5:
						instr.src1_value = regs.R5;
						break;

					case enc_addr_r6:
						instr.src1_value = regs.R6;
						break;

					case enc_addr_r7:
						instr.src1_value = regs.R7;
						break;
					}

					MPI_Send(&instr.src1_value, 1, MPI_UINT16_T, LS_PROC, TAG_EXEC_REQ_MEM, MPI_COMM_WORLD);
					MPI_Recv(&src1_buff, 1, MPI_UINT16_T, LS_PROC, TAG_LS_MEM, MPI_COMM_WORLD, &status);
				}
				else if (instr.src1 == enc_sp_reg)
				{

				}
				else if (instr.src1 == enc_stack_base)
				{

				}
				else if (instr.src1 == enc_stack_size)
				{

				}
				else if ((instr.src1 >= enc_r0) && (instr.src1 <= enc_r7))
				{
					switch (instr.src1)
					{
					case enc_r0:
						//cout << &src1_buff << &regs.R0 << endl;
						src1_buff = &regs.R0;
						break;

					case enc_r1:
						src1_buff = &regs.R1;
						break;

					case enc_r2:
						src1_buff = &regs.R2;
						break;

					case enc_r3:
						src1_buff = &regs.R3;
						break;

					case enc_r4:
						src1_buff = &regs.R4;
						break;

					case enc_r5:
						src1_buff = &regs.R5;
						break;

					case enc_r6:
						src1_buff = &regs.R6;
						break;

					case enc_r7:
						src1_buff = &regs.R7;
						break;
					}
				}

				// src2
				if (instr.src2 == enc_null)
				{
					*src2_buff = 0;
				}
				else if (instr.src2 == enc_imm)
				{
					*src2_buff = instr.src2_value;
				}
				else if (instr.src2 == enc_address) 
				{
					MPI_Send(&instr.src2_value, 1, MPI_UINT16_T, LS_PROC, TAG_EXEC_REQ_MEM, MPI_COMM_WORLD);

					//Asteptam sa primim locatia din memorie
					MPI_Recv(&src2_buff, 1, MPI_UINT16_T, LS_PROC, TAG_LS_MEM, MPI_COMM_WORLD, &status);
					//cout << "[EXEC] Am primit valoarea de la adresa X din memorie care este: Y" << endl;

				}
				else if ((instr.src2 >= enc_addr_r0) && (instr.src2 <= enc_addr_r7))
				{
					switch (instr.src2)
					{
					case enc_addr_r0:
						instr.src2_value = regs.R0;
						break;

					case enc_addr_r1:
						instr.src2_value = regs.R1;
						break;

					case enc_addr_r2:
						instr.src2_value = regs.R2;
						break;

					case enc_addr_r3:
						instr.src2_value = regs.R3;
						break;

					case enc_addr_r4:
						instr.src2_value = regs.R4;
						break;

					case enc_addr_r5:
						instr.src2_value = regs.R5;
						break;

					case enc_addr_r6:
						instr.src2_value = regs.R6;
						break;

					case enc_addr_r7:
						instr.src2_value = regs.R7;
						break;
					}

					MPI_Send(&instr.src2_value, 1, MPI_UINT16_T, LS_PROC, TAG_EXEC_REQ_MEM, MPI_COMM_WORLD);
					MPI_Recv(&src2_buff, 1, MPI_UINT16_T, LS_PROC, TAG_LS_MEM, MPI_COMM_WORLD, &status);
				}
				else if (instr.src2 == enc_sp_reg)
				{

				}
				else if (instr.src2 == enc_stack_base)
				{

				}
				else if (instr.src2 == enc_stack_size)
				{

				}
				else if ((instr.src2 >= enc_r0) && (instr.src2 <= enc_r7))
				{
					switch (instr.src2)
					{
					case enc_r0:
						src2_buff = &regs.R0;
						break;

					case enc_r1:
						src2_buff = &regs.R1;
						break;

					case enc_r2:
						src2_buff = &regs.R2;
						break;

					case enc_r3:
						src2_buff = &regs.R3;
						break;

					case enc_r4:
						src2_buff = &regs.R4;
						break;

					case enc_r5:
						src2_buff = &regs.R5;
						break;

					case enc_r6:
						src2_buff = &regs.R6;
						break;

					case enc_r7:
						src2_buff = &regs.R7;
						break;
					}
				}

				// TBD : executam instr
				switch (instr.operation)
				{
				case opcode_add:
					// needs store?
					if (((instr.src1 >= enc_addr_r0) && (instr.src1 <= enc_addr_r7)) || instr.src1 == enc_address)
					{
						temp_u16_result_buffer = *src1_buff + *src2_buff;
						if (temp_u16_result_buffer == 0)
						{
							regs.FLAGS |= FLAG_ZERO;
						}
						else
						{
							regs.FLAGS &= ~FLAG_ZERO;
						}
						//temp_result_buffer il trimitem prin store
					}
					else
					{
						*src1_buff += *src2_buff;
						if (*src1_buff == 0)
						{
							regs.FLAGS |= FLAG_ZERO;
						}
						else
						{
							regs.FLAGS &= ~FLAG_ZERO;
						}
					}
					break;

				case opcode_sub:
					// needs store?
					if (((instr.src1 >= enc_addr_r0) && (instr.src1 <= enc_addr_r7)) || instr.src1 == enc_address)
					{
						if (*src1_buff < *src2_buff)
						{
							temp_u16_result_buffer = 0;
						}
						else
						{
							temp_u16_result_buffer = *src1_buff - *src2_buff;
						}
						if (temp_u16_result_buffer == 0)
						{
							regs.FLAGS |= FLAG_ZERO;
						}
						else
						{
							regs.FLAGS &= ~FLAG_ZERO;
						}
						//temp_result_buffer il trimitem prin store
					}
					else
					{
						if (*src1_buff < *src2_buff)
						{
							*src1_buff = 0;
						}
						else
						{
							*src1_buff -= *src2_buff;
						}
						if (*src1_buff == 0)
						{
							regs.FLAGS |= FLAG_ZERO;
						}
						else
						{
							regs.FLAGS &= ~FLAG_ZERO;
						}
					}
					break;

				case opcode_mov:
					// needs store?
					if (((instr.src1 >= enc_addr_r0) && (instr.src1 <= enc_addr_r7)) || instr.src1 == enc_address)
					{
						temp_u16_result_buffer = *src2_buff;
					}
					else
					{
						*src1_buff = *src2_buff;
					}
					break;

				case opcode_mul:
					temp_u32_result_buffer = uint32_t(*src1_buff) * uint32_t(*src2_buff);
					regs.R0 = uint16_t(temp_u32_result_buffer>>16);
					regs.R1 = uint16_t(temp_u32_result_buffer);

					if (regs.R0 == 0 && regs.R1 == 0)
					{
						regs.FLAGS |= FLAG_ZERO;
					}
					else
					{
						regs.FLAGS &= ~FLAG_ZERO;
					}
					break;

				case opcode_div:
					if (*src2_buff == 0)
					{
						cout << "ERROR DIV BY 0" << endl;
					}
					else
					{
						regs.R0 = *src1_buff / *src2_buff;
						regs.R1 = *src1_buff % *src2_buff;
					}
					if (regs.R0 == 0 && regs.R1 == 0)
					{
						regs.FLAGS |= FLAG_ZERO;
					}
					else
					{
						regs.FLAGS &= ~FLAG_ZERO;
					}
					break;

				case opcode_cmp:
					if (*src1_buff == *src2_buff)
					{
						regs.FLAGS |= FLAG_EQUAL;	
						regs.FLAGS &= ~FLAG_ZERO;
						regs.FLAGS &= ~FLAG_GREATER;
					}
					if ((*src1_buff == *src2_buff) && *src1_buff == 0)
					{
						regs.FLAGS |= FLAG_ZERO;
					}
					if (*src1_buff > *src2_buff)
					{
						regs.FLAGS |= FLAG_GREATER;
						regs.FLAGS &= ~FLAG_ZERO;
						regs.FLAGS &= ~FLAG_EQUAL;

					}
					break;

				case opcode_jmp:
					regs.IP = *src1_buff;

					break;

				case opcode_je:
					if (regs.FLAGS | FLAG_EQUAL)
					{
						regs.IP = *src1_buff;
					}
					else
					{
						regs.IP += 2;
					}
					break;

				case opcode_jl:
					if (!(regs.FLAGS | FLAG_EQUAL) && !(regs.FLAGS | FLAG_GREATER))
					{
						regs.IP = *src1_buff;
					}
					else
					{
						regs.IP += 2;
					}
					break;

				case opcode_jg:
					if (regs.FLAGS | FLAG_GREATER)
					{
						regs.IP = *src1_buff;
					}
					else
					{
						regs.IP += 2;
					}
					break;

				case opcode_jz:
					if (regs.FLAGS | FLAG_ZERO)
					{
						regs.IP = *src1_buff;
					}
					else
					{
						regs.IP += 2;
					}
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
					instr.operation != opcode_jmp &&
					instr.operation != opcode_je &&
					instr.operation != opcode_jl &&
					instr.operation != opcode_jz &&
					instr.operation != opcode_jg)
				{
					regs.IP += 2;
				}


				if (((instr.src1 >= enc_addr_r0) && (instr.src1 <= enc_addr_r7)) || instr.src1 == enc_address ) // daca instructiunea face STORE in memorie
				{
					su.store_address = instr.src1_value;
					su.value = temp_u16_result_buffer;
					cout << "[EX] SE ACTUALIZEAZA MEMORIA LA ADRESA " << hex << instr.src1_value << " CU " << dec << temp_u16_result_buffer << endl;
					MPI_Send(&su, sizeof(su), MPI_BYTE, LS_PROC, TAG_EXEC_MEM_STORE, MPI_COMM_WORLD);

				}

				

				// Trimitem lui CPU confirmare ca am terminat + registrii
				if (is_stopping == false)
				{
					send_regs_to_cpu();
				}
				MPI_Irecv(&instr, sizeof(instr), MPI_BYTE, DECODE_PROC, TAG_DE_EXEC, MPI_COMM_WORLD, &req[idx_req]);

				break;
			}
		}
	}
	//delete src1_buff;
	//delete src2_buff;
}