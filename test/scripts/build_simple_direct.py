#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
直接使用Clang编译器构建简单测试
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

def main():
    """主函数"""
    print(f"=== 直接构建开始: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')} ===")
    
    # 获取当前目录
    current_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.dirname(os.path.dirname(current_dir))
    os.chdir(project_root)
    
    # 确保目录存在
    obj_dir = "obj"
    bin_dir = "bin"
    os.makedirs(obj_dir, exist_ok=True)
    os.makedirs(bin_dir, exist_ok=True)
    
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
    source_file = "src/test_simple.cpp"
    obj_file = f"obj/test_simple.obj"
    exe_file = f"bin/test_simple.exe"
    
    # 编译命令
    compile_cmd = f"{clang_cxx} -c {source_file} -o {obj_file} -std=c++23 -O2 -Wall -Wextra -fcolor-diagnostics -finput-charset=UTF-8 -fexec-charset=UTF-8"
    
    # 链接命令
    link_cmd = f"{clang_cxx} {obj_file} -o {exe_file} -fcolor-diagnostics"
    
    # 执行编译
    if not run_command(compile_cmd, "编译源文件"):
        print("编译失败")
        return 1
    
    # 执行链接
    if not run_command(link_cmd, "链接可执行文件"):
        print("链接失败")
        return 1
    
    # 验证生成的文件
    if os.path.exists(exe_file):
        print(f"构建成功: {exe_file}")
        print(f"文件大小: {os.path.getsize(exe_file)} 字节")
    else:
        print("错误: 生成的exe文件不存在")
        return 1
    
    print(f"=== 直接构建完成: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')} ===")
    return 0

if __name__ == "__main__":
    exit(main())