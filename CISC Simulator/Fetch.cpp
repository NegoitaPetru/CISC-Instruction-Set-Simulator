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
		cout << "0x" << hex << fw_block.fetch_window_buff[i] << endl;
	}
}
void Fetch::get_fw(MPI_Status status)
{
	if (check_cache())
	{
		// Trimitere cerere pentru FW in cache
	}
	else
	{
		// Se trimite cerere de FW la memorie prin LS
		MPI_Send(&fw_block, sizeof(fw_block), MPI_BYTE, LS_PROC, TAG_FE_REQ_FW, MPI_COMM_WORLD);
		cout << "[FE] Am trimis cerere catre LS pentru FW" << endl;

		// Se asteapta primirea FW-ului de la memorie prin LS
		cout << "[FE] Asteptam sa primim FW-ul..." << endl;

		MPI_Recv(&fw_block, sizeof(fw_block), MPI_BYTE, LS_PROC, TAG_LS_FW, MPI_COMM_WORLD, &status);
		cout << "[FE] Am primit FW-ul!" << endl;

	}
}
void Fetch::run()
{
	uint16_t next_ip = 0;
	MPI_Status status;
	MPI_Request req[3] = {};
	int idx_req = 0; // Pozitia req care s-a terminat
	fw fw_dummy;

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

				get_fw(status);

				// la primirea FW-ului, se trimite catre DECODE
				cout << "[FE] TRIMITEM LUI DECODE FW-UL" << endl;
				MPI_Send(fw_block.fetch_window_buff, 4, MPI_UINT16_T, DECODE_PROC, TAG_FE_DE_OK, MPI_COMM_WORLD);
				fw_block.FWP += 8;

			}
			else if (status.MPI_TAG == TAG_DE_ACK_FE)
			{
				cout << "[FE] Am primit confirmare de la Decode!" << endl;
				
				get_fw(status);

				// asteptam sa putem trimite fw-ul
				MPI_Recv(&next_ip, 1, MPI_UINT16_T, DECODE_PROC, MPI_ANY_TAG, MPI_COMM_WORLD, &status);

				if (status.MPI_TAG = TAG_DE_FW_REFUSE)
				{
					//inseamna ca s-a facut un salt. Actualizam FWP
					fw_block = fw_dummy;
					fw_block.FWP = next_ip;

					// la primirea FW-ului, se trimite catre DECODE
					MPI_Send(fw_block.fetch_window_buff, 4, MPI_UINT16_T, DECODE_PROC, TAG_FE_DE_DUMMY, MPI_COMM_WORLD);
				}
				else if (status.MPI_TAG = TAG_DE_FW_ACCEPT)
				{
					// la primirea FW-ului, se trimite catre DECODE
					MPI_Send(fw_block.fetch_window_buff, 4, MPI_UINT16_T, DECODE_PROC, TAG_FE_DE_OK, MPI_COMM_WORLD);

					// n-avem salt, continuam de unde trebuie
					fw_block.FWP += 8;
				}

				MPI_Irecv(NULL, 0, MPI_UINT16_T, DECODE_PROC, TAG_DE_ACK_FE, MPI_COMM_WORLD, &req[idx_req]);
			}


			// Trimitem lui CPU confirmare ca am terminat
			MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_FE_CYCLE, comm);
			 


			cout << "[FE] Am trimis lui DECODE FW-ul!" << endl;

			display_fw();

			// DACA PRIMIM DE LA DECODE CA TREBUIE SA ASTEPTAM DIN CAUZA UNUI JMP NE BLOCAM SI RESETAM FWP
			// ca fiind noul IP (recv lui decode/cpu/exec sa ne dea noul IP)
			// ELSE
			
		}

		
			
	}
}
uint16_t Fetch::check_cache()
{
	return 0;
}