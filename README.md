# Console-Kit

一个使用C++和Python混合开发的伪终端，支持本地注册/登录、配置文件管理、动态提示符与基础内置命令。仅支持Windows版本。

---

## 版本树

| NAME        | VERSION | BUILD      | CONTENT          |
| ----------- | ------- | ---------- | ---------------- |
| console-kit | 0.1.0   | 2026.12.26 | 更新了基础注册登录系统与基础命令 |
| console-kit | 0.1.1   | 2026.12.27 | 更新了可用的cd指令       |

---

## 功能特性

- 首次启动自动检测本地用户数据，无数据时进入注册流程

- 本地登录校验与错误次数限制
- 密码采用随机盐 + 哈希存储，不保存明文
- C++ 负责终端交互与命令分发，Python 负责 JSON 读写与密码校验
- 动态提示符：`用户名@主机名:路径\$`，家目录折叠为 `~`
- 支持 `cd` 切换目录，支持 `..`、`~`、绝对路径及带空格的引号路径
---

## 内置命令

| 命令              | 说明                     |
|:--------------- |:---------------------- |
| `version`       | 显示程序名称、版本号与构建日期        |
| `cd [path]`     | 切换当前目录，支持相对路径、绝对路径、`~` |
| `clear` / `cls` | 清屏                     |
| `exit`          | 退出终端                   |
| `pwd`           | 输出当前所处路径              |

---

## 编译与运行

环境要求：

- Windows 10/11
- C++17 编译器（MinGW `g++` 或 MSVC）
- Python 3.8+（仅使用标准库）
- Python解释器文件夹在系统Path内
  
在项目根目录 `console-kit` 下执行：

```powershell
g++ -std=c++17 src\cpp\main.cpp -o src\cpp\main.exe; if ($LASTEXITCODE -eq 0) { .\src\cpp\main.exe }
```
执行完后就可使用此程序

---
## Tree目录
```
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
>注意！在有些未正常关闭的情况下，可能会出现temp/userdata.b文件，此文件为密码注册/登录文件
---
## 如何使用
接下来这一段就教你如何使用console-kit

1. 执行以下PowerShell或Cmd命令

```powershell
g++ -std=c++17 src\cpp\main.cpp -o src\cpp\main.exe; if ($LASTEXITCODE -eq 0) { .\src\cpp\main.exe } #此为PowerShell指令
```
```bat
g++ -std=c++17 src\cpp\main.cpp -o src\cpp\main.exe & src\cpp\main.exe #此为Cmd指令
```
任选一个执行即可。

程序会弹出Logo标识，标识标志如下：
```
                               __           __   _ __
  _________  ____  _________  / /__        / /__(_) /_
 / ___/ __ \/ __ \/ ___/ __ \/ / _ \______/ //_/ / __/
/ /__/ /_/ / / / (__  ) /_/ / /  __/_____/ ,< / / /_
\___/\____/_/ /_/____/\____/_/\___/     /_/|_/_/\__/
```
Logo打字出现，并闪烁3次颜色：绿-黄-红，然后慢慢消失

2. 进行注册/登录

当你的程序第一次执行时，程序会要求你进行注册。
```
Register
User name: ____________
```
输入自己的想要的昵称，后输入密码和确认密码
```
Register
User name: Xyc_nyan____
password: ******______________
Confirm password: ******______________
```
输入的密码会被打上星号码，不会被别人看到

输入完毕后，程序保存密码至config/datas.json

>放心吧，没有原密码你一辈子都破解不了密码（采用随机盐 + 哈希存储，不保存明文，无法直接从配置文件反推出原密码。）

注册完成后重新登录即可进入终端：
```
Confirm password: *********___________
Login
User name: Xyc_nyan____
password: *********___________
Xyc_nyan@USER-20260918SB:~$ 
```
接着便可使用指令。
