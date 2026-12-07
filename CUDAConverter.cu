#include <iostream>
#include <string>
#include <cuda_runtime.h>

// Include stb libraries for reading and writing images
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_image_write.h>

#define CUDA_CHECK(call)                                           \
    do                                                             \
    {                                                              \
        cudaError_t err = call;                                    \
        if (err != cudaSuccess)                                    \
        {                                                          \
            std::cerr << "CUDA Error at line " << __LINE__ << ": " \
                      << cudaGetErrorString(err) << std::endl;     \
            return 1;                                              \
        }                                                          \
    } while (0)

// GPU Kernel: Runs on the GPU to convert each pixel from RGB to Grayscale
__global__ void rgbToGray(
    const unsigned char *d_rgb,
    unsigned char *d_gray,
    int W,
    int H)
{
    int col = blockIdx.x * blockDim.x + threadIdx.x;
    int row = blockIdx.y * blockDim.y + threadIdx.y;

    // Make sure the thread is inside the image boundaries
    if (col < W && row < H)
    {
        int grayIdx = row * W + col;
        int rgbIdx = grayIdx * 3;

        unsigned char r = d_rgb[rgbIdx];
        unsigned char g = d_rgb[rgbIdx + 1];
        unsigned char b = d_rgb[rgbIdx + 2];

        // Standard grayscale luminance formula
        d_gray[grayIdx] = static_cast<unsigned char>(0.299f * r + 0.587f * g + 0.114f * b);
    }
}

int main(int argc, char *argv[])
{
    std::string inputPath;
    std::string outputPath = "CUDAa.png";

    // Get image path from command line or user prompt
    if (argc > 1)
    {
        inputPath = argv[1];
    }
    else
    {
        std::cout << "Enter the path to your image (e.g., input.jpg): ";
        std::getline(std::cin, inputPath);
    }

    int W, H, channels;
    // Load image from disk and force 3 channels (RGB)
    unsigned char *h_rgb = stbi_load(inputPath.c_str(), &W, &H, &channels, 3);
    if (!h_rgb)
    {
        std::cerr << "Error: Could not load image '" << inputPath << "'" << std::endl;
        return 1;
    }

    std::cout << "Loaded image (" << W << "x" << H << ") successfully." << std::endl;

    int totalPixels = W * H;
    size_t rgbBytes = totalPixels * 3 * sizeof(unsigned char);
    size_t grayBytes = totalPixels * sizeof(unsigned char);

    // Allocate CPU memory for the grayscale output
    unsigned char *h_gray = new unsigned char[totalPixels];

    // Configure GPU thread block and grid sizes
    dim3 block(16, 16);
    dim3 grid((W + block.x - 1) / block.x, (H + block.y - 1) / block.y);

    // ==========================================
    // GPU EXECUTION
    // ==========================================
    unsigned char *d_rgb, *d_gray;

    // 1. Allocate GPU memory
    CUDA_CHECK(cudaMalloc(&d_rgb, rgbBytes));
    CUDA_CHECK(cudaMalloc(&d_gray, grayBytes));

    // 2. Copy input from CPU to GPU
    CUDA_CHECK(cudaMemcpy(d_rgb, h_rgb, rgbBytes, cudaMemcpyHostToDevice));

    // 3. Execute the GPU Kernel
    rgbToGray<<<grid, block>>>(d_rgb, d_gray, W, H);
    CUDA_CHECK(cudaGetLastError());
    CUDA_CHECK(cudaDeviceSynchronize());

    // 4. Copy output from GPU to CPU
    CUDA_CHECK(cudaMemcpy(h_gray, d_gray, grayBytes, cudaMemcpyDeviceToHost));

    // 5. Release GPU memory
    CUDA_CHECK(cudaFree(d_rgb));
    CUDA_CHECK(cudaFree(d_gray));
    // ==========================================
    // ==========================================

    // Save the grayscale image to disk (1 channel = grayscale)
    if (stbi_write_png(outputPath.c_str(), W, H, 1, h_gray, W))
    {
        std::cout << "Saved grayscale image to: " << outputPath << std::endl;
    }
    else
    {
        std::cerr << "Error: Failed to save grayscale image." << std::endl;
    }

    // Release CPU (Host) memory
    stbi_image_free(h_rgb);
    delete[] h_gray;

    return 0;
}

// nvcc -arch=native CUDAConverter.cu -o CUDAConverter && ./CUDAConverter CUDA.jpg
// nvcc  CUDAConverter.cu -o CUDAConverter && ./CUDAConverter CUDA.jpg
