#!/usr/bin/env python3
"""
运行主LibTorch测试脚本
该脚本将从test目录调用根目录中的可执行文件进行测试
"""
import subprocess
import os
import sys

# 获取当前工作目录
cwd = os.getcwd()

# 运行主测试程序
exe_path = os.path.join(cwd, "bin", "test_libtorch.exe")
print(f"运行: {exe_path}")

# 检查文件是否存在
if not os.path.exists(exe_path):
    print(f"错误: 可执行文件不存在: {exe_path}")
    print("请确保已成功构建LibTorch测试")
    return 1

try:
    # 指定UTF-8编码
    result = subprocess.run([exe_path], capture_output=True, text=True, encoding='utf-8')
    print("=== 主测试输出 ===")
    print(result.stdout)
    if result.stderr:
        print("=== 错误信息 ===")
        print(result.stderr)
    print(f"=== 执行结果: {result.returncode} ===")
except UnicodeDecodeError as e:
    print(f"编码错误: {str(e)}")
    # 尝试使用latin-1编码
    try:
        result = subprocess.run([exe_path], capture_output=True, text=True, encoding='latin-1')
        print("=== 主测试输出 (latin-1编码) ===")
        print(result.stdout)
        if result.stderr:
            print("=== 错误信息 ===")
            print(result.stderr)
        print(f"=== 执行结果: {result.returncode} ===")
    except Exception as e:
        print(f"运行测试时出错: {str(e)}")
except Exception as e:
    print(f"运行测试时出错: {str(e)}")

return 0