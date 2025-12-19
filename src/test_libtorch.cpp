#include <torch/torch.h>
#include <iostream>
#include <vector>
#include <memory>
#include <chrono>

// 测试C++17和libtorch的基本功能
// 使用UTF-8+BOM编码

int main() {
    // 开始时间记录
    const auto start_time = std::chrono::high_resolution_clock::now();
    
    std::cout << "=== C++23 + LibTorch 测试开始 ===" << std::endl;
    
    try {
        // 测试1: 创建和操作张量
        std::cout << "\n1. 测试张量创建和基本操作:" << std::endl;
        
        // 创建2x3的张量，填充随机值
        auto tensor = torch::rand({2, 3});
        std::cout << "随机张量形状: " << tensor.sizes() << std::endl;
        std::cout << "随机张量内容:\n" << tensor << std::endl;
        
        // 创建特定值的张量
        auto ones_tensor = torch::ones({3, 3}, torch::dtype(torch::kFloat32));
        std::cout << "\n全1张量:\n" << ones_tensor << std::endl;
        
        // 测试2: 张量运算
        std::cout << "\n2. 测试张量运算:" << std::endl;
        
        auto a = torch::tensor({{1.0f, 2.0f}, {3.0f, 4.0f}});
        auto b = torch::tensor({{5.0f, 6.0f}, {7.0f, 8.0f}});
        
        std::cout << "张量a:\n" << a << std::endl;
        std::cout << "张量b:\n" << b << std::endl;
        
        // 矩阵乘法
        auto c = torch::matmul(a, b);
        std::cout << "a * b (矩阵乘法):\n" << c << std::endl;
        
        // 元素级乘法
        auto elementwise = a * b;
        std::cout << "a * b (元素级乘法):\n" << elementwise << std::endl;
        
        // 测试3: 梯度计算
        std::cout << "\n3. 测试梯度计算:" << std::endl;
        
        // 启用梯度计算
        torch::Tensor x = torch::ones(1, torch::requires_grad(true));
        torch::Tensor y = x * x * 2 + x + 1;
        y.backward();
        
        std::cout << "x = " << x << std::endl;
        std::cout << "y = 2*x² + x + 1 = " << y << std::endl;
        std::cout << "dy/dx = " << x.grad() << std::endl;
        
        // 测试4: 使用C++23兼容的输出方式
        std::cout << "\n4. 测试C++23特性:" << std::endl;
        
        // 使用C++23的format功能
        std::cout << "当前时间: " << std::format("{:%Y-%m-%d %H:%M:%S}", std::chrono::system_clock::now()) << std::endl;
        
        // 测试5: 设备测试
        std::cout << "\n5. 测试设备信息:" << std::endl;
        
        if (torch::cuda::is_available()) {
            std::cout << "CUDA 可用!" << std::endl;
            std::cout << "CUDA 设备数量: " << torch::cuda::device_count() << std::endl;
            
            // 尝试在GPU上执行操作
            auto gpu_a = torch::rand({2, 3}, torch::device(torch::kCUDA));
            auto gpu_b = torch::rand({3, 2}, torch::device(torch::kCUDA));
            
            std::cout << "GPU 随机张量形状: " << gpu_a.sizes() << std::endl;
            std::cout << "GPU 随机张量内容:\n" << gpu_a << std::endl;
            
            // 在GPU上执行矩阵乘法
            auto gpu_c = torch::matmul(gpu_a, gpu_b);
            std::cout << "GPU a * b (矩阵乘法):\n" << gpu_c << std::endl;
            
            // 将结果复制回CPU
            auto cpu_result = gpu_c.to(torch::device(torch::kCPU));
            std::cout << "结果复制到CPU:\n" << cpu_result << std::endl;
        } else {
            std::cout << "CUDA 不可用，使用CPU计算" << std::endl;
        }
        
        // 结束时间记录
        const auto end_time = std::chrono::high_resolution_clock::now();
        const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        
        std::cout << "\n=== 测试完成 ===" << std::endl;
        std::cout << "总耗时: " << duration.count() << " 毫秒" << std::endl;
        std::cout << "LibTorch 版本: " << TORCH_VERSION << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
}