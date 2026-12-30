# Console-Kit

Console-Kit 是一个用 C++ 和 Python 混合开发的伪终端，在 Windows 上提供一套带本地账号体系的命令行环境。C++ 负责终端交互与命令分发，Python 负责用户数据的 JSON 读写与密码校验。当前版本 0.1.1（构建日期 2026.12.27），已跑通注册、登录、`cd` 切换目录和几个基础命令。

## 版本记录

| 版本 | 构建日期 | 更新内容 | 状态 |
| :-- | :-- | :-- | :-- |
| console-kit 0.1.0 | 2026.12.26 | 基础注册登录系统与基础命令 | 已发布 |
| console-kit 0.1.1 | 2026.12.27 | 新增可用的 `cd` 指令 | 已发布 |
| console-kit 0.1.2 | 2026.12.28 | 新增 `ls` 指令 | 跳过的版本 |
| console-kit 0.1.3 | 2026.12.30 | 使 `ls` 指令可用，新增可用的 `cat`指令 | 当前版本 |

## 功能特性

- 首次启动自动检测本地用户数据，没有数据时直接进入注册流程
- 本地登录校验，密码连续输入错误有次数限制
- 密码采用随机盐 + 哈希存储，配置文件里不出现明文
- C++ 负责终端交互与命令分发，Python 负责 JSON 读写与密码校验
- 动态提示符，格式为 `用户名@主机名:路径$`，家目录折叠为 `~`
- `cd` 支持相对路径、绝对路径、`~` 和 `..`，含空格的路径用引号包裹
- 启动时打印 Logo：打字机效果出现，颜色按绿、黄、红闪三次后淡出

## 环境要求

| 项目 | 要求 |
| :-- | :-- |
| 操作系统 | Windows 10 / 11 |
| C++ 编译器 | 支持 C++17 的编译器，MinGW `g++` 或 MSVC 均可 |
| Python | 3.8 及以上，仅使用标准库 |
| Python 环境变量 | `python.exe` 所在目录需在系统 Path 内，否则 C++ 侧调用不到 |
| 终端 | PowerShell 或 Cmd |

## 编译与运行

在项目根目录 `console-kit` 下执行下面任意一条命令，编译成功后会直接启动程序。

PowerShell：

```powershell
g++ -std=c++17 src\cpp\main.cpp -o src\cpp\main.exe; if ($LASTEXITCODE -eq 0) { .\src\cpp\main.exe }
```

Cmd：

```bat
g++ -std=c++17 src\cpp\main.cpp -o src\cpp\main.exe & src\cpp\main.exe
```

命令分两步：先把 `src\cpp\main.cpp` 编译成 `src\cpp\main.exe`，编译返回码为 0 时再运行。修改源码后需要重新执行一次编译，否则运行的还是旧的 exe。

## 使用流程

### 首次启动：注册

程序检测不到本地用户数据时会进入注册流程，依次输入昵称、密码和确认密码：

```text
Register
User name: Xyc_nyan
password: ******
Confirm password: ******
```

输入的密码会以星号回显，不会出现在屏幕上。注册完成后信息写入 `config\datas.json`，随后重新登录即可进入终端。

### 再次启动：登录

```text
Login
User name: Xyc_nyan
password: ******
Xyc_nyan@USER-20260918SB:~$ 
```

登录成功后进入提示符状态，提示符由三部分拼成：当前用户名、主机名、当前路径。处于用户主目录时路径显示为 `~`，进入子目录后显示绝对路径。用户名或密码错误会计入错误次数，超过上限后程序退出。

### 进入终端之后

直接输入命令回车执行。启动时的 Logo 如下：

```text
                               __           __   _ __
  _________  ____  _________  / /__        / /__(_) /_
 / ___/ __ \/ __ \/ ___/ __ \/ / _ \______/ //_/ / __/
/ /__/ /_/ / / / (__  ) /_/ / /  __/_____/ ,< / / /_
\___/\____/_/ /_/____/\____/_/\___/     /_/|_/_/\__/
```

## 内置命令

| 命令 | 参数 | 说明 |
| :-- | :-- | :-- |
| `version` | 无 | 显示程序名称、版本号与构建日期 |
| `cd` | `[path]` | 切换当前目录，支持相对路径、绝对路径、`~`、`..` 和带引号的空格路径 |
| `pwd` | 无 | 输出当前所处路径 |
| `ls` | `[path]` | 输出当前路径的子文件/子文件夹 |
| `cat` | `[file]` | 输出文件的内容 |
| `clear` / `cls` | 无 | 清屏 |
| `exit` | 无 | 退出终端 |

`cd` 的几种常见写法：

```text
cd                  # 回到主目录
cd ..               # 上一级
cd ~\Documents      # 主目录下的 Documents
cd "D:\My Files"    # 含空格的路径用引号包裹
```

## 目录结构

```text
│  .gitignore
│  README.md
│
├─.vscode
│      c_cpp_properties.json
│      tasks.json
│
├─config
│      datas.json
│      version.json
│
├─src
│  ├─cpp
│  │      main.cpp
│  │      main.exe
│  │
│  └─python
│          login.py
│          readjson.py
│          register.py
│
└─temp
        .gitkeep
```

| 路径 | 作用 |
| :-- | :-- |
| `src\cpp\main.cpp` | 程序入口，负责 Logo 打印、终端循环、命令解析与分发 |
| `src\cpp\main.exe` | 编译产物，可直接运行 |
| `src\python\register.py` | 注册流程，采集昵称与密码并落库 |
| `src\python\login.py` | 登录校验 |
| `src\python\readjson.py` | JSON 读写的公共封装，供注册与登录调用 |
| `config\datas.json` | 用户数据，保存账号与密码的哈希结果 |
| `config\version.json` | 版本号与构建日期，`version` 命令读取 |
| `temp\` | 临时目录，存放注册/登录过程中的中间文件 |
| `.vscode\` | 编辑器配置文件，不影响程序运行 |

## 密码存储

密码不保存明文：注册时生成随机盐，与密码一起做哈希，只把盐和哈希结果写入 `config\datas.json`。校验时用同样的盐重新计算并比对哈希值，因此无法从配置文件直接反推出原密码。哈希算法的具体选型以 `src\python\register.py` 与 `login.py` 中的实现为准。

## 已知限制

- 仅提供 Windows 版本，依赖 Windows 的控制台与路径规则
- 依赖本机 Python 运行时，未打包成独立可执行文件，换机器需要先配好 Python
- 命令集仍是基础集合，暂不支持管道、重定向、通配符和命令历史
- 账号体系是纯本地单用户，没有远程登录与多用户权限

## 常见问题

- **提示 `g++` 不是内部或外部命令**：MinGW 没装或 `bin` 目录没加进系统 Path，装好后重开终端（经验判断，取决于本地环境变量配置）
- **程序能启动但注册无反应**：多半是 PowerShell 调用不到 `python`，可在终端直接执行 `python --version` 确认
- **提示符里路径显示 `~`**：这是家目录折叠，属于正常表现，用 `pwd` 可以看到完整路径
- **`cd` 报错说目录不存在**：路径含空格时忘记加引号，或用了反斜杠结尾导致转义，改用引号包裹整段路径
- **`temp\` 下出现 `userdata.b`**：注册/登录过程中的临时文件，程序异常中断时可能残留。账号数据以 `config\datas.json` 为准，这个文件可以手动删除（具体行为以当前版本的清理逻辑为准，`temp\.gitkeep` 只用于占位保留目录）

## 后续计划

以下为规划项，尚未实现：

- 补齐文件操作命令：`dir`、`type`、`mkdir`、`del`
- 命令历史（上下键回溯）与 Tab 补全
- 管道与输出重定向
- 配置可调，例如提示符样式、命令别名
- 评估向 Linux / macOS 迁移的可行性
