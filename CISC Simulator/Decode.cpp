#include "Decode.h"

Decode::Decode(MPI_Comm comm)
{
	this->comm = comm;
}
void Decode::load_fetched_words(uint16_t *fw)
{
	for (int i = 0; i < 4; i++)
	{
		fetch_queue.push(fw[i]);
	}
}
void Decode::instruction_decode()
{
	uint16_t word = 0;
	uint16_t auxxx=0;
	bool stall_fetch = false;

	uint16_t num_optional_params = 0;

	instruction instruction;

	MPI_Send(&auxxx, 1, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE_OK, MPI_COMM_WORLD);
	while(true)
	{

		word = fetch_queue.front();
		fetch_queue.pop();

		//header
		if (!num_optional_params)
		{
			//opcode
			switch (word >> 10)
			{

			}
			//src1
			switch((word << 6) >> 5)
		}
		//op_params (1-2)
		else
		{
			
			num_optional_params--;
		}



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
				cout << "[DE] Am trimis confirmare lui Fetch" << endl;

				// load la fw
				load_fetched_words(fetch_window_buff);

				// TBD : Decodam
				instruction_decode();

				// Trimitem lui EXEC instr decodata
				MPI_Send(NULL, 0, MPI_UINT16_T, EXEC_PROC, TAG_DE_EXEC, MPI_COMM_WORLD);
				cout << "[DE] Am trimis instructiunea decodificata la EXECUTE" << endl;

				MPI_Irecv(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE_OK, MPI_COMM_WORLD, &req[idx_req]);

				// Trimitem lui CPU confirmare ca am terminat
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_DE_CYCLE, comm);
				break;

			case TAG_FE_DE_DUMMY:

				cout << "[DE] Am primit FW-ul DUMMY de la Fetch" << endl;

				// Trimitem confirmare ca am primit FW-ul
				MPI_Send(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_DE_ACK_FE, MPI_COMM_WORLD);
				cout << "[DE] Am trimis confirmare lui Fetch" << endl;

				// TBD : Decodam
				instruction_decode();

				// Trimitem lui EXEC instr decodata
				MPI_Send(NULL, 0, MPI_UINT16_T, EXEC_PROC, TAG_DE_EXEC, MPI_COMM_WORLD);
				cout << "[DE] Am trimis instructiunea decodificata la EXECUTE" << endl;

				MPI_Irecv(NULL, 0, MPI_UINT16_T, FETCH_PROC, TAG_FE_DE_DUMMY, MPI_COMM_WORLD, &req[idx_req]);

				// Trimitem lui CPU confirmare ca am terminat
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_DE_CYCLE, comm);

				break;

			}
		}

	}
}