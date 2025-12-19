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
        std::ofstream logFile("cuda_error_log.txt", std::ios::app);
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
        logError("=== 程序启动 ===");
        
        std::cout << "=== CUDA详细测试 ===" << std::endl;
        logError("输出测试 - 程序启动");
        
        // 输出Torch版本信息
        std::cout << "Torch版本: " << TORCH_VERSION << std::endl;
        logError("Torch版本宏定义: " + std::to_string(TORCH_VERSION_MAJOR) + "." + 
                std::to_string(TORCH_VERSION_MINOR) + "." + 
                std::to_string(TORCH_VERSION_PATCH));
        
        // 检查CUDA是否可用
                bool cuda_available = torch::cuda::is_available();
                std::cout << "CUDA可用: " << (cuda_available ? "是" : "否") << std::endl;
                logError("CUDA可用: " + std::string(cuda_available ? "是" : "否"));
                
                // 显式初始化CUDA
                std::cout << "显式初始化CUDA...\n";
                logError("显式初始化CUDA");
                cudaError_t cuda_status = cudaSetDevice(0);
                if (cuda_status != cudaSuccess) {
                    std::cout << "CUDA初始化失败: " << cudaGetErrorString(cuda_status) << std::endl;
                    logError("CUDA初始化失败: " + std::string(cudaGetErrorString(cuda_status)));
                } else {
                    std::cout << "CUDA初始化成功\n";
                    logError("CUDA初始化成功");
                    // 再次检查CUDA是否可用
                    cuda_available = torch::cuda::is_available();
                    std::cout << "再次检查CUDA可用: " << (cuda_available ? "是" : "否") << std::endl;
                    logError("再次检查CUDA可用: " + std::string(cuda_available ? "是" : "否"));
                }
        
        // 检查CUDA版本
                if (cuda_available) {
                    // 使用CUDA Runtime API获取CUDA版本
                    int cuda_version;
                    cudaRuntimeGetVersion(&cuda_version);
                    std::cout << "CUDA版本: " << cuda_version / 1000 << "." << (cuda_version % 1000) / 10 << std::endl;
                    logError("CUDA版本: " + std::to_string(cuda_version / 1000) + "." + std::to_string((cuda_version % 1000) / 10));
            
            // 检查GPU数量
            int gpu_count = torch::cuda::device_count();
            std::cout << "GPU数量: " << gpu_count << std::endl;
            logError("GPU数量: " + std::to_string(gpu_count));
            
            // 遍历所有GPU
            for (int i = 0; i < gpu_count; ++i) {
                // 使用CUDA API获取GPU名称
                cudaDeviceProp prop;
                cudaGetDeviceProperties(&prop, i);
                std::cout << "GPU " << i << ": " << prop.name << std::endl;
                logError("GPU " + std::to_string(i) + ": " + std::string(prop.name));
            }
            
            // 创建CUDA张量
            std::cout << "创建CUDA张量..." << std::endl;
            logError("创建CUDA张量");
            
            torch::Device device(torch::kCUDA);
            auto options = torch::TensorOptions().dtype(torch::kFloat32).device(device);
            auto tensor = torch::ones({2, 3}, options);
            logError("张量创建成功");
            
            std::cout << "张量内容:\n" << tensor << std::endl;
            logError("张量输出完成");
            
            // 基本算术操作
            auto tensor2 = torch::ones({2, 3}, options);
            auto result = tensor + tensor2;
            std::cout << "加法结果:\n" << result << std::endl;
            
            // 移动到CPU进行显示
            auto cpu_tensor = tensor.cpu();
            std::cout << "移动到CPU的张量:\n" << cpu_tensor << std::endl;
        } else {
            // 尝试加载CUDA库
            std::cout << "尝试加载CUDA库..." << std::endl;
            logError("尝试加载CUDA库");
            
            // 检查CUDA库文件是否存在
            std::string cuda_path = "C:\\Program Files\\NVIDIA GPU Computing Toolkit\\CUDA\\v12.6\\bin\\cudart64_12.dll";
            if (std::filesystem::exists(cuda_path)) {
                std::cout << "cudart64_12.dll 存在" << std::endl;
                logError("cudart64_12.dll 存在");
            } else {
                std::cout << "cudart64_12.dll 不存在" << std::endl;
                logError("cudart64_12.dll 不存在");
            }
            
            // 检查LibTorch的CUDA库
            std::string torch_cuda_path = "D:\\Code\\libtorch-win-shared-with-deps-2.8.0+cu126\\libtorch\\lib\\torch_cuda.dll";
            if (std::filesystem::exists(torch_cuda_path)) {
                std::cout << "torch_cuda.dll 存在" << std::endl;
                logError("torch_cuda.dll 存在");
            } else {
                std::cout << "torch_cuda.dll 不存在" << std::endl;
                logError("torch_cuda.dll 不存在");
            }
        }
        
        std::cout << "测试完成!" << std::endl;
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