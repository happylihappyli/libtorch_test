# -*- coding: utf-8 -*-
"""
SConstruct - C++23 LibTorch项目编译配置
使用Clang编译器
"""

import os
import sys
import time
from datetime import datetime

# 显示编译开始时间
print(f"=== SCons编译开始: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')} ===")

# 定义所有源文件和目标文件
sources = {
    "test_basic": "src/test_basic.cpp",
    "test_minimal": "src/test_minimal.cpp",
    "test_simple": "src/test_simple.cpp",
    "test_safe": "src/test_safe.cpp",
    "test_mock": "src/test_mock.cpp",
    "test_cuda": "src/test_cuda.cpp",
    "test_gpu": "src/test_gpu.cpp",
    "test_cuda_debug": "src/test_cuda_debug.cpp",
    "test_cuda_simple": "src/test_cuda_simple.cpp",
    "test_cuda_final": "src/test_cuda_final.cpp"
}

# 源文件参数解析 - 允许从命令行指定要编译的源文件
target_source = None
for arg in sys.argv[1:]:
    if arg.startswith('target='):
        target_source = arg.split('=')[1]
        break

if target_source:
    # 如果参数包含路径，直接使用
    if os.path.exists(target_source):
        source_file = target_source
        target_name = os.path.splitext(os.path.basename(target_source))[0] + ".exe"
    # 否则，在预定义的源文件中查找
    elif target_source in sources:
        source_file = sources[target_source]
        target_name = target_source + ".exe"
    # 如果参数是文件的一部分，尝试匹配
    else:
        for key, value in sources.items():
            if target_source in value:
                source_file = value
                target_name = key + ".exe"
                break
        else:
            # 默认值
            print(f"未找到匹配的源文件，使用默认: {sources['test_simple']}")
            source_file = sources["test_simple"]
            target_name = "test_simple.exe"
else:
    # 默认值
    source_file = sources["test_simple"]
    target_name = "test_simple.exe"

print("使用Clang编译器")

# 检查LibTorch是否存在
libtorch_paths = [
    "D:/Code/libtorch-win-shared-with-deps-debug-2.3.0+cu118/libtorch"  # 用户提供的路径
]

libtorch_include = []
libtorch_lib = []
has_libtorch = False

for path in libtorch_paths:
    # 检查包含头文件是否存在 - 支持多种路径结构
    possible_torch_paths = [
        os.path.join(path, "include/torch/torch.h"),
        os.path.join(path, "include/torch/csrc/api/include/torch/torch.h"),
        os.path.join(path, "torch/csrc/api/include/torch/torch.h"),
    ]
    
    torch_header_path = None
    for torch_path in possible_torch_paths:
        if os.path.exists(torch_path):
            torch_header_path = torch_path
            break
    
    # 如果直接路径找不到，递归搜索
    if not torch_header_path:
        for root, dirs, files in os.walk(path):
            if "torch.h" in files:
                torch_header_path = os.path.join(root, "torch.h")
                break
    
    if torch_header_path:
        # 设置包含路径为包含torch目录的上级目录
        # torch.h位于: path/include/torch/csrc/api/include/torch/torch.h
        # 所以包含路径应该是: path/include/torch/csrc/api/include
        torch_include_dir = os.path.join(path, "include", "torch", "csrc", "api", "include")
        # 同时添加根目录，以便其他子目录可以使用
        torch_root_include_dir = os.path.join(path, "include")
        libtorch_include = [torch_include_dir, torch_root_include_dir]
        # 设置库路径为根目录的lib
        lib_path = os.path.join(path, "lib")
        if os.path.exists(lib_path):
            libtorch_lib = [lib_path]
        else:
            # 尝试查找包含.cu文件的目录
            libtorch_lib = []
            for root, dirs, files in os.walk(path):
                if any(f.endswith('.lib') for f in files):
                    libtorch_lib.append(root)
                    break
        has_libtorch = True
        print(f"找到LibTorch: {path}")
        print(f"torch.h路径: {torch_header_path}")
        print(f"包含路径: {libtorch_include}")
        print(f"库路径: {libtorch_lib}")
        break

if not has_libtorch:
    print("警告: 未找到LibTorch，将创建模拟测试")

# 检查CUDA是否可用
cuda_available = False
cuda_version = "Unknown"

# 使用nvidia-smi检查CUDA
import subprocess
try:
    # 在Windows上使用nvidia-smi检查CUDA版本
    result = subprocess.run(
        ["nvidia-smi", "--query-gpu=driver_version,cuda_version", "--format=csv,noheader,nounits"], 
        capture_output=True, text=True, timeout=10, shell=True
    )
    if result.returncode == 0 and result.stdout.strip():
        cuda_info = result.stdout.strip().split(", ")
        cuda_version = cuda_info[1] if len(cuda_info) > 1 else "Unknown"
        cuda_available = True
        print(f"检测到CUDA版本: {cuda_version}")
        print(f"驱动版本: {cuda_info[0] if len(cuda_info) > 0 else 'Unknown'}")
    else:
        print("警告: nvidia-smi返回错误，尝试其他方法检测CUDA")
        # 尝试检测CUDA工具包
        cuda_path_env = os.environ.get("CUDA_PATH", "")
        if cuda_path_env and os.path.exists(cuda_path_env):
            cuda_available = True
            print(f"通过环境变量找到CUDA: {cuda_path_env}")
        else:
            # 检查常见的CUDA安装路径
            cuda_paths = [
                "C:/Program Files/NVIDIA GPU Computing Toolkit/CUDA/v12.5",
                "C:/Program Files/NVIDIA GPU Computing Toolkit/CUDA/v12.4",
                "C:/Program Files/NVIDIA GPU Computing Toolkit/CUDA/v12.3",
                "C:/Program Files/NVIDIA GPU Computing Toolkit/CUDA/v12.2",
                "C:/Program Files/NVIDIA GPU Computing Toolkit/CUDA/v12.1",
                "C:/Program Files/NVIDIA GPU Computing Toolkit/CUDA/v12.0",
            ]
            for cuda_path_candidate in cuda_paths:
                if os.path.exists(os.path.join(cuda_path_candidate, "bin", "nvcc.exe")):
                    cuda_available = True
                    cuda_path = cuda_path_candidate
                    print(f"找到CUDA工具包: {cuda_path}")
                    break
except Exception as e:
    print(f"警告: 无法检测到CUDA: {str(e)}，将禁用CUDA支持")
    cuda_available = False

# 检查CUDA编译器路径
if cuda_available:
    cuda_path = os.environ.get("CUDA_PATH", "")
    if not cuda_path:
        cuda_paths = [
            "C:/Program Files/NVIDIA GPU Computing Toolkit/CUDA/v12.5",
            "C:/Program Files/NVIDIA GPU Computing Toolkit/CUDA/v12.4",
            "C:/Program Files/NVIDIA GPU Computing Toolkit/CUDA/v12.3",
        ]
        for cuda_path_candidate in cuda_paths:
            if os.path.exists(cuda_path_candidate):
                cuda_path = cuda_path_candidate
                break
    
    if not cuda_path or not os.path.exists(cuda_path):
        cuda_available = False
        print("警告: 未找到CUDA编译器路径")

if cuda_available and cuda_path:
    print(f"CUDA路径: {cuda_path}")
else:
    print("CUDA不可用，将禁用GPU支持")

# 查找Clang编译器路径
clang_paths = [
    "C:/Program Files/LLVM/bin/clang++.exe",
    "C:/Program Files/LLVM/bin/clang.exe",
    "C:/Program Files (x86)/LLVM/bin/clang++.exe",
    "C:/Program Files (x86)/LLVM/bin/clang.exe",
    "clang++.exe",
    "clang.exe"
]

clang_cxx = None
clang_cc = None

for clang_path in clang_paths:
    if os.path.exists(clang_path):
        if clang_path.endswith("clang++.exe"):
            clang_cxx = clang_path
            # 构造clang.exe的路径
            clang_cc_path = clang_path.replace("clang++.exe", "clang.exe")
            if os.path.exists(clang_cc_path):
                clang_cc = clang_cc_path
            else:
                clang_cc = clang_path  # 如果找不到clang.exe，使用clang++.exe作为CC
            break
        elif clang_path.endswith("clang.exe"):
            if clang_cxx is None:  # 只有在没有找到clang++.exe时才使用clang.exe作为C++编译器
                clang_cxx = clang_path
                clang_cc = clang_path
                break

if clang_cxx is None:
    print("错误: 未找到Clang编译器，请确保已安装LLVM/Clang")
    Exit(1)

# 如果只找到了clang++.exe，让clang_cc也使用clang++.exe
if clang_cc is None:
    clang_cc = clang_cxx

print(f"使用Clang++: {clang_cxx}")
print(f"使用Clang: {clang_cc}")

# 强制设置环境变量中的编译器路径
os.environ['CC'] = clang_cc
os.environ['CXX'] = clang_cxx
os.environ['AR'] = 'llvm-ar'
os.environ['LD'] = clang_cxx

# 强制使用Unix风格的编译器设置
os.environ['HOST_OS'] = 'posix'
os.environ['BUILD_OS'] = 'posix'
os.environ['TARGET_OS'] = 'posix'

# CUDA包含和库路径 - 动态检测CUDA路径
cuda_include_path = [f"{cuda_path}/include"] if cuda_available else []
cuda_lib_path = [f"{cuda_path}/lib/x64"] if cuda_available else []

# 计算包含路径和编译命令
include_paths = " ".join([f'-I"{path.replace(chr(92), "/")}"' for path in libtorch_include + cuda_include_path])

# 计算链接参数 - 使用Clang风格
link_flags = []
for lib_path in libtorch_lib + cuda_lib_path:
    link_flags.append(f'-L"{lib_path.replace(chr(92), "/")}"')

# 添加库名称（去掉.lib扩展名）
# 只有在有LibTorch时才添加库
if "test_basic" in target_name:
    # test_basic不需要任何外部库
    lib_names = []
else:
    lib_names = ["torch", "torch_cpu", "torch_cuda", "c10", "c10_cuda"] if has_libtorch else []

for lib_name in lib_names:
    link_flags.append(f'-l{lib_name}')

# 添加基本链接选项（移除Linux特有库）
link_flags.extend(["-fcolor-diagnostics", "-lcudart"])
link_flags_str = " ".join(link_flags)

# 创建构建环境
env = Environment(
    ENV=os.environ.copy(),
    # 强制使用gcc工具链但用clang替换
    Tools=['gcc', 'g++'],
    # 明确覆盖编译器
    CC=clang_cc,
    CXX=clang_cxx,
    AR='llvm-ar',
    LD=clang_cxx,
    CPPPATH=libtorch_include + cuda_include_path,
    LIBPATH=libtorch_lib + cuda_lib_path,
    LIBS=[
        "torch", "torch_cpu", "torch_cuda", "c10", "c10_cuda"
    ] if has_libtorch else [],
    # C++23编译选项
    CXXFLAGS=[
        "-std=c++23", 
        "-O2",              # 优化级别2
        "-Wall",            # 开启所有警告
        "-Wextra",          # 开启额外警告
        "-fcolor-diagnostics",  # 彩色诊断输出
        "-finput-charset=UTF-8",    # 输入编码
        "-fexec-charset=UTF-8"      # 执行编码
    ],
    # C编译选项
    CCFLAGS=[
        "-std=c++23",
        "-O2",
        "-Wall",
        "-Wextra",
        "-fcolor-diagnostics",
        "-finput-charset=UTF-8",
        "-fexec-charset=UTF-8"
    ],
    # 链接选项
    LINKFLAGS=[
        "-fcolor-diagnostics",  # 彩色诊断输出
    ],
    # 对象文件扩展名（Unix风格，因为使用Clang）
    OBJSUFFIX='.o',
    # 可执行文件扩展名
    PROGSUFFIX='.exe',
    
    # 强制Unix风格的构建命令，使用预计算的命令
    CXXCOM=f'"{clang_cxx}" -c -std=c++23 -O2 -Wall -Wextra -fcolor-diagnostics -finput-charset=UTF-8 -fexec-charset=UTF-8 {include_paths} -DTORCH_VERSION_MAJOR=2 -DTORCH_VERSION_MINOR=1 -DTORCH_VERSION_PATCH=0 -o $TARGET $SOURCES',
    CCCOM=f'"{clang_cc}" -c -std=c++23 -O2 -Wall -Wextra -fcolor-diagnostics -finput-charset=UTF-8 -fexec-charset=UTF-8 {include_paths} -DTORCH_VERSION_MAJOR=2 -DTORCH_VERSION_MINOR=1 -DTORCH_VERSION_PATCH=0 -o $TARGET $SOURCES',
    LINKCOM=f'"{clang_cxx}" $SOURCES -o $TARGET {link_flags_str}',
    
    # 强制Unix风格的文件分隔符
    OS='posix'
)

# 直接设置包含路径和库路径
# 确保路径使用正斜杠以避免路径解析问题
if cuda_available:
    # 使用正斜杠替换反斜杠并确保正确引用
    cuda_include = cuda_include_path[0].replace("\\", "/")
    cuda_lib = cuda_lib_path[0].replace("\\", "/")
    
    # 设置包含路径
    env.Append(CPPPATH=[cuda_include])
    
    # 设置库路径
    env.Append(LIBPATH=[cuda_lib])

# 设置LibTorch包含路径
for i, include_path in enumerate(libtorch_include):
    # 使用正斜杠替换反斜杠
    libtorch_include[i] = include_path.replace("\\", "/")
    
# 设置LibTorch库路径
for i, lib_path in enumerate(libtorch_lib):
    # 使用正斜杠替换反斜杠
    libtorch_lib[i] = lib_path.replace("\\", "/")

# 手动设置包含路径以确保正确引用
for include_path in libtorch_include:
    env.Append(CPPPATH=[include_path])

for lib_path in libtorch_lib:
    env.Append(LIBPATH=[lib_path])

# 输出和目标目录
obj_dir = "obj"
bin_dir = "bin"

# 确保目录存在
os.makedirs(obj_dir, exist_ok=True)
os.makedirs(bin_dir, exist_ok=True)

# 根据是否有LibTorch决定如何设置宏定义
if has_libtorch:
    defines = {
        "TORCH_VERSION_MAJOR": "2",
        "TORCH_VERSION_MINOR": "1", 
        "TORCH_VERSION_PATCH": "0"
    }
else:
    defines = {}

# 编译目标文件到obj目录
if os.path.exists(source_file):
    obj_file = env.Object(
        f"{obj_dir}/{target_name.replace('.exe', '.o')}",
        source_file,
        CPPDEFINES=defines
    )

    # 链接生成可执行文件到bin目录
    target = env.Program(
        f"{bin_dir}/{target_name}",
        [obj_file]
    )

    # 创建一个别名目标，使用更简单的名称
    simple_target_name = target_name.replace('.exe', '')
    env.Alias(simple_target_name, target)
    
    # 默认目标
    Default(target)
    
    # 添加清理目标
    env.Clean("clean", [bin_dir, obj_dir])
    
    # 如果创建了模拟文件，清理它们
    if not has_libtorch:
        env.Clean("clean", ["mock_torch.h", "mock_libtorch_test.cpp"])
else:
    print(f"错误: 源文件不存在: {source_file}")
    Exit(1)

# 显示编译完成时间
print(f"=== SCons编译完成: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')} ===")
