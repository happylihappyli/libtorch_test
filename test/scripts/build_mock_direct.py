#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
直接使用Clang编译器构建模拟LibTorch测试
避免SCons工具链检测问题
"""

import os
import subprocess
import time
from datetime import datetime

def run_command(cmd, description, cwd=None):
    """运行命令并返回结果"""
    print(f"=== {description} ===")
    print(f"运行命令: {cmd}")
    
    try:
        result = subprocess.run(
            cmd, 
            shell=True, 
            capture_output=True, 
            text=True, 
            cwd=cwd,
            encoding='utf-8'
        )
        
        if result.stdout:
            print("=== 标准输出 ===")
            print(result.stdout)
        
        if result.stderr:
            print("=== 错误输出 ===")
            print(result.stderr)
        
        print(f"=== 执行结果: {result.returncode} ===")
        return result.returncode == 0
        
    except Exception as e:
        print(f"执行命令时发生异常: {e}")
        return False

def create_mock_files():
    """创建模拟的LibTorch文件"""
    # 创建模拟的LibTorch头文件
    mock_header = """#ifndef MOCK_TORCH_H
#define MOCK_TORCH_H

#include <iostream>
#include <vector>
#include <memory>
#include <span>
#include <format>

// 模拟的LibTorch头文件
namespace torch {
    // 模拟张量类
    class Tensor {
    public:
        std::vector<int> data;
        
        Tensor() : data() {}
        Tensor(std::vector<int> d) : data(std::move(d)) {}
        
        auto sizes() const { 
            std::cout << "形状: (" << data.size() << ")" << std::endl;
            return data.size();
        }
        
        friend std::ostream& operator<<(std::ostream& os, const Tensor& tensor) {
            os << "模拟张量: [";
            for (size_t i = 0; i < tensor.data.size(); ++i) {
                os << tensor.data[i];
                if (i < tensor.data.size() - 1) os << ", ";
            }
            os << "]";
            return os;
        }
    };
    
    // 模拟函数 - 使用C++23的std::span
    inline Tensor rand(const std::span<const int> size) {
        int total = 1;
        for (int s : size) total *= s;
        std::vector<int> data(total);
        for (int i = 0; i < total; ++i) data[i] = i + 1;
        return Tensor(std::move(data));
    }
    
    inline Tensor ones(const std::span<const int> size) {
        int total = 1;
        for (int s : size) total *= s;
        return Tensor(std::vector<int>(total, 1));
    }
    
    inline Tensor tensor(const std::span<const std::span<const float>> data) {
        std::vector<int> flat_data;
        for (const auto& row : data) {
            for (float val : row) {
                flat_data.push_back(static_cast<int>(val));
            }
        }
        return Tensor(std::move(flat_data));
    }
    
    // 模拟CUDA
    namespace cuda {
        inline bool is_available() { return false; }
        inline int device_count() { return 0; }
    }
    
    // 模拟版本宏
    #define TORCH_VERSION 10101
}

#endif // MOCK_TORCH_H
"""
    
    # 创建模拟的LibTorch测试代码
    mock_test = """#include <format>
#include "mock_torch.h"
#include <iostream>
#include <chrono>

// 模拟的LibTorch测试代码 - C++23版本
int main() {
    auto start_time = std::chrono::high_resolution_clock::now();
    
    std::cout << std::format("=== 模拟LibTorch测试开始 ===\\n") << std::endl;
    
    try {
        // 测试1: 创建和操作张量
        std::cout << std::format("\\n1. 测试张量创建和基本操作:\\n") << std::endl;
        
        auto tensor = torch::rand({2, 3});
        std::cout << "随机张量形状: ";
        tensor.sizes();
        std::cout << std::format("随机张量内容:\\n{}\\n", tensor) << std::endl;
        
        auto ones_tensor = torch::ones({3, 3});
        std::cout << std::format("\\n全1张量:\\n{}\\n", ones_tensor) << std::endl;
        
        // 测试2: 张量运算
        std::cout << std::format("\\n2. 测试张量运算:\\n") << std::endl;
        
        auto a = torch::tensor({{1.0f, 2.0f}, {3.0f, 4.0f}});
        auto b = torch::tensor({{5.0f, 6.0f}, {7.0f, 8.0f}});
        
        std::cout << std::format("张量a:\\n{}\\n", a) << std::endl;
        std::cout << std::format("张量b:\\n{}\\n", b) << std::endl;
        std::cout << "注意: 这是模拟实现，实际功能受限" << std::endl;
        
        // 测试3: 设备测试
        std::cout << std::format("\\n3. 测试设备信息:\\n") << std::endl;
        
        if (torch::cuda::is_available()) {
            std::cout << "CUDA 可用!" << std::endl;
            std::cout << "CUDA 设备数量: " << torch::cuda::device_count() << std::endl;
        } else {
            std::cout << "CUDA 不可用，使用CPU计算" << std::endl;
        }
        
        // 结束时间记录
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        
        std::cout << std::format("\\n=== 测试完成 ===\\n") << std::endl;
        std::cout << std::format("总耗时: {} 毫秒\\n", duration.count()) << std::endl;
        std::cout << std::format("LibTorch 版本: {} (模拟)\\n", TORCH_VERSION) << std::endl;
        std::cout << "这是模拟实现，需要安装真正的LibTorch来获得完整功能" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << std::format("错误: {}\\n", e.what()) << std::endl;
        return 1;
    }
}
"""
    
    # 写入文件到src目录
    with open("src/mock_torch.h", "w", encoding="utf-8") as f:
        f.write(mock_header)
    
    with open("src/test_mock_libtorch.cpp", "w", encoding="utf-8") as f:
        f.write(mock_test)

def main():
    """主函数"""
    print(f"=== 直接构建模拟LibTorch测试开始: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')} ===")
    
    # 获取当前目录
    current_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.dirname(os.path.dirname(current_dir))
    os.chdir(project_root)
    
    # 确保目录存在
    obj_dir = "obj"
    bin_dir = "bin"
    os.makedirs(obj_dir, exist_ok=True)
    os.makedirs(bin_dir, exist_ok=True)
    
    # 创建模拟文件
    print("创建模拟LibTorch文件...")
    create_mock_files()
    
    # 查找Clang编译器
    clang_paths = [
        r'"C:/Program Files/LLVM/bin/clang++.exe"',
        r'"C:/Program Files/LLVM/bin/clang.exe"',
        r'"C:/Program Files (x86)/LLVM/bin/clang++.exe"',
        r'"C:/Program Files (x86)/LLVM/bin/clang.exe"',
        "clang++.exe",
        "clang.exe"
    ]
    
    clang_cxx = None
    for clang_path in clang_paths:
        if clang_path.startswith('"'):
            # 处理带引号的路径
            actual_path = clang_path.strip('"')
            if os.path.exists(actual_path):
                clang_cxx = clang_path
                break
        else:
            # 处理不带引号的路径
            if os.path.exists(clang_path):
                clang_cxx = clang_path
                break
    
    if clang_cxx is None:
        print("错误: 未找到Clang编译器")
        return 1
    
    print(f"使用编译器: {clang_cxx}")
    
    # 编译命令
    source_file = "src/test_mock_libtorch.cpp"
    obj_file = f"obj/test_mock_libtorch.obj"
    exe_file = f"bin/test_mock_libtorch.exe"
    
    # 编译命令
    compile_cmd = f"{clang_cxx} -c {source_file} -o {obj_file} -std=c++23 -O2 -Wall -Wextra -fcolor-diagnostics -finput-charset=UTF-8 -fexec-charset=UTF-8"
    
    # 链接命令
    link_cmd = f"{clang_cxx} {obj_file} -o {exe_file} -fcolor-diagnostics"
    
    # 执行编译
    if not run_command(compile_cmd, "编译模拟LibTorch源文件"):
        print("编译失败")
        return 1
    
    # 执行链接
    if not run_command(link_cmd, "链接模拟LibTorch可执行文件"):
        print("链接失败")
        return 1
    
    # 验证生成的文件
    if os.path.exists(exe_file):
        print(f"构建成功: {exe_file}")
        print(f"文件大小: {os.path.getsize(exe_file)} 字节")
    else:
        print("错误: 生成的exe文件不存在")
        return 1
    
    print(f"=== 直接构建模拟LibTorch测试完成: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')} ===")
    return 0

if __name__ == "__main__":
    exit(main())