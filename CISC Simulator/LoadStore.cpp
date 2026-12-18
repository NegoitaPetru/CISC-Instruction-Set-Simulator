#include "LoadStore.h"

LoadStore::LoadStore(MPI_Comm comm)
{
	this->comm = comm;

}
void LoadStore::run()
{
	MPI_Status status;
	fw fw_block;
	//uint16_t fetch_window_buf[4] = {};
	MPI_Request req[5] = { MPI_REQUEST_NULL,MPI_REQUEST_NULL, MPI_REQUEST_NULL, MPI_REQUEST_NULL , MPI_REQUEST_NULL};
	int idx_req = 0; // Pozitia req care s-a terminat 

	bool is_running = true;
	int stop_recv = 1;
	uint16_t mem_location = 0;
	uint16_t req_address = 0;
	store_unit su;

	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_START, comm, &req[0]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, MPI_ANY_SOURCE, TAG_STOP, MPI_COMM_WORLD, &req[1]);

	// Load Fetch
	MPI_Irecv(&fw_block, sizeof(fw_block), MPI_BYTE, FETCH_PROC, TAG_FE_REQ_FW, MPI_COMM_WORLD, &req[2]);

	// Load Exec
	MPI_Irecv(&req_address, 1, MPI_UINT16_T, EXEC_PROC, TAG_EXEC_REQ_MEM, MPI_COMM_WORLD, &req[3]);

	// Store EXEC
	MPI_Irecv(&su, sizeof(su), MPI_BYTE, EXEC_PROC, TAG_EXEC_MEM_STORE, MPI_COMM_WORLD, &req[4]);



	while (is_running)
	{
		MPI_Waitany(5, req, &idx_req, &status);
		
		if (status.MPI_TAG == TAG_STOP)
		{
			if (stop_recv)
			{
				MPI_Irecv(NULL, 0, MPI_UINT16_T, MPI_ANY_SOURCE, TAG_STOP, MPI_COMM_WORLD, &req[idx_req]);
				stop_recv--;
			}
			else
			{
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_STOP, comm);

				for (int i = 0; i < 5; i++)
				{
					if (req[i] != MPI_REQUEST_NULL)
					{
						MPI_Cancel(&req[i]);
						MPI_Wait(&req[i], &status);
					}
				}
				is_running = false;
				//cout << "[LS] LS STOPPED!" << endl;
			}
		}
		else
		{
			switch (status.MPI_TAG)
			{
			case TAG_START:
				//cout << "[LS] Am primit activare de la CPU" << endl;
				// nu cred ca e necesar sa refacem cererea de mpi_start
				break;
			
			// LOAD for Fetch
			case TAG_FE_REQ_FW: // Primim o cerere de FW de la Fetch
				//cout << "[LS] Am primit cerere de la FE pentru Fetch Window!" << endl;
				// Trimitem lui CPU o cerere pentru a primi un FW de la MEMORY relativ la IP
				MPI_Send(&fw_block, sizeof(fw_block), MPI_BYTE, CPU_PROC, TAG_LS_REQ_FW, comm);
				
				// Asteptam sa primim de la CPU FW-ul cerut din MEMORY
				MPI_Recv(&fw_block, sizeof(fw_block), MPI_BYTE, CPU_PROC, TAG_MEM_FW, comm, &status);
				//cout << "[LS] Am primit FW-ul!" << endl;

				// Trimitem lui Fetch FW-ul
				//cout << "[LS] Am trimis FW-ul!" << endl;
				MPI_Send(&fw_block, sizeof(fw_block), MPI_BYTE, FETCH_PROC, TAG_LS_FW, MPI_COMM_WORLD);

				// Refacem recv neblocant
				MPI_Irecv(&fw_block, sizeof(fw_block), MPI_BYTE, FETCH_PROC, TAG_FE_REQ_FW, MPI_COMM_WORLD, &req[idx_req]);

				// Trimitem lui CPU confirmare ca am terminat
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_LS_CYCLE, comm);
				break;

			// LOAD for EXEC
			case TAG_EXEC_REQ_MEM:
				//cout << "[LS] Am primit cerere de la EXEC pentru o locatie din memorie (TBD: ADAUGA IP)!" << endl;
				
				// Trimitem lui CPU o cerere pentru a primi o valoare din memorie de la o adresa specificata in instructiune
				MPI_Send(&req_address, 1, MPI_UINT16_T, CPU_PROC, TAG_LS_REQ_MEM, comm);

				// Asteptam sa primim de la CPU mem[addr] din MEMORY
				//cout << "[LS!!] Asteptam sa primim de la CPU mem[addr] din MEMORY" << endl;
				MPI_Recv(&mem_location, 1, MPI_UINT16_T, CPU_PROC, TAG_MEM_MEM, comm, &status);

				// Trimitem lui EXEC mem[addr]
				MPI_Send(&mem_location, 1, MPI_UINT16_T, EXEC_PROC, TAG_LS_MEM, MPI_COMM_WORLD);

				//Refacem recv neblocant
				MPI_Irecv(&req_address, 1, MPI_UINT16_T, EXEC_PROC, TAG_EXEC_REQ_MEM, MPI_COMM_WORLD, &req[idx_req]);

				// Trimitem lui CPU confirmare ca am terminat
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_LS_CYCLE, comm);
				break;

			// STORE for EXEC
			case TAG_EXEC_MEM_STORE:
				//cout << "[LS] Am primit cerere de la EXEC pentru a actualiza o locatie din memorie!" << endl;

				// Trimitem lui CPU valoarea si adresa la care trebuie actualizata MEMORY
				MPI_Send(&su, sizeof(su), MPI_BYTE, CPU_PROC, TAG_LS_STORE, comm);

				// Daca vrem confirmare ca s-a actualizat cu succes locatia de memorie folosim
				// TAG_MEM_STORE_OK si TAG_MEM_STORE_FAILED prin doua irecv cu un waitany care
				// in caz negativ anunta CPU de fail si trimite un flag numit ceva gen TAG_LS_STOP...
				
				//Refacem recv neblocant
				MPI_Irecv(&su, sizeof(su), MPI_BYTE, EXEC_PROC, TAG_EXEC_MEM_STORE, MPI_COMM_WORLD, &req[idx_req]);

				// Trimitem lui CPU confirmare ca am terminat
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_LS_CYCLE, comm);
				break;
			default:
				break;
			}

		}
	
	}
}