#ifndef MOCK_TORCH_H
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
        std::vector<float> data;
        std::vector<int> shape;
        
        Tensor() : data(), shape() {}
        Tensor(std::vector<float> d, std::vector<int> s) : data(std::move(d)), shape(std::move(s)) {}
        
        auto sizes() const { 
            std::cout << "形状: (";
            for (size_t i = 0; i < shape.size(); ++i) {
                std::cout << shape[i];
                if (i < shape.size() - 1) std::cout << ", ";
            }
            std::cout << ")" << std::endl;
            return shape;
        }
        
        friend std::ostream& operator<<(std::ostream& os, const Tensor& tensor) {
            os << "模拟张量:\n[";
            size_t total = tensor.data.size();
            size_t cols = tensor.shape.back();
            size_t rows = tensor.shape.size() > 1 ? tensor.shape[0] : 1;
            
            for (size_t i = 0; i < total; ++i) {
                os << tensor.data[i];
                if (i < total - 1) {
                    if ((i + 1) % cols == 0 && i < total - 1) {
                        os << "],\n[";
                    } else {
                        os << ", ";
                    }
                }
            }
            os << "]" << std::endl;
            return os;
        }
    };
    
    // 模拟函数 - 使用C++23的std::span
    // 处理初始化列表的重载函数
    inline Tensor rand(const std::initializer_list<int> size) {
        std::vector<int> shape(size.begin(), size.end());
        int total = 1;
        for (int s : shape) total *= s;
        std::vector<float> data(total);
        for (int i = 0; i < total; ++i) data[i] = (float)(i + 1) / total;
        return Tensor(std::move(data), std::move(shape));
    }
    
    inline Tensor ones(const std::initializer_list<int> size) {
        std::vector<int> shape(size.begin(), size.end());
        int total = 1;
        for (int s : shape) total *= s;
        std::vector<float> data(total, 1.0f);
        return Tensor(std::move(data), std::move(shape));
    }
    
    // 保持原有的std::span版本以兼容其他可能的调用方式
    inline Tensor rand(const std::span<const int> size) {
        std::vector<int> shape(size.begin(), size.end());
        int total = 1;
        for (int s : shape) total *= s;
        std::vector<float> data(total);
        for (int i = 0; i < total; ++i) data[i] = (float)(i + 1) / total;
        return Tensor(std::move(data), std::move(shape));
    }
    
    inline Tensor ones(const std::span<const int> size) {
        std::vector<int> shape(size.begin(), size.end());
        int total = 1;
        for (int s : shape) total *= s;
        std::vector<float> data(total, 1.0f);
        return Tensor(std::move(data), std::move(shape));
    }
    
    inline Tensor tensor(const std::span<const std::span<const float>> data) {
        std::vector<float> flat_data;
        for (const auto& row : data) {
            for (float val : row) {
                flat_data.push_back(val);
            }
        }
        std::vector<int> shape = { (int)data.size(), (int)data[0].size() };
        return Tensor(std::move(flat_data), std::move(shape));
    }
    
    // 模拟CUDA
    namespace cuda {
        inline bool is_available() { return false; }
        inline int device_count() { return 0; }
    }
    
    // 模拟版本宏
    #define TORCH_VERSION 10101
    #define TORCH_VERSION_MAJOR 2
    #define TORCH_VERSION_MINOR 1
    #define TORCH_VERSION_PATCH 0
}

#endif // MOCK_TORCH_H