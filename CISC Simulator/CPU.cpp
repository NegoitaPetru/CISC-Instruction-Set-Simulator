#include "CPU.h"


CPU::CPU()
{
	regs.clock = 0;
	regs.R0 = 0x0000;
	regs.R1 = 0x0000;
	regs.R2 = 0x0000;
	regs.R3 = 0x0000;
	regs.R4 = 0x0000;
	regs.R5 = 0x0000;
	regs.R6 = 0x0000;
	regs.R7 = 0x0000;
	regs.FLAGS = 0x0000;
	regs.IP = 0xfff0;
}

// Pointless for now, might be useful later
void CPU::reset()
{
	regs.clock = 0;
	regs.R0 = 0x0000;
	regs.R1 = 0x0000;
	regs.R2 = 0x0000;
	regs.R3 = 0x0000;
	regs.R4 = 0x0000;
	regs.R5 = 0x0000;
	regs.R6 = 0x0000;
	regs.R7 = 0x0000;
	regs.FLAGS = 0x0000;
	// pana la implementarea jmp-urilor si a STALL-ului, folosim 0x0000 pentru IP
	//regs.IP = 0xfff0;
	regs.IP = 0x0000;

}

void CPU::send_regs_status()
{
	// asteptam sa primim o cerere de la un pas pentru actualizarea registrilor
	// DE FACUT NEBLOCANT ALATURI DE IRECV CU TAG_STOP IN CAZ CA.... cred

	MPI_Status status;

	//MPI_Recv(NULL, 0, MPI_UINT16_T, EXEC_PROC, TAG_EXEC_GET_REGS,steps, &status);
	//getchar();
	registers temp = regs;
	// dupa ce am primit un tag de cerere a regs de la CPU trimitem tot obiectul CPU
	MPI_Send(&temp, sizeof(temp), MPI_BYTE, EXEC_PROC, TAG_CPU_SEND_REGS, steps);
}
void CPU::display_regs()
{
	cout << "CLOCK: " << std::hex << regs.clock << endl;
	cout << "IP: " << std::hex << regs.IP << endl;
	cout << "FLAGS: " << std::hex << regs.FLAGS << endl;
	cout << "R0: " << std::hex << regs.R0 << endl;
	cout << "R1: " << std::hex << regs.R1 << endl;
	cout << "R2: " << std::hex << regs.R2 << endl;
	cout << "R3: " << std::hex << regs.R3 << endl;
	cout << "R4: " << std::hex << regs.R4 << endl;
	cout << "R5: " << std::hex << regs.R5 << endl;
	cout << "R6: " << std::hex << regs.R6 << endl;
	cout << "R7: " << std::hex << regs.R7 << endl;
}
void CPU::run(char *exec)
{

	int nr_steps;
	MPI_Request req[12] = { MPI_REQUEST_NULL,MPI_REQUEST_NULL,MPI_REQUEST_NULL, MPI_REQUEST_NULL, MPI_REQUEST_NULL ,MPI_REQUEST_NULL,MPI_REQUEST_NULL, MPI_REQUEST_NULL, MPI_REQUEST_NULL ,MPI_REQUEST_NULL,MPI_REQUEST_NULL, MPI_REQUEST_NULL};
	int idx_req = 0; // Pozitia req care s-a terminat 
	bool cpu_running = true;
	bool is_stopping = false;
	int stop_recv = 3;
	uint16_t mem_location = 0;
	uint16_t req_address = 0;

	queue <array<uint16_t, 4>> fw_queue; // FE -> LS -> MEM -> LS -> FE 
	array<uint16_t, 4> fw_aux;

	fw fw;
	store_unit su;
	//cout << "CPU Running..." << endl;
	MPI_Comm_spawn(exec, MPI_ARGV_NULL, 4, MPI_INFO_NULL,0, MPI_COMM_SELF, &steps, MPI_ERRCODES_IGNORE);
	
	MPI_Comm_remote_size(steps, &nr_steps);
	//cout << "CPU: am creat " << nr_steps << " pasi" << endl;
	
	//Starting Memory
	MPI_Send(NULL, 0, MPI_UINT16_T, MEMORY_PROC, TAG_START, MPI_COMM_WORLD);

	display_regs();

	// Starting the pipeline
	for (int i = 0; i < nr_steps; i++)
	{
		MPI_Send(NULL, 0, MPI_UINT16_T, i, TAG_START, steps);
	}

	//display_regs();

	// Pentru Load (FE + EXEC)
	MPI_Irecv(&fw, sizeof(fw), MPI_BYTE, LS_PROC, TAG_LS_REQ_FW, steps, &req[0]);
	MPI_Irecv(&req_address, 1, MPI_UINT16_T, LS_PROC, TAG_LS_REQ_MEM, steps, &req[1]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, EXEC_PROC, TAG_EXEC_GET_REGS, steps, &req[2]);

	// Pentru Store 
	MPI_Irecv(&su, sizeof(su), MPI_BYTE, LS_PROC, TAG_LS_STORE, steps, &req[11]);
	// daca o sa vrem confirmare ca s-a facut store folosim si recv de mai jos (MUTI LA BLOCANT IN TAG_LS_REQ_MEM sau nuj sunt obosit te uiti tu)
	//MPI_Irecv(NULL, 0, MPI_UINT16_T, MEMORY_PROC, TAG_MEM_STORE, MPI_COMM_WORLD, &req[3]);
	
	MPI_Irecv(NULL, 0, MPI_UINT16_T, EXEC_PROC, TAG_EXEC_STOP, steps, &req[4]);

	// Pentru actualizare clock
	MPI_Irecv(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_FE_CYCLE, steps, &req[5]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_LS_CYCLE, steps, &req[6]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, DECODE_PROC, TAG_DE_CYCLE, steps, &req[7]);
	MPI_Irecv(&this->regs, sizeof(this->regs), MPI_BYTE, EXEC_PROC, TAG_EXEC_CYCLE, steps, &req[8]);

	// Pentru finalizare 
	MPI_Irecv(NULL, 0, MPI_UINT16_T, MPI_ANY_SOURCE, TAG_STOP, steps, &req[9]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, MPI_ANY_SOURCE, TAG_STOP, MPI_COMM_WORLD, &req[10]);


	// Main loop
	while (cpu_running)
	{

		MPI_Waitany(12, req, &idx_req, &status);


		switch (status.MPI_TAG)
		{
		case TAG_STOP:
			if (stop_recv)
			{
				stop_recv--;
				MPI_Irecv(NULL, 0, MPI_UINT16_T, MPI_ANY_SOURCE, TAG_STOP, steps, &req[idx_req]);
			}
			else
			{
				MPI_Send(NULL, 0, MPI_UINT16_T, MEMORY_PROC, TAG_STOP, MPI_COMM_WORLD);
				//MPI_Recv(NULL, 0, MPI_UINT16_T, MEMORY_PROC, TAG_STOP, MPI_COMM_WORLD,&status);
				for (int i = 0; i < 12; i++)
				{
					if (req[i] != MPI_REQUEST_NULL)
					{
						MPI_Cancel(&req[i]);
						MPI_Wait(&req[i], &status);
					}
				}
				cpu_running = false;
				display_regs();
			}
			break;

		case TAG_LS_REQ_FW:

			//trimitem fw cu FWP
			MPI_Send(&fw, sizeof(fw), MPI_BYTE, MEMORY_PROC, TAG_LS_REQ_FW, MPI_COMM_WORLD);

			// Asteptam sa primim FW-ul
			MPI_Recv(&fw, sizeof(fw), MPI_BYTE, MEMORY_PROC, TAG_MEM_FW, MPI_COMM_WORLD, &status);
			MPI_Send(&fw, sizeof(fw), MPI_BYTE, LS_PROC, TAG_MEM_FW, steps);

			MPI_Irecv(&fw, sizeof(fw), MPI_BYTE, LS_PROC, TAG_LS_REQ_FW, steps, &req[idx_req]);
			break;

		case TAG_LS_REQ_MEM:
			MPI_Send(&req_address, 1, MPI_UINT16_T, MEMORY_PROC, TAG_LS_REQ_MEM, MPI_COMM_WORLD);

			// Asteptam sa primim mem[addr]
			MPI_Recv(&mem_location, 1, MPI_UINT16_T, MEMORY_PROC, TAG_MEM_MEM, MPI_COMM_WORLD, &status);
			MPI_Send(&req_address, 1, MPI_UINT16_T, LS_PROC, TAG_MEM_MEM, steps);

			MPI_Irecv(&req_address, 1, MPI_UINT16_T, LS_PROC, TAG_LS_REQ_MEM, steps, &req[idx_req]);
			break;

		case TAG_EXEC_GET_REGS:
			send_regs_status();
			MPI_Irecv(NULL, 0, MPI_UINT16_T, EXEC_PROC, TAG_EXEC_GET_REGS, steps, &req[idx_req]);
			break;

		case TAG_FE_CYCLE:

			regs.clock += 3;

			//cout << "--------------[CPU] FETCH S-A TERMINAT LA CLOCK: " << regs.clock << "----------------" << endl;
			MPI_Irecv(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_FE_CYCLE, steps, &req[idx_req]);
			break;

		case TAG_LS_CYCLE:

			regs.clock += 15;
			//cout << "--------------[CPU] LS S-A TERMINAT LA CLOCK: " << regs.clock << "----------------" << endl;
			MPI_Irecv(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_LS_CYCLE, steps, &req[idx_req]);
			break;

		case TAG_DE_CYCLE:

			regs.clock += 2;
			//cout << "--------------[CPU] DEOCODE S-A TERMINAT LA CLOCK: " << regs.clock << "----------------" << endl;
			MPI_Irecv(NULL, 0, MPI_UINT16_T, DECODE_PROC, TAG_DE_CYCLE, steps, &req[idx_req]);


			break;

		case TAG_EXEC_CYCLE:

			//cout << "AFTER EXEC:" << endl;
			//display_regs();

			regs.clock += 5;
			//cout << "--------------[CPU] EXECUTE S-A TERMINAT LA CLOCK: " << regs.clock << "----------------" << endl;

			MPI_Irecv(&this->regs, sizeof(this->regs), MPI_BYTE, EXEC_PROC, TAG_EXEC_CYCLE, steps, &req[idx_req]);
			break;

		case TAG_LS_STORE:

			MPI_Send(&su, sizeof(su), MPI_BYTE, MEMORY_PROC, TAG_LS_STORE, MPI_COMM_WORLD);
			MPI_Irecv(&su, sizeof(su), MPI_BYTE, LS_PROC, TAG_LS_STORE, steps, &req[idx_req]);
			break;


		case TAG_EXEC_STOP:
			MPI_Send(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_STOP, steps);
			is_stopping = true;
			break;

			
		default:
			break;
		}
	}
	MPI_Comm_disconnect(&steps);

	// cand se iese din loop (am primit de la toti pasii stop, facem cancel + wait
}