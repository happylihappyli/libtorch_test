#include <torch/torch.h>
#include <cuda_runtime.h>
#include <iostream>
#include <exception>

int main() {
    try {
        std::cout << "=== CUDA简单测试 ===\n";
        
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
        
        // 检查LibTorch CUDA
        std::cout << "\nLibTorch CUDA可用: " << (torch::cuda::is_available() ? "是" : "否") << std::endl;
        
        if (torch::cuda::is_available()) {
            // 创建CUDA张量
            auto tensor = torch::ones({2, 3}, torch::kCUDA);
            std::cout << "CUDA张量:\n" << tensor << std::endl;
            
            // 执行简单运算
            auto result = tensor * 2;
            std::cout << "运算结果:\n" << result << std::endl;
            
            // 移动到CPU
            auto cpu_tensor = result.to(torch::kCPU);
            std::cout << "CPU张量:\n" << cpu_tensor << std::endl;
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