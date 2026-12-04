#include <iostream>
#include <cuda_runtime.h>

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

int main()
{
    // Image dimensions
    int W = 1920;
    int H = 1080;
    int totalPixels = W * H;

    size_t rgbBytes = totalPixels * 3 * sizeof(unsigned char);
    size_t grayBytes = totalPixels * sizeof(unsigned char);

    // Allocate CPU (Host) memory using raw pointers to match your snippet
    unsigned char *h_rgb = new unsigned char[totalPixels * 3];
    unsigned char *h_gray = new unsigned char[totalPixels];

    // Fill h_rgb with sample pixel values (e.g., R=100, G=150, B=200)
    for (int i = 0; i < totalPixels; ++i)
    {
        h_rgb[i * 3] = 100;     // Red
        h_rgb[i * 3 + 1] = 150; // Green
        h_rgb[i * 3 + 2] = 200; // Blue
    }

    // Configure GPU thread block and grid sizes
    dim3 block(16, 16);
    dim3 grid((W + block.x - 1) / block.x, (H + block.y - 1) / block.y);

    // ==========================================
    // YOUR EXACT CODE SNIPPET
    // ==========================================
    unsigned char *d_rgb, *d_gray;

    // 1. Allocate GPU memory
    cudaMalloc(&d_rgb, rgbBytes);
    cudaMalloc(&d_gray, grayBytes);

    // 2. Copy input from CPU to GPU
    cudaMemcpy(
        d_rgb,
        h_rgb,
        rgbBytes,
        cudaMemcpyHostToDevice);

    // 3. Execute the GPU Kernel
    rgbToGray<<<grid, block>>>(
        d_rgb,
        d_gray,
        W,
        H);

    // 4. Copy output from GPU to CPU
    cudaMemcpy(
        h_gray,
        d_gray,
        grayBytes,
        cudaMemcpyDeviceToHost);

    // 5. Release GPU memory
    cudaFree(d_rgb);
    cudaFree(d_gray);
    // ==========================================

    // Print the result of the first pixel to verify it worked
    // Expected: 0.299*100 + 0.587*150 + 0.114*200 = 140
    std::cout << "First pixel grayscale value: " << static_cast<int>(h_gray[0]) << std::endl;

    // Release CPU (Host) memory
    delete[] h_rgb;
    delete[] h_gray;

    return 0;
}


// nvcc CUDA.cu -o CUDA && ./CUDA


// عشان اوصل بشاشه خارجيه من اللابتوب

// xrandr
//  for p in /sys/class/drm/*/status; do echo -n "$p: "; cat "$p"; done
// lspci | grep -i vga
