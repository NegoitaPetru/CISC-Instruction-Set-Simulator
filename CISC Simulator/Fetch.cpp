#include "Fetch.h"

Fetch::Fetch(MPI_Comm comm)
{
	this->comm = comm;

}
void Fetch::display_fw()
{
	cout << "DISPLAYING FW" << endl;
	for (int i = 0; i < 4; i++)
	{
		cout << "0x" << hex << fetch_window_buf[i] << endl;
	}
}
void Fetch::run()
{
	MPI_Status status;
	MPI_Request req[3] = {};
	int idx_req = 0; // Pozitia req care s-a terminat

	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_START, comm, &req[0]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_STOP, comm, &req[1]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, DECODE_PROC, TAG_DE_ACK_FE, MPI_COMM_WORLD, &req[2]);

	while (true)
	{
		//cout << "[FE] Asteptam un mesaj..." << endl;
		MPI_Waitany(3, req, &idx_req, &status);

		if (status.MPI_TAG == TAG_STOP)
		{
			break;
		}
		else 
		{
			if (status.MPI_TAG == TAG_START)
			{
				//cout << "[FE] Am primit activare de la cpu!" << endl;
				MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_START, comm, &req[idx_req]);
			}
			else if (status.MPI_TAG == TAG_DE_ACK_FE)
			{
				cout << "[FE] Am primit confirmare de la Decode!" << endl;
				MPI_Irecv(NULL, 0, MPI_UINT16_T, DECODE_PROC, TAG_DE_ACK_FE, MPI_COMM_WORLD, &req[idx_req]);
				
			}
			if (check_cache())
			{
				// Trimitere cerere pentru FW in cache
			}
			else
			{
				// Se trimite cerere de FW la memorie prin LS
				MPI_Send(fetch_window_buf, 4, MPI_UINT16_T, LS_PROC, TAG_FE_REQ_FW, MPI_COMM_WORLD);
				cout << "[FE] Am trimis cerere catre LS pentru FW" << endl;

				// Se asteapta primirea FW-ului de la memorie prin LS
				cout << "[FE] Asteptam sa primim FW-ul..." << endl;

				MPI_Recv(fetch_window_buf, 4, MPI_UINT16_T, LS_PROC, TAG_LS_FW, MPI_COMM_WORLD, &status);
				cout << "[FE] Am primit FW-ul!" << endl;

			}
			// Trimitem lui CPU confirmare ca am terminat
			MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_FE_CYCLE, comm);

			// la primirea FW-ului, se trimite catre DECODE
			MPI_Send(fetch_window_buf, 4, MPI_UINT16_T, DECODE_PROC, TAG_FE_DE, MPI_COMM_WORLD);
			cout << "[FE] Am trimis lui DECODE FW-ul!" << endl;

			display_fw();


		}

		
			
	}
}
uint16_t Fetch::check_cache()
{
	return 0;
}