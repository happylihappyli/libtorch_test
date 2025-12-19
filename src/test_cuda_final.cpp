#include <torch/torch.h>
#include <cuda_runtime.h>
#include <iostream>
#include <exception>
#include <windows.h>

// 手动加载CUDA库
bool loadCudaLibraries() {
    std::cout << "手动加载CUDA库...\n";
    
    // 加载cudart64_110.dll
    HMODULE cudart_module = LoadLibraryA("cudart64_110.dll");
    if (!cudart_module) {
        DWORD error = GetLastError();
        std::cerr << "cudart64_110.dll 加载失败，错误码: " << error << std::endl;
        return false;
    }
    std::cout << "cudart64_110.dll 加载成功\n";
    
    // 加载torch_cuda.dll
    HMODULE torch_cuda_module = LoadLibraryA("torch_cuda.dll");
    if (!torch_cuda_module) {
        DWORD error = GetLastError();
        std::cerr << "torch_cuda.dll 加载失败，错误码: " << error << std::endl;
        FreeLibrary(cudart_module);
        return false;
    }
    std::cout << "torch_cuda.dll 加载成功\n";
    
    // 加载c10_cuda.dll
    HMODULE c10_cuda_module = LoadLibraryA("c10_cuda.dll");
    if (!c10_cuda_module) {
        DWORD error = GetLastError();
        std::cerr << "c10_cuda.dll 加载失败，错误码: " << error << std::endl;
        FreeLibrary(torch_cuda_module);
        FreeLibrary(cudart_module);
        return false;
    }
    std::cout << "c10_cuda.dll 加载成功\n";
    
    return true;
}

int main() {
    try {
        std::cout << "=== 最终CUDA测试 ===\n";
        
        // 检查CUDA Runtime
        int cuda_version;
        cudaRuntimeGetVersion(&cuda_version);
        std::cout << "CUDA Runtime版本: " << cuda_version / 1000 << "." << (cuda_version % 1000) / 10 << std::endl;
        
        // 检查GPU数量
        int gpu_count;
        cudaGetDeviceCount(&gpu_count);
        std::cout << "GPU数量: " << gpu_count << std::endl;
        
        // 遍历GPU
        for (int i = 0; i < gpu_count; ++i) {
            cudaDeviceProp prop;
            cudaGetDeviceProperties(&prop, i);
            std::cout << "GPU " << i << ": " << prop.name << std::endl;
        }
        
        // 手动加载CUDA库
        if (!loadCudaLibraries()) {
            std::cerr << "CUDA库加载失败" << std::endl;
            return 1;
        }
        
        // 检查LibTorch CUDA
        std::cout << "\n检查LibTorch CUDA...\n";
        bool cuda_available = torch::cuda::is_available();
        std::cout << "LibTorch CUDA可用: " << (cuda_available ? "是" : "否") << std::endl;
        
        if (cuda_available) {
            std::cout << "\nCUDA可用，执行测试...\n";
            
            // 创建CUDA张量
            auto tensor = torch::ones({2, 3}, torch::kCUDA);
            std::cout << "CUDA张量:\n" << tensor << std::endl;
            
            // 执行简单运算
            auto result = tensor * 2;
            std::cout << "运算结果:\n" << result << std::endl;
            
            // 移动到CPU
            auto cpu_tensor = result.to(torch::kCPU);
            std::cout << "CPU张量:\n" << cpu_tensor << std::endl;
            
            std::cout << "\n测试成功!" << std::endl;
        } else {
            std::cout << "\nLibTorch CUDA不可用，尝试初始化CUDA...\n";
            
            // 尝试初始化CUDA
            try {
                // 尝试创建CUDA设备
                torch::Device device(torch::kCUDA);
                std::cout << "CUDA设备创建成功\n";
                
                // 再次检查CUDA
                cuda_available = torch::cuda::is_available();
                std::cout << "LibTorch CUDA可用: " << (cuda_available ? "是" : "否") << std::endl;
            } catch (const std::exception& e) {
                std::cerr << "CUDA初始化失败: " << e.what() << std::endl;
            }
        }
        
        std::cout << "\n测试完成!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "未知错误" << std::endl;
        return 1;
    }
}