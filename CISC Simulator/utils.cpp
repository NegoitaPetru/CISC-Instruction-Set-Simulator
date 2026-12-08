#include "utils.h"
#include "CPU.h"
#include "Memory.h"

uint16_t load_to_memory(uint16_t* mem, const std::string& path)
{

    std::ifstream program_file;
    std::string line;
    uint16_t address = 0xfff1;

    program_file.open(path, std::ifstream::in);

    if (program_file.fail())
    {
        cout << "Error opening file." << endl;
        return NULL;
    }

    while (!program_file.eof())
    {
        program_file >> line;
        if (line.at(0) == '#')
        {
            //cout << line << " points to an address" << endl;
            address = std::stoul(line.erase(0, 1), nullptr, 16);
        }
        else
        {
            mem[address] = std::stoul(line, nullptr, 16);
            cout << hex<<"["<<address<<"]" <<hex<< mem[address] << endl;
            address += 2;
        }

    }

    program_file.close();
    return 0;
}
