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
	MPI_Request req[4] = {};
	int idx_req = 0; // Pozitia req care s-a terminat 

	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_START, comm, &req[0]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_STOP, comm, &req[1]);

	// Load Exec
	MPI_Irecv(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_LS_MEM, MPI_COMM_WORLD, &req[2]);

	// Decode cu instr
	MPI_Irecv(NULL, 0, MPI_UINT16_T, DECODE_PROC, TAG_DE_EXEC, MPI_COMM_WORLD, &req[3]);

	// Store EXEC daca vom dori un ack
	//MPI_Irecv(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_blbalba, MPI_COMM_WORLD, &req[4]);

	int i = 0;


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
				//cout << "[EXEC] Am primit activare de la CPU" << endl;
				// nu cred ca e necesar sa refacem cererea de mpi_start
				break;
			
			// Primim de la Decode instructiunea
			case TAG_DE_EXEC:
				
				cout << "[EXEC] Am primit instructiunea decodificata de la Decode!" << endl;


				// Luam de la cpu registrii
				get_cpu_regs();

				if(1 == 0) // daca instructiunea are nevoie de LOAD pentru src1
				{
					MPI_Send(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_EXEC_REQ_MEM, MPI_COMM_WORLD);

					//Asteptam sa primim locatia din memorie
					MPI_Recv(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_LS_MEM, MPI_COMM_WORLD, &status);
					cout << "[EXEC] Am primit valoarea de la adresa X din memorie care este: Y" << endl;
				}
				if (1 == 0) // daca instructiunea are nevoie de LOAD pentru src2
				{
					MPI_Send(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_EXEC_REQ_MEM, MPI_COMM_WORLD);

					//Asteptam sa primim locatia din memorie
					MPI_Recv(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_LS_MEM, MPI_COMM_WORLD, &status);
					cout << "[EXEC] Am primit valoarea de la adresa X din memorie care este: Y" << endl;
				}

				// TBD : executam instr
				if (1 == 0) // daca instructiunea este END_SIM
				{
					MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_EXEC_STOP, comm);
				}
				// PENTRU VREM CA EXEC SA AIBA CONTROL ASUPRA IP. MOMENTAN LOGICA PENTRU JUMP-URI NU E FACUTA
				// SIMPLIFICAM ACTUALIZAREA IP (MOMENTAN) PRIN:
				regs.IP += 2;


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
				

				
				MPI_Irecv(NULL, 0, MPI_UINT16_T, DECODE_PROC, TAG_DE_EXEC, MPI_COMM_WORLD, &req[idx_req]);

				// Trimitem lui CPU confirmare ca am terminat + registrii
				send_regs_to_cpu();

				break;
			}

		}
	}
}