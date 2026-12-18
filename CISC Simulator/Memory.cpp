#include "Memory.h"

Memory::Memory(std::string path, uint16_t st_base, uint16_t st_size)
{

	load_to_memory(mem, path);
	//cout << "Memory loaded successfully" << endl;

	stack_base = st_base;
	stack_size = st_size;

	SP = stack_base;
	//cout << "Stack built successfully with SP pointing at " << SP << endl;

}

void Memory::load_fetch_window(uint16_t* fw_buff,uint16_t FWP)
{
	for (int offset = 0; offset < 4; offset++)
	{
		fw_buff[offset] = mem[FWP + offset * 2];
	}
}
void Memory::run()
{
	MPI_Status status;
	MPI_Request req[5] = {};
	int idx_req = 0; // Pozitia req care s-a terminat
	bool is_running = true;
	uint16_t req_address = 0;
	fw fw;
	store_unit su;
	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_START, MPI_COMM_WORLD,&req[0]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_STOP, MPI_COMM_WORLD, &req[1]);

	// LOAD
	MPI_Irecv(&fw, sizeof(fw), MPI_BYTE, CPU_PROC, TAG_LS_REQ_FW, MPI_COMM_WORLD, &req[2]);
	MPI_Irecv(&req_address, 1, MPI_UINT16_T, CPU_PROC, TAG_LS_REQ_MEM, MPI_COMM_WORLD, &req[3]);

	// STORE
	MPI_Irecv(&su, sizeof(su), MPI_BYTE, CPU_PROC, TAG_LS_STORE, MPI_COMM_WORLD, &req[4]);

	while (is_running)
	{
		MPI_Waitany(5, req, &idx_req, &status);

		if (status.MPI_TAG == TAG_STOP)
		{
			for (int i = 0; i < 5; i++)
			{
				if (req[i] != MPI_REQUEST_NULL)
				{
					MPI_Cancel(&req[i]);
					MPI_Wait(&req[i], &status);
				}
			}
			cout << mem[0xff00] << endl;
			//cout << "[MEM] MEM STOPPED!" << endl;
			is_running = false;

		}
		else
		{
			switch (status.MPI_TAG)
			{
			case TAG_START:

				break;

				// LOAD pentru FE
			case TAG_LS_REQ_FW:
				//cout << "[MEM] Am primit cerere de la LS (prin CPU) de trimitere a unui FW" << endl;
				//cout << "************FWP IN MEMORY = " << fw.FWP << endl;

				// preluare FW din memorie relativ la fwp
				load_fetch_window(fw.fetch_window_buff,fw.FWP);

				// Trimitere FW la CPU
				//cout << "[MEM] Am trimis FW-ul!" << endl;
				MPI_Send(&fw, sizeof(fw), MPI_BYTE, CPU_PROC, TAG_MEM_FW, MPI_COMM_WORLD);


				//Refacem recv neblocant
				MPI_Irecv(&fw, sizeof(fw), MPI_BYTE, CPU_PROC, TAG_LS_REQ_FW, MPI_COMM_WORLD, &req[idx_req]);
				break;

				// LOAD pentru EXEC
			case TAG_LS_REQ_MEM:
				//cout << "[MEM] Am primit cerere de la LS (prin CPU) de trimitere a unei locatii din memorie" << endl; 

				// Trimitere mem[addr] la CPU
				MPI_Send(&mem[req_address], 1, MPI_UINT16_T, CPU_PROC, TAG_MEM_MEM, MPI_COMM_WORLD);

				//Refacem recv neblocant
				MPI_Irecv(&req_address, 1, MPI_UINT16_T, CPU_PROC, TAG_LS_REQ_MEM, MPI_COMM_WORLD, &req[idx_req]);
				break;

				// STORE pentru EXEC
			case TAG_LS_STORE:
				//cout << "[MEM] Am primit cerere de la LS (prin CPU) de actualizare a unei locatii din memorie" << endl;
				cout << "[MEM] SE ACTUALIZEAZA valoarea " << mem[su.store_address] << "CU" << su.value << endl;
				mem[su.store_address] = su.value;
				MPI_Irecv(&su, sizeof(su), MPI_BYTE, CPU_PROC, TAG_LS_STORE, MPI_COMM_WORLD, &req[idx_req]);

				break;
			}
		}
	}
}