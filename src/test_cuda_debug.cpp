#include <torch/torch.h>
#include <cuda_runtime.h>
#include <iostream>
#include <exception>
#include <fstream>
#include <chrono>
#include <filesystem>
#include <windows.h>

// 错误日志函数
void logError(const std::string& message) {
    try {
        std::ofstream logFile("cuda_debug_log.txt", std::ios::app);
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
        logError("=== CUDA调试程序启动 ===");
        
        std::cout << "=== CUDA详细调试 ===\n";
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
        
        // 检查LibTorch CUDA库加载
        std::cout << "\n检查LibTorch CUDA库加载...\n";
        logError("检查LibTorch CUDA库加载");
        
        // 尝试手动加载torch_cuda.dll
        HMODULE torch_cuda_module = LoadLibraryA("torch_cuda.dll");
        if (torch_cuda_module) {
            std::cout << "torch_cuda.dll 加载成功\n";
            logError("torch_cuda.dll 加载成功");
            FreeLibrary(torch_cuda_module);
        } else {
            DWORD error = GetLastError();
            std::cout << "torch_cuda.dll 加载失败，错误码: " << error << std::endl;
            logError("torch_cuda.dll 加载失败，错误码: " + std::to_string(error));
        }
        
        // 尝试手动加载c10_cuda.dll
        HMODULE c10_cuda_module = LoadLibraryA("c10_cuda.dll");
        if (c10_cuda_module) {
            std::cout << "c10_cuda.dll 加载成功\n";
            logError("c10_cuda.dll 加载成功");
            FreeLibrary(c10_cuda_module);
        } else {
            DWORD error = GetLastError();
            std::cout << "c10_cuda.dll 加载失败，错误码: " << error << std::endl;
            logError("c10_cuda.dll 加载失败，错误码: " + std::to_string(error));
        }
        
        // 检查LibTorch CUDA
        std::cout << "\n检查LibTorch CUDA...\n";
        logError("检查LibTorch CUDA");
        
        bool cuda_available = torch::cuda::is_available();
        std::cout << "LibTorch CUDA可用: " << (cuda_available ? "是" : "否") << std::endl;
        logError("LibTorch CUDA可用: " + std::string(cuda_available ? "是" : "否"));
        
        // 尝试获取LibTorch CUDA错误
        std::cout << "\n尝试获取LibTorch CUDA错误...\n";
        logError("尝试获取LibTorch CUDA错误");
        
        try {
            // 尝试创建CUDA设备
            torch::Device device(torch::kCUDA);
            std::cout << "创建CUDA设备成功\n";
            logError("创建CUDA设备成功");
        } catch (const std::exception& e) {
            std::cout << "创建CUDA设备失败: " << e.what() << std::endl;
            logError("创建CUDA设备失败: " + std::string(e.what()));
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
