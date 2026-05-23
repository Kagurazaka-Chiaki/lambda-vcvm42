# lambda-vcvm42

lambda-vcvm42 是一个使用 C++23 编写的小型编译器项目，目标语言类似 VC。当前编译流程会读取 `.vc` 源文件，完成词法/语法分析、语义检查、AST 到 IR 的 lowering、IR pass 处理，并输出可由 Jasmin 汇编为 JVM 字节码的 `.j` 文件。


## 当前状态

- 前端：scanner、parser、AST 和语义检查器。
- IR：IR 节点、IR builder 和 pass manager。
- 后端：暂时使用 Jasmin/JVM 代码生成。
- 运行时：`runtime/jvm` 下提供少量 JVM 支持运行时。
- VM 后端：命令行选项已预留，但尚未实现。


## 示例：gcd.vc

下面是一个递归求最大公约数的 VC 示例：

```c
int i;
int j;

int gcd(int a, int b) {
  if (b == 0)
    return a;
  else
    return gcd(b, a - (a / b) * b);
}

int main() {
  i = getInt();
  j = getInt();
  putIntLn(gcd(i, j));
  return 0;
}
```

编译并运行：

gcd(1836311903, 1134903170) = 1

```powershell
python run.py tests/sample/programs/gcd.vc
1
```

也可以使用辅助脚本完成“编译、Jasmin 汇编、运行 JVM 程序”的完整流程：

```powershell
python run.py merge_sort.vc
```

辅助脚本会自动查找 `evc.exe`、本地 `third_party/jasmin-2.4/jasmin.jar` 和 `runtime/jvm/EVC/lang/System.java`。推荐显式设置 `JASMIN_JAR` 指向你本机下载的 Jasmin：

```powershell
$env:EVC_EXE="path\to\evc.exe"
$env:JASMIN_JAR="path\to\jasmin.jar"
$env:EVC_RUNTIME_SYSTEM="path\to\System.java"
```


## 项目结构

```text
src/
  cli/                 命令行入口和参数解析
  frontend/            scanner、parser 和 AST
  sema/                语义检查器和类型系统
  ir/                  IR 节点、builder 和 pass
  backend/jasmin/      Jasmin 后端
  backend/vm/          VM 后端占位实现
  support/             诊断和源码工具
  vm/runtime/          原生 VM 运行时占位实现
runtime/jvm/           生成代码使用的 JVM 运行时类
tests/                 单元测试和集成测试
third_party/           第三方测试/运行工具
```


## 环境要求

- CMake 3.31 或更新版本。
- 支持 C++23 的编译器。
- Windows 下可使用项目提供的 Visual Studio 2026 preset，或 `clang-cl` + Ninja preset。
- Java JDK，用于汇编并运行 Jasmin 输出。
- `third_party/doctest`，用于单元测试。
- Jasmin 2.4，用于把生成的 `.j` 文件汇编为 JVM `.class` 文件。Jasmin 不随本仓库分发，请自行下载并通过 `JASMIN_JAR` 指定路径，或放到本地的 `third_party/jasmin-2.4/jasmin.jar`。

如果子模块缺失，先初始化：

```powershell
git submodule update --init --recursive
```

Jasmin 可从官方 SourceForge 页面下载：

```text
https://sourceforge.net/projects/jasmin/files/jasmin/
```

## 构建

推荐的 Windows `clang-cl` 构建方式：

```powershell
cmake --preset windows-clangcl-llvmcov
cmake --build --preset windows-clangcl-llvmcov
```

Visual Studio generator 构建方式：

```powershell
cmake --preset windows-msvc-default
cmake --build --preset windows-msvc-default
```

根据不同 preset，编译器可执行文件通常位于：

```text
build/windows-clangcl-llvmcov/src/evc.exe
build/src/Debug/evc.exe
```

## 使用

将 `.vc` 文件编译为 Jasmin：

```powershell
build/windows-clangcl-llvmcov/src/evc.exe merge_sort.vc
```

该命令会在输入文件旁边生成同名 `.j` 文件。

命令行格式：

```text
evc [--backend=jasmin|vm] [--help] <file.vc>
```

`--backend=jasmin` 是默认后端。`--backend=vm` 目前会提示 VM 后端尚未实现。


## 测试

测试覆盖 scanner、parser、语义检查器、IR builder、Jasmin 后端和 CLI 基础流程。仓库仅保留 `tests/sample/` 下的最小原创样例；`tests/fixtures/` 会被忽略，可在本机放置额外私有测试数据。涉及 JVM 汇编/运行的集成测试还需要本机存在 `third_party/jasmin-2.4/jasmin.jar`。
