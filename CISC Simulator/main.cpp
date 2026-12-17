#include "utils.h"

#include "Memory.h"
#include "CPU.h"

#include "Fetch.h"
#include "Decode.h"
#include "LoadStore.h"
#include "Execute.h"



/*
int main(int argc, char* argv[]) {
    
    int my_rank;   
    int p;         
    int source;    
    int dest;      
    int tag = 0;   
    char message[100];
    MPI_Status status;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    if (my_rank != 0) {
        sprintf_s(message, "Hello MPI World from process %d!", my_rank);
        dest = 0;
        MPI_Send(message, strlen(message) + 1, MPI_CHAR, dest, tag, MPI_COMM_WORLD);
    }
    else {
        printf("Hello MPI World from process 0: Num processes: %d\n", p);
        for (source = 1; source < p; source++) {
            MPI_Recv(message, 100, MPI_CHAR, source, tag, MPI_COMM_WORLD, &status);
            printf("%s\n", message);
        }
    }

    MPI_Finalize();
    return 0;
}
*/
int main(int argc, char* argv[]) {

    int rank;
    int p;
    int source;
    int dest;
    int tag = 0;
    char message[100];
    MPI_Status status;
    MPI_Comm cpu_to_steps_comm;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    //cout << rank << ". ";

    MPI_Comm_get_parent(&cpu_to_steps_comm);
    if (cpu_to_steps_comm == MPI_COMM_NULL)
    {
        if (rank == CPU_PROC)
        {
          //  cout << "CPU did take process " << rank << endl;
            CPU cpu;
            cpu.reset();
            cpu.run(argv[0]);
           // cout << "[CPU] STOPPED!" << endl;
           // cerr << "CPU ended" << endl;
        }
        else if (rank == MEMORY_PROC)
        {
          //  cout << "MEM did take process " << rank << endl;
            // HARDCODED, MUST BE INPUTTED BY USER AND CHECKED IF THE USER DID
            // DID TRESPASS WITH THE STACK IN RELEVANT MEMORY USED BY THE PROGRAM
            Memory mem = Memory(argv[1], 0xef00, 8);
            mem.run();
           // cerr << "MEM ended" << endl;
        }
    }
    else
    {
        if (rank == FETCH_PROC)
        {
           // cout << "FETCH did take process " << rank << endl;
            Fetch fetch(cpu_to_steps_comm);
            fetch.run();
          //  cerr << "FE ended" << endl;
            MPI_Comm_disconnect(&cpu_to_steps_comm);
            
        }
        else if (rank == LS_PROC)
        {
           // cout << "LS did take process " << rank << endl;
            LoadStore ls(cpu_to_steps_comm);
            ls.run();
           // cerr << "LS ended" << endl;
            MPI_Comm_disconnect(&cpu_to_steps_comm);
        }
        else if (rank == DECODE_PROC)
        {
            //cout << "DECODE did take process " << rank << endl;
            Decode dec(cpu_to_steps_comm);
            dec.run();
           // cerr << "DECODE ended" << endl;
            MPI_Comm_disconnect(&cpu_to_steps_comm);
        }
        else if (rank == EXEC_PROC)
        {
           // cout << "EXEC did take process " << rank << endl;
            Execute exec(cpu_to_steps_comm);
            exec.run();
            //cerr << "EXEC ended" << endl;
            MPI_Comm_disconnect(&cpu_to_steps_comm);

        }
        
    }
    MPI_Finalize();
    //cerr << rank << " ended" << endl;
    return 0;
}