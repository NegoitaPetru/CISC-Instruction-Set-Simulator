# C++ CISC Instruction Set Simulator (work in progress)

## A C++ program that gets as input a .txt file with instructions encoded in hexadecimal format and simulates the behaviour of a simple CISC pipeline between a CPU and memory.

## What has been implemented so far:
- The pipeline is built from the following blocks: Fetch, Load/Store, Decode, Execute. Fetch sends requests to the Memory for Fetch Windows, Decode extracts the instructions, Execute runs the instructions using the CPU registers and/or Memory data. Load/Store facilitates the communication between the pipeline blocks and Memory for memory requests or updates on memory locations.
- The pipeline works (more or less) in a parallelised manner: the blocks (unless a hazard is occuring - stalls TBD) run continously without need to wait for a instruction to reach the end of the pipeline. Parallelism is achieved through MPI library - each component (pipeline block, CPU, Memory) is handled by its personal process through which communicates via requests and sends.
- It can run arithmetic, logic, data movement and control flow (TBD) instructions.

## To be done:
- control flow instructions correct handling.
- interrupts and exceptions.
- hazards handling.
- SIMD extension.
- Fetch caching.
- cleanup of the code (may apply more coherently OOP principles).

## Example Output

  <img width="1202" height="832" alt="image" src="https://github.com/user-attachments/assets/5e0066ad-81c7-4760-84f3-505bc3722521" />
