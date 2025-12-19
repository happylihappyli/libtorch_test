#include <torch/torch.h>
#include <cuda_runtime.h>
#include <iostream>
#include <exception>
#include <fstream>
#include <chrono>
#include <filesystem>

// 错误日志函数
void logError(const std::string& message) {
    try {
        std::ofstream logFile("gpu_error_log.txt", std::ios::app);
        if (logFile.is_open()) {
            auto now = std::chrono::system_clock::now();
            auto time_t_now = std::chrono::system_clock::to_time_t(now);
            logFile << "[" << time_t_now << "] " 
                    << message << std::endl;
            logFile.close();
        }
        std::cerr << message << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "日志记录错误: " << e.what() << std::endl;
    } catch (...) {
        std::cerr << "日志记录未知错误" << std::endl;
    }
}

int main() {
    try {
        // 开始日志记录
        logError("=== GPU测试程序启动 ===");
        
        std::cout << "=== GPU详细测试 ===\n";
        logError("输出测试 - 程序启动");
        
        // 检查CUDA Runtime版本
        int cuda_version;
        cudaRuntimeGetVersion(&cuda_version);
        std::cout << "CUDA Runtime版本: " << cuda_version / 1000 << "." << (cuda_version % 1000) / 10 << std::endl;
        logError("CUDA Runtime版本: " + std::to_string(cuda_version / 1000) + "." + std::to_string((cuda_version % 1000) / 10));
        
        // 检查GPU数量
        int gpu_count;
        cudaGetDeviceCount(&gpu_count);
        std::cout << "GPU数量: " << gpu_count << std::endl;
        logError("GPU数量: " + std::to_string(gpu_count));
        
        // 遍历所有GPU
        for (int i = 0; i < gpu_count; ++i) {
            cudaDeviceProp prop;
            cudaGetDeviceProperties(&prop, i);
            std::cout << "GPU " << i << ": " << prop.name << std::endl;
            logError("GPU " + std::to_string(i) + ": " + std::string(prop.name));
        }
        
        // 创建CUDA张量
        std::cout << "创建CUDA张量...\n";
        logError("创建CUDA张量");
        
        // 直接使用CUDA Runtime创建设备指针
        float* d_data;
        cudaMalloc(&d_data, 6 * sizeof(float));
        float h_data[6] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
        cudaMemcpy(d_data, h_data, 6 * sizeof(float), cudaMemcpyHostToDevice);
        
        // 使用CUDA Runtime执行简单操作
        float h_result[6];
        cudaMemcpy(h_result, d_data, 6 * sizeof(float), cudaMemcpyDeviceToHost);
        
        std::cout << "CUDA操作结果: ";
        for (int i = 0; i < 6; ++i) {
            std::cout << h_result[i] << " ";
        }
        std::cout << std::endl;
        
        // 释放CUDA内存
        cudaFree(d_data);
        
        // 检查LibTorch CUDA
        std::cout << "\n检查LibTorch CUDA...\n";
        logError("检查LibTorch CUDA");
        
        bool cuda_available = torch::cuda::is_available();
        std::cout << "LibTorch CUDA可用: " << (cuda_available ? "是" : "否") << std::endl;
        logError("LibTorch CUDA可用: " + std::string(cuda_available ? "是" : "否"));
        
        // 尝试创建LibTorch CUDA张量
        if (cuda_available) {
            torch::Device device(torch::kCUDA);
            auto options = torch::TensorOptions().dtype(torch::kFloat32).device(device);
            auto tensor = torch::ones({2, 3}, options);
            std::cout << "LibTorch CUDA张量:\n" << tensor << std::endl;
        } else {
            std::cout << "LibTorch CUDA不可用，尝试手动初始化...\n";
            logError("LibTorch CUDA不可用，尝试手动初始化");
            
            // 手动初始化CUDA
            cudaSetDevice(0);
            cuda_available = torch::cuda::is_available();
            std::cout << "手动初始化后LibTorch CUDA可用: " << (cuda_available ? "是" : "否") << std::endl;
            logError("手动初始化后LibTorch CUDA可用: " + std::string(cuda_available ? "是" : "否"));
        }
        
        std::cout << "\n测试完成!\n";
        logError("测试完成");
        
        return 0;
    } catch (const std::exception& e) {
        logError(std::string("异常捕获: ") + e.what());
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        logError("未知异常");
        std::cerr << "未知错误" << std::endl;
        return 1;
    }
}
