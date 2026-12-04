# CUDA Tutorial

## Links

- [geeksforgeeks](https://www.geeksforgeeks.org/cpp/cuda-tutorial/)

- [CUDA Programming Guide - Nvidia](https://docs.nvidia.com/cuda/cuda-programming-guide/index.html)

---

## Introduction

- `CUDA (Compute Unified Device Architecture)` is a software platform and programming tool created by NVIDIA that lets developers use a graphics card (GPU) for general computing tasks, not just video games or graphics.

## Real World Application

- AI & Deep Learning
- Computer Vision
- HPC
- Data Scince

## Heterogeneous Systems

- The CUDA programming model assumes a heterogeneous computing system, which means a system that includes both GPUs and CPUs.

- `Host` = CPU  + System RAM (Host Memory)
- `Device` = GPU  + VRAM
- `PCLe`

## How a CUDA Program Runs (Step-by-Step)

1. `Start on the CPU`: The program begins running on the CPU using normal code (called Host Code).

2. `Copy Data Over`: The CPU uses special CUDA commands (APIs) to copy the necessary data from the Host Memory (RAM) over to the Device Memory (VRAM).

3. `Start the GPU`: The CPU tells the GPU to start executing its part of the code.

4. `Work Together`: While the GPU is crunching numbers, the CPU doesn't have to sit idle. Both can run code at the exact same time, which gives you the best possible performance.

5. `Wait and Retrieve`: The CPU waits for the GPU to finish, then copies the final results back from the GPU's memory to the CPU's memory.

 **Kernel: A function in your code that is meant to run on the GPU.**

## GPU Hardware Model

To understand how CUDA runs your code, it helps to picture the GPU as a massive factory:

• `Streaming Multiprocessors (SMs)`: These are the individual workshops inside the factory. Each SM has its own workers (functional units) that do the actual math, plus ultra-fast local storage (registers, L1 cache, and shared memory).

• `Graphics Processing Clusters (GPCs)`: These are larger departments made up of several SMs grouped together. A full GPU is just a collection of GPCs connected to the main GPU memory.

•`The Bridge`: The CPU and GPU talk to each other over a high-speed highway, usually PCIe or NVLINK.

## CUDA Work Distribution (Threads, Blocks, and Grids)

• `Thread`: One single worker running your code. Every thread gets a unique ID.

•  `Block`: A team of threads grouped together.

• `Grid`: The entire army of thread blocks launched for your task.

`. All the thread blocks in a grid have the same size and dimensions`
