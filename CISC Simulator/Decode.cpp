#include "Decode.h"

Decode::Decode(MPI_Comm comm)
{
	this->comm = comm;
}
void Decode::instruction_decode()
{
	for (int i = 0; i < 3; i++)
	{

	}
}
void Decode::run()
{
	MPI_Status status;
	MPI_Request req[3] = {};
	int idx_req = 0; // Pozitia req care s-a terminat 

	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_START, comm, &req[0]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_STOP, comm, &req[1]);

	// Load Fetch
	MPI_Irecv(fetch_window_buff, 4, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE, MPI_COMM_WORLD, &req[2]);

	while (true)
	{

		MPI_Waitany(3, req, &idx_req, &status);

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

				// LOAD for Fetch
			case TAG_FE_DE:

				cout << "[DE] Am primit FW-ul de la Fetch" << endl;

				// Trimitem confirmare ca am trimit FW-ul
				MPI_Send(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_DE_ACK_FE, MPI_COMM_WORLD);
				cout << "[DE] Am trimis confirmare lui Fetch" << endl;

				// TBD : Decodam
				instruction_decode();

				// Trimitem lui EXEC instr decodata
				MPI_Send(NULL, 0, MPI_UINT16_T, EXEC_PROC, TAG_DE_EXEC, MPI_COMM_WORLD);
				cout << "[DE] Am trimis instructiunea decodificata la EXECUTE" << endl;

				MPI_Irecv(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE, MPI_COMM_WORLD, &req[idx_req]);

				// Trimitem lui CPU confirmare ca am terminat
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_DE_CYCLE, comm);
				break;
			}
		}

	}
}