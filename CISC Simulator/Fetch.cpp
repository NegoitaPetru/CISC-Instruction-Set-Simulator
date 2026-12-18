#include "Fetch.h"

Fetch::Fetch(MPI_Comm comm)
{
	this->comm = comm;

}
void Fetch::display_fw()
{
	cout << "DISPLAYING FW" << endl;
	cout << "0x" << hex << fw_block.fetch_window_buff[0] << endl
		<< "0x" << hex << fw_block.fetch_window_buff[1] << endl 
		<< "0x" << hex << fw_block.fetch_window_buff[2] << endl
		<< "0x" << hex << fw_block.fetch_window_buff[3] << endl;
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
		//cout << "[FE] Am trimis cerere catre LS pentru FW" << endl;

		// Se asteapta primirea FW-ului de la memorie prin LS
		//cout << "[FE] Asteptam sa primim FW-ul..." << endl;

		MPI_Request de_req[3] = {};
		int de_idx_req = 0;
		MPI_Status de_status;

		// asteptam sa putem trimite fw-ul
		//cout << "[FE] Asteptam sa putem trimite FW-ul lui DECODE..." << endl;

		MPI_Recv(&fw_block, sizeof(fw_block), MPI_BYTE, LS_PROC, TAG_LS_FW, MPI_COMM_WORLD, &status);

		//MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_STOP, comm, &de_req[2]);
		//MPI_Waitany(3, de_req, &de_idx_req, &de_status);
		//cout << "[FE] Am primit FW-ul!" << endl;

	}
}
void Fetch::run()
{
	uint16_t next_ip = 0;
	uint16_t temp = 0;
	MPI_Status status;
	MPI_Request req[4] = { MPI_REQUEST_NULL ,MPI_REQUEST_NULL,MPI_REQUEST_NULL,MPI_REQUEST_NULL };
	int idx_req = 0; // Pozitia req care s-a terminat
	fw fw_dummy;
	bool is_running = true;
	bool is_stopping = false;
	int recv_stop = 1; // CPU, DEC

	MPI_Request de_req[2] = { MPI_REQUEST_NULL,MPI_REQUEST_NULL };
	//MPI_Request de_req[3] = {};
	int de_idx_req = 0;
	MPI_Status de_status;

	MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_START, comm, &req[0]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, MPI_ANY_SOURCE, TAG_STOP, comm, &req[1]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, MPI_ANY_SOURCE, TAG_STOP, MPI_COMM_WORLD, &req[2]);
	MPI_Irecv(NULL, 0, MPI_UINT16_T, DECODE_PROC, TAG_DE_ACK_FE, MPI_COMM_WORLD, &req[3]);


	MPI_Irecv(&next_ip, 1, MPI_UINT16_T, DECODE_PROC, TAG_DE_FW_REFUSE, MPI_COMM_WORLD, &de_req[0]);
	MPI_Irecv(&temp, 1, MPI_UINT16_T, DECODE_PROC, TAG_DE_FW_ACCEPT, MPI_COMM_WORLD, &de_req[1]);

	while (is_running)
	{
		//cout << "[FE] Asteptam un mesaj..." << endl;
		MPI_Waitany(4, req, &idx_req, &status);

		if (status.MPI_TAG == TAG_STOP)
		{
			if (recv_stop == 1)
			{
				is_stopping = true;
				MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_STOP, comm);// ca un ack
				MPI_Send(NULL, 0, MPI_UINT16_T, LS_PROC, TAG_STOP, MPI_COMM_WORLD);//exec trb sa-i trimita unul
				MPI_Send(NULL, 0, MPI_UINT16_T, DECODE_PROC, TAG_STOP, MPI_COMM_WORLD);
				recv_stop--;
			}
			else
			{
				for (int i = 0; i < 4; i++)
				{
					if (req[i] != MPI_REQUEST_NULL)
					{
						MPI_Cancel(&req[i]);
						MPI_Wait(&req[i], &status);
					}
				}

				for (int i = 0; i < 2; i++)
				{
					if (de_req[i] != MPI_REQUEST_NULL)
					{
						MPI_Cancel(&de_req[i]);
						MPI_Wait(&de_req[i], &de_status);
					}
				}

				//cout << "[FE] FE STOPPED!" << endl;
				is_running = false;
			}

		}
		else if(is_stopping == false)
		{
			if (status.MPI_TAG == TAG_START)
			{
				//cout << "[FE] Am primit activare de la cpu!" << endl;
				//MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_START, comm, &req[idx_req]);

				get_fw(status);
				//display_fw();

				// la primirea FW-ului, se trimite catre DECODE
				//cout << "[FE] TRIMITEM LUI DECODE FW-UL" << endl;
				MPI_Send(fw_block.fetch_window_buff, 4, MPI_UINT16_T, DECODE_PROC, TAG_FE_DE_OK, MPI_COMM_WORLD);
				fw_block.FWP += 8;

			}
			else if (status.MPI_TAG == TAG_DE_ACK_FE)
			{
				//cout << "[FE] Am primit confirmare de la Decode ca putem reincepe!" << endl;
				
				get_fw(status);
				//display_fw();



				// asteptam sa putem trimite fw-ul
				//cout << "[FE] Asteptam sa putem trimite FW-ul lui DECODE..." << endl;
				
				//MPI_Irecv(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_STOP, comm, &de_req[2]);
				MPI_Waitany(2, de_req, &de_idx_req, &de_status);
				/*
				if (status.MPI_TAG == TAG_STOP)
				{
					is_running = false;
				}else */
				if (is_stopping == false)
				{
					if (de_status.MPI_TAG == TAG_DE_FW_REFUSE)
					{
						cout << "[FE] AM PRIMIT de la DECODE REFUZ!" << endl;

						//inseamna ca s-a facut un salt. Actualizam FWP
						//deoarece am facut fetch la ceva ce nu ne intereseaza acum, dam delete la fw
						fw_block = fw_dummy;
						cout << "[FE] FWP_vechi = " << hex << fw_block.FWP << " | FWP_nou (noul IP) = " << hex << next_ip << endl;
						fw_block.FWP = next_ip;

						// la primirea FW-ului, se trimite catre DECODE
						MPI_Send(fw_block.fetch_window_buff, 4, MPI_UINT16_T, DECODE_PROC, TAG_FE_DE_DUMMY, MPI_COMM_WORLD);
						MPI_Irecv(&next_ip, 1, MPI_UINT16_T, DECODE_PROC, TAG_DE_FW_REFUSE, MPI_COMM_WORLD, &de_req[de_idx_req]);
					}
					else if (de_status.MPI_TAG == TAG_DE_FW_ACCEPT)
					{
						//cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!![FE] AM PRIMIT de la DECODE ACCEPT!" << endl;

						// la primirea FW-ului, se trimite catre DECODE
						MPI_Send(fw_block.fetch_window_buff, 4, MPI_UINT16_T, DECODE_PROC, TAG_FE_DE_OK, MPI_COMM_WORLD);

						// n-avem salt, continuam de unde trebuie
						fw_block.FWP += 8;

						MPI_Irecv(&temp, 1, MPI_UINT16_T, DECODE_PROC, TAG_DE_FW_ACCEPT, MPI_COMM_WORLD, &de_req[de_idx_req]);

					}

					MPI_Irecv(NULL, 0, MPI_UINT16_T, DECODE_PROC, TAG_DE_ACK_FE, MPI_COMM_WORLD, &req[idx_req]);
				}
			}


			// Trimitem lui CPU confirmare ca am terminat
			MPI_Send(NULL, 0, MPI_UINT16_T, CPU_PROC, TAG_FE_CYCLE, comm);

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