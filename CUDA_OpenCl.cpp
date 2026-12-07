#define CL_TARGET_OPENCL_VERSION 120
#include <CL/cl.h>
#include <iostream>
#include <vector>

// OpenCL Kernel (equivalent to __global__ void rgbToGray)
const char* kernelSource = R"CLC(
__kernel void rgbToGray(
    __global const unsigned char *d_rgb,
    __global unsigned char *d_gray,
    int W,
    int H)
{
    int col = get_global_id(0);
    int row = get_global_id(1);

    if (col < W && row < H) {
        int grayIdx = row * W + col;
        int rgbIdx = grayIdx * 3;

        unsigned char r = d_rgb[rgbIdx];
        unsigned char g = d_rgb[rgbIdx + 1];
        unsigned char b = d_rgb[rgbIdx + 2];

        d_gray[grayIdx] = (unsigned char)(0.299f * r + 0.587f * g + 0.114f * b);
    }
}
)CLC";

int main() {
    // Image dimensions
    int W = 1920;
    int H = 1080;
    int totalPixels = W * H;

    size_t rgbBytes  = totalPixels * 3 * sizeof(unsigned char);
    size_t grayBytes = totalPixels * sizeof(unsigned char);

    // Allocate CPU (Host) memory
    unsigned char *h_rgb  = new unsigned char[totalPixels * 3];
    unsigned char *h_gray = new unsigned char[totalPixels];

    // Fill h_rgb with sample pixel values (R=100, G=150, B=200)
    for (int i = 0; i < totalPixels; ++i) {
        h_rgb[i * 3]     = 100;
        h_rgb[i * 3 + 1] = 150;
        h_rgb[i * 3 + 2] = 200;
    }

    // ---------------------------------------------------------
    // 0. OpenCL Boilerplate (Platform, Device, Context, Queue)
    // ---------------------------------------------------------
    cl_platform_id platform;
    clGetPlatformIDs(1, &platform, nullptr);

    cl_device_id device;
    clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, 1, &device, nullptr);

    cl_context context = clCreateContext(nullptr, 1, &device, nullptr, nullptr, nullptr);
    cl_command_queue queue = clCreateCommandQueue(context, device, 0, nullptr);

    // Compile the OpenCL kernel at runtime
    cl_program program = clCreateProgramWithSource(context, 1, &kernelSource, nullptr, nullptr);
    clBuildProgram(program, 1, &device, nullptr, nullptr, nullptr);
    cl_kernel kernel = clCreateKernel(program, "rgbToGray", nullptr);

    // ---------------------------------------------------------
    // 1. Allocate GPU memory (Equivalent to cudaMalloc)
    // ---------------------------------------------------------
    cl_mem d_rgb  = clCreateBuffer(context, CL_MEM_READ_ONLY, rgbBytes, nullptr, nullptr);
    cl_mem d_gray = clCreateBuffer(context, CL_MEM_WRITE_ONLY, grayBytes, nullptr, nullptr);

    // ---------------------------------------------------------
    // 2. Copy input from CPU to GPU (Equivalent to cudaMemcpy H2D)
    // ---------------------------------------------------------
    clEnqueueWriteBuffer(queue, d_rgb, CL_TRUE, 0, rgbBytes, h_rgb, 0, nullptr, nullptr);

    // ---------------------------------------------------------
    // 3. Configure Work-Sizes & Execute Kernel
    // ---------------------------------------------------------
    clSetKernelArg(kernel, 0, sizeof(cl_mem), &d_rgb);
    clSetKernelArg(kernel, 1, sizeof(cl_mem), &d_gray);
    clSetKernelArg(kernel, 2, sizeof(int), &W);
    clSetKernelArg(kernel, 3, sizeof(int), &H);

    // Local work size = CUDA block(16, 16)
    size_t localSize[2] = {16, 16};
    // Global work size = Total threads (rounded up to a multiple of localSize)
    size_t globalSize[2] = {
        ((W + localSize[0] - 1) / localSize[0]) * localSize[0],
        ((H + localSize[1] - 1) / localSize[1]) * localSize[1]
    };

    clEnqueueNDRangeKernel(queue, kernel, 2, nullptr, globalSize, localSize, 0, nullptr, nullptr);

    // ---------------------------------------------------------
    // 4. Copy output from GPU to CPU (Equivalent to cudaMemcpy D2H)
    // ---------------------------------------------------------
    clEnqueueReadBuffer(queue, d_gray, CL_TRUE, 0, grayBytes, h_gray, 0, nullptr, nullptr);

    // ---------------------------------------------------------
    // 5. Release GPU memory & OpenCL resources (Equivalent to cudaFree)
    // ---------------------------------------------------------
    clReleaseMemObject(d_rgb);
    clReleaseMemObject(d_gray);
    clReleaseKernel(kernel);
    clReleaseProgram(program);
    clReleaseCommandQueue(queue);
    clReleaseContext(context);

    // Print the result of the first pixel to verify it worked
    // Expected: 0.299*100 + 0.587*150 + 0.114*200 = 140
    std::cout << "First pixel grayscale value: " << static_cast<int>(h_gray[0]) << std::endl;

    // Release CPU (Host) memory
    delete[] h_rgb;
    delete[] h_gray;

    return 0;
}

// g++ CUDA.cpp -o CUDA -lOpenCL && ./CUDA