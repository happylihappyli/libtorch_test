#include <torch/torch.h>
#include <iostream>
#include <exception>
#include <fstream>
#include <chrono>

// 错误日志函数
void logError(const std::string& message) {
    try {
        std::ofstream logFile("error_log.txt", std::ios::app);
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
        
        std::cout << "=== 安全LibTorch测试 ===" << std::endl;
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
        
        // 选择设备
        torch::Device device(cuda_available ? torch::kCUDA : torch::kCPU);
        std::cout << "使用设备: " << (cuda_available ? "CUDA" : "CPU") << std::endl;
        logError("使用设备: " + std::string(cuda_available ? "CUDA" : "CPU"));
        
        // 创建张量
        std::cout << "创建张量..." << std::endl;
        logError("创建张量");
        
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
        if (cuda_available) {
            auto cpu_tensor = tensor.cpu();
            std::cout << "移动到CPU的张量:\n" << cpu_tensor << std::endl;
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