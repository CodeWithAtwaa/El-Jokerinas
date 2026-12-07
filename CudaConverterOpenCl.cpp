#define CL_TARGET_OPENCL_VERSION 120
#include <CL/cl.h>
#include <iostream>
#include <string>
using namespace std;
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_image_write.h>

// OpenCL Kernel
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

int main(int argc, char* argv[])
{
    string inputPath;
    string outputPath = "CudaConverterOpenCl.png";

    if (argc > 1) {
        inputPath = argv[1];
    } else {
        cout << "Enter the path to your image: ";
        getline(cin, inputPath);
    }

    int W, H, channels;
    unsigned char *h_rgb = stbi_load(inputPath.c_str(), &W, &H, &channels, 3);
    if (!h_rgb) {
        cerr << "Error: Could not load image '" << inputPath << "'" << endl;
        return 1;
    }

    cout << "Loaded image (" << W << "x" << H << ") successfully." << endl;

    int totalPixels = W * H;
    size_t rgbBytes  = totalPixels * 3 * sizeof(unsigned char);
    size_t grayBytes = totalPixels * sizeof(unsigned char);
    unsigned char *h_gray = new unsigned char[totalPixels];

    // 1. Setup OpenCL Platform & Device (Tries GPU first, falls back to CPU/All)
    cl_platform_id platform;
    if (clGetPlatformIDs(1, &platform, nullptr) != CL_SUCCESS) {
        cerr << "Error: No OpenCL platform found. Install opencl drivers (e.g., intel-opencl-icd or pocl)." << endl;
        return 1;
    }

    cl_device_id device;
    if (clGetDeviceIDs(platform, CL_DEVICE_TYPE_ALL, 1, &device, nullptr) != CL_SUCCESS) {
        cerr << "Error: No OpenCL device found." << endl;
        return 1;
    }

    char deviceName[128];
    clGetDeviceInfo(device, CL_DEVICE_NAME, sizeof(deviceName), deviceName, nullptr);
    cout << "Running on OpenCL Device: " << deviceName << endl;

    cl_context context = clCreateContext(nullptr, 1, &device, nullptr, nullptr, nullptr);
    cl_command_queue queue = clCreateCommandQueue(context, device, 0, nullptr);

    // 2. Compile Kernel
    cl_program program = clCreateProgramWithSource(context, 1, &kernelSource, nullptr, nullptr);
    clBuildProgram(program, 1, &device, nullptr, nullptr, nullptr);
    cl_kernel kernel = clCreateKernel(program, "rgbToGray", nullptr);

    // 3. Allocate Device Memory & Copy Input
    cl_mem d_rgb  = clCreateBuffer(context, CL_MEM_READ_ONLY, rgbBytes, nullptr, nullptr);
    cl_mem d_gray = clCreateBuffer(context, CL_MEM_WRITE_ONLY, grayBytes, nullptr, nullptr);
    clEnqueueWriteBuffer(queue, d_rgb, CL_TRUE, 0, rgbBytes, h_rgb, 0, nullptr, nullptr);

    // 4. Execute Kernel
    clSetKernelArg(kernel, 0, sizeof(cl_mem), &d_rgb);
    clSetKernelArg(kernel, 1, sizeof(cl_mem), &d_gray);
    clSetKernelArg(kernel, 2, sizeof(int), &W);
    clSetKernelArg(kernel, 3, sizeof(int), &H);

    size_t localSize[2] = {16, 16};
    size_t globalSize[2] = {
        ((W + localSize[0] - 1) / localSize[0]) * localSize[0],
        ((H + localSize[1] - 1) / localSize[1]) * localSize[1]
    };

    clEnqueueNDRangeKernel(queue, kernel, 2, nullptr, globalSize, localSize, 0, nullptr, nullptr);

    // 5. Read Output & Cleanup
    clEnqueueReadBuffer(queue, d_gray, CL_TRUE, 0, grayBytes, h_gray, 0, nullptr, nullptr);

    clReleaseMemObject(d_rgb);
    clReleaseMemObject(d_gray);
    clReleaseKernel(kernel);
    clReleaseProgram(program);
    clReleaseCommandQueue(queue);
    clReleaseContext(context);

    // Save Grayscale Image
    if (stbi_write_png(outputPath.c_str(), W, H, 1, h_gray, W)) {
        cout << "Saved grayscale image to: " << outputPath << endl;
    } else {
        cerr << "Error: Failed to save grayscale image." << endl;
    }

    stbi_image_free(h_rgb);
    delete[] h_gray;

    return 0;
}

// g++ CudaConverterOpenCl.cpp -o CudaConverterOpenCl -lOpenCL && ./CudaConverterOpenCl CUDA.jpg
// g++ CudaConverterOpenCl.cpp -o CudaConverterOpenCl -lOpenCL && ./CudaConverterOpenCl atwaa.png

// OPENCL.png