#include <iostream>
#include <conio.h>
#include <string>
#include <fstream>
#include <filesystem>
#include <system_error>
#include <algorithm>
#include <sstream>
#include <windows.h>
#include <cstdlib>

std::filesystem::path homeDir = std::filesystem::current_path(); //默认路径
std::string run_cmd(const std::string& cmd) {
    std::string result;
    FILE* pipe = _popen(cmd.c_str(), "r");
    if (!pipe) return "";

    char buf[4096];
    while (fgets(buf, sizeof(buf), pipe)) {
        result += buf;
    }
    int code = _pclose(pipe);
    if (code != 0) {
        std::cerr << "command failed, code=" << code << "\n";
    }
    return result;
}
std::string Logo = R"_(
                               __           __   _ __
  _________  ____  _________  / /__        / /__(_) /_
 / ___/ __ \/ __ \/ ___/ __ \/ / _ \______/ //_/ / __/
/ /__/ /_/ / / / (__  ) /_/ / /  __/_____/ ,< / / /_
\___/\____/_/ /_/____/\____/_/\___/     /_/|_/_/\__/
)_";
bool IsLegalUserChar(int c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') ||
           c == '-' || c == '_';
}
bool IsLegalPasswordChar(int c) {
    return c >= 33 && c <= 126;  // 不含空格
}
void opening(){
    system("cls");
    std::cout << "\033[?25l"; //隐藏光标
    for(size_t i=0;i<Logo.size();i++){
        std::cout << Logo[i];
        if(Logo[i] != ' ') Sleep(1);
    }
    std::string Pyout = run_cmd("python \"" + homeDir.string() + "\\src\\python\\readjson.py\" LogoSecond");
    int Ls = std::stoi(Pyout); //读取json文件中的LogoSecond值，因为C++中没有读取json文件的库，所以使用python来读取
    for(int i=0;i<3;i++){
        system("cls");
        std::cout << "\033[32m" << Logo << "\033[0m";
        Sleep(Ls);
        system("cls");
        std::cout << "\033[33m" << Logo << "\033[0m";
        Sleep(Ls);
        system("cls");
        std::cout << "\033[31m" << Logo << "\033[0m";
        Sleep(Ls);   
    }//循环三次，分别显示绿色、黄色、红色的Logo

    for(int i=0;i<3000;i++){
        printf("\033[%d;%dH ", rand()%10, rand()%100); //随机位置  
    }//随机打印空格，模拟消失的效果
    system("cls");  
    std::cout << "\033[?25h"; //显示光标
}
void RegisterUser(){
    std::cout << "\033[?25h"; //显示光标
    std::cout << "Register" << std::endl;
    char Username[13] = {0};
    int c = 1;
    int Point = 0;
    while (c != '\r' && c != '\n'){
        std::cout << "\r";
        std::cout << "\033[0mUser name: ";
        for(int i=0;i<12;i++){
            if(Username[i] == '\0'){
                std::cout << "\033[33m_";
            }else{
                std::cout << "\033[0m"<<Username[i];
            }
        }
        std::string seq = "\033[" + std::to_string(Point + 11) + "C";
        printf("\r%s", seq.c_str());

        if(c == 224 || c == 0){ //如果是扩展符会打印错误字符，直接空getch
            _getch();
            c = 1;
            continue;
        }
        if(Point < 12) c = _getch();
        if(IsLegalUserChar(c)){
            if(Point < 12){
                Username[Point] = c; 
                Point++;
            }else{
                break;
            }
        }else if(c == '\b'){
            if(Point > 0){
                Point--;
                Username[Point] = '\0';
            }
            
        }
    }
    char password[21] = {0};
    Point = 0;
    c = 1;
    std::cout << "\n";
    while (c != '\r' && c != '\n'){
        std::cout << "\r";
        std::cout << "\033[0mpassword: ";
        for(int i=0;i<20;i++){
            if(password[i] == '\0'){
                std::cout << "\033[33m_";
            }else{
                std::cout << "\033[0m"<<"*";
            }
        }
        std::string seq = "\033[" + std::to_string(Point + 10) + "C";
        printf("\r%s", seq.c_str());

        if(c == 224 || c == 0){ //如果是扩展符会打印错误字符，直接空getch
            _getch();
            c = 1;
            continue;
        }
        if(Point < 20) c = _getch();
        if(IsLegalPasswordChar(c)){
            if(Point < 20){
                password[Point] = c; 
                Point++;
            }else{
                break;
            }
        }else if(c == '\b'){
            if(Point > 0){
                Point--;
                password[Point] = '\0';
            }
            
        }
    }
    char ConfirmPassword[21] = {0};
    Point = 0;
    c = 1;
    std::cout << "\n";
    while (c != '\r' && c != '\n'){
        std::cout << "\r";
        std::cout << "\033[0mConfirm password: ";

        for(int i=0;i<20;i++){
            if(ConfirmPassword[i] == '\0'){
                std::cout << "\033[33m_";
            }else{
                std::cout << "\033[0m"<<"*";
            }
        }
        std::string seq ="\033[" + std::to_string(Point + 18) + "C";
        printf("\r%s", seq.c_str());

        if(c == 224 || c == 0){ //如果是扩展符会打印错误字符，直接空getch
            _getch();
            c = 1;
            continue;
        }
        if(Point < 20) c = _getch();
        if(IsLegalPasswordChar(c)){
            if(Point < 20){
                ConfirmPassword[Point] = c; 
                Point++;
            }else{
                break;
            }
        }else if(c == '\b'){
            if(Point > 0){
                Point--;
                ConfirmPassword[Point] = '\0';
            }
            
        }
    }
    std::cout << "\n";
    if(strcmp(ConfirmPassword, password)){
        std::cout << "\n\n\033[31mThe password and confirmation password do not match!\033[0m";
    }else{
        std::ofstream Data("temp\\userdata.b");
        Data << Username << "\n" << password;
        Data.close();
        Sleep(1000);
        run_cmd("python \"" + homeDir.string() + "\\src\\python\\register.py\"");
        std::remove("temp\\userdata.b");
        std::cout << "\033[0m";
        return; //成功注册
    }
}
int LoginUser(){
    std::cout << "\033[?25h"; //显示光标
    std::cout << "Login" << std::endl;
    char Username[13] = {0};
    int c = 1;
    int Point = 0;
    while (c != '\r' && c != '\n'){
        std::cout << "\r";
        std::cout << "\033[0mUser name: ";
        for(int i=0;i<12;i++){
            if(Username[i] == '\0'){
                std::cout << "\033[33m_";
            }else{
                std::cout << "\033[0m"<<Username[i];
            }
        }
        std::string seq = "\033[" + std::to_string(Point + 11) + "C";
        printf("\r%s", seq.c_str());

        if(c == 224 || c == 0){ //如果是扩展符会打印错误字符，直接空getch
            _getch();
            c = 1;
            continue;
        }
        if(Point < 12) c = _getch();
        if(IsLegalUserChar(c)){
            if(Point < 12){
                Username[Point] = c; 
                Point++;
            }else{
                break;
            }
        }else if(c == '\b'){
            if(Point > 0){
                Point--;
                Username[Point] = '\0';
            }
            
        }
    }
    char password[21] = {0};
    Point = 0;
    c = 1;
   std::cout << "\n";
    while (c != '\r' && c != '\n'){
        std::cout << "\r";
        std::cout << "\033[0mpassword: ";
        for(int i=0;i<20;i++){
            if(password[i] == '\0'){
                std::cout << "\033[33m_";
            }else{
                std::cout << "\033[0m"<<"*";
            }
        }
        std::string seq = "\033[" + std::to_string(Point + 10) + "C";
        printf("\r%s", seq.c_str());

        if(c == 224 || c == 0){ //如果是扩展符会打印错误字符，直接空getch
            _getch();
            c = 1;
            continue;
        }
        if(Point < 20) c = _getch();
        if(IsLegalPasswordChar(c)){
            if(Point < 20){
                password[Point] = c; 
                Point++;
            }else{
                break;
            }
        }else if(c == '\b'){
            if(Point > 0){
                Point--;
                password[Point] = '\0';
            }
            
        }
    }
    std::cout << "\n";
    std::ofstream Data("temp\\userdata.b");
    Data << Username << "\n" << password;
    Data.close();
    Sleep(1000);
    std::string Ret = run_cmd("python \"" + homeDir.string() + "\\src\\python\\login.py\"");
    std::remove("temp\\userdata.b");
    if(Ret == "yes\n" ){
        return 1; //True 
    }else if(Ret == "false\n"){
        return 0; //False
    }
    return 0;
}
std::vector<std::string> Tokenize(const std::string& cmd) {
    std::vector<std::string> tokens;
    std::string Temp;
    size_t o = 0;
    bool InString = false;
    while(cmd[o] != 0){
        if(InString){
            if(cmd[o] == '\"'){
                InString = false;
                tokens.push_back(Temp);
                Temp.clear();
            }else{
                Temp += cmd[o];
            }
        }else{
            if(cmd[o] == ' '){
                tokens.push_back(Temp);
                Temp.clear();
            }else if(cmd[o] == '\"'){
                InString = true; //直接变成true
                tokens.push_back(Temp);
                Temp.clear();
            }else{
                Temp += cmd[o];
            }            
        }
        o++;
    }
    if (!Temp.empty()) {
        tokens.push_back(Temp);
    }

    // 兜底清理空字符串
    tokens.erase(
        std::remove_if(tokens.begin(), tokens.end(),
                       [](const std::string& s) { return s.empty(); }),
        tokens.end()
    );
    return tokens;
}
std::string DisplayPath(const std::filesystem::path& cwd,
                        const std::filesystem::path& home) {
    std::error_code ec;
    std::filesystem::path c = std::filesystem::weakly_canonical(cwd, ec);
    std::filesystem::path h = std::filesystem::weakly_canonical(home, ec);

    if (c == h) return "~";

    std::filesystem::path rel = c.lexically_relative(h);
    if (!rel.empty()) {
        std::string relStr = rel.generic_string();
        if (relStr != ".." && relStr.rfind("../", 0) != 0) {
            return "~/" + relStr;
        }
    }

    return c.generic_string();
}
std::uintmax_t GetDirectorySize(const std::filesystem::path& dir) {
    std::uintmax_t total = 0;
    
    // 使用 recursive_directory_iterator 递归遍历所有嵌套条目
    for (const auto& entry : std::filesystem::recursive_directory_iterator(
             dir, 
             std::filesystem::directory_options::skip_permission_denied)) // 跳过无权限目录，防止崩溃
    {
        // 只累加普通文件的大小
        if (entry.is_regular_file()) {
            std::error_code ec;
            auto size = entry.file_size(ec);
            if (!ec) { // 获取成功才累加
                total += size;
            }
        }
    }
    return total;
}
double Byte2KB(unsigned long long byte){
    return static_cast<float>(byte) / 1024;
}
double Byte2MB(unsigned long long byte){
    return static_cast<float>(byte) / 1024 / 1024;
}
double Byte2GB(unsigned long long byte){
    return static_cast<float>(byte) / 1024 / 1024 / 1024;
}
double Byte2TB(unsigned long long byte){
    return static_cast<float>(byte) / 1024 / 1024 / 1024 / 1024;
}
int routine_while(){
    std::string cwd = std::getenv("USERPROFILE"); //执行目录，指向用户
    std::string up = std::getenv("USERPROFILE"); //根目录，不能改

    std::string name = run_cmd("python \"" + homeDir.string() + "\\src\\python\\readjson.py\" Username"); //获取名字

    name.erase(std::remove(name.begin(), name.end(), '\n'), name.end());
    name.erase(std::remove(name.begin(), name.end(), '\r'), name.end());

    const char* host = std::getenv("COMPUTERNAME"); //本机名字
    std::string hostname = host ? host : "localhost"; //找不到名字就用localhost
    while(true){
        std::string command;
        std::cout << "\033[32m" << name << "@"<< hostname<<":" << DisplayPath(cwd ,up) <<"$ " << "\033[0m"; //输入提示
        std::getline(std::cin, command); //获取输入
        auto isSpace = [](unsigned char ch) {
            return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
        }; //清理字符
        while (!command.empty() && isSpace(static_cast<unsigned char>(command.back()))) {
            command.pop_back();
        }
        while (!command.empty() && isSpace(static_cast<unsigned char>(command.front()))) {
            command.erase(0, 1);
        }
        std::vector<std::string> Tokens;
        if(!command.empty()){
            Tokens = Tokenize(command);
        }else{
            continue;
        } 
        if(Tokens[0] == "help"){ //帮助
            std::string Help = run_cmd("python \"" + homeDir.string() + "\\src\\python\\readjson.py\" Help");
            std::cout << Help; //别加换行
        }else if(Tokens[0] == "exit"){ //退出
            return 0;
        }else if(Tokens[0] == "version"){
            std::cout << run_cmd("python \"" + homeDir.string() + "\\src\\python\\readjson.py\" Version") << std::endl;
        }else if (Tokens[0] == "clear" || Tokens[0] == "cls") {
            std::cout << "\033[2J\033[3J\033[H" << std::flush;
        }else if (Tokens[0] == "cd") {
            std::string arg = (Tokens.size() >= 2) ? Tokens[1] : "~";

            std::filesystem::path target;
            if(arg == "~") {
                target = up;
            }else{
                std::filesystem::path p(arg);
                if (p.is_absolute()) {
                    target = p;
                } else {
                    target = cwd / p;   // 相对当前目录
                }
            }

            std::error_code ec;
            target = std::filesystem::weakly_canonical(target, ec);

            if(ec || !std::filesystem::exists(target) || !std::filesystem::is_directory(target)){
                std::cout << "\033[31mcd: " << arg << ": No such directory\n\033[0m";
            }else{
                std::filesystem::current_path(target, ec);
                cwd = target.string();   // 只改 cwd，不改 up
            }
        }else if (Tokens[0] == "pwd") {
            std::cout << cwd << '\n';
        }else if (Tokens[0] == "ls") {
            std::filesystem::path File = cwd;
            if(Tokens.size() > 1){
                if(Tokens[1] == "~"){ //遍历 根目录
                    File = up;
                }else if(Tokens[1].rfind("~/", 0) == 0 || Tokens[1].rfind("~\\", 0) == 0){
                    File = std::filesystem::path(up) / Tokens[1].substr(2);
                }else{
                   File = Tokens[1]; 
                }
                
            }
            if(std::filesystem::exists(File)){ //路径是否存在
                for(const auto& entry : std::filesystem::directory_iterator(File)){
                    if(entry.is_regular_file()){
                        std::cout << entry.path().filename().string() << std::endl;
                    }else if(entry.is_directory()){
                        std::cout << entry.path().filename().string() <<"/"<< std::endl;
                    }
                }
            }else{
                std::cout << "\033[31mThe path doesn't exist!" << "\033[0m\n";
            }

        }else if(Tokens[0] == "cat"){
            std::filesystem::path File = cwd;
            if(Tokens.size() > 1){
                if(Tokens[1] == "~"){ //遍历 根目录
                    File = up;
                }else if(Tokens[1].rfind("~/", 0) == 0 || Tokens[1].rfind("~\\", 0) == 0){
                    File = std::filesystem::path(up) / Tokens[1].substr(2);
                }else{
                   File = Tokens[1]; 
                }
                
            } //复用ls的逻辑
            if(std::filesystem::exists(File) && std::filesystem::is_regular_file(File)){ //路径是否存在
                std::ifstream OpenFile(File.string());
                if(OpenFile.is_open()){
                    std::cout << OpenFile.rdbuf() << std::endl;
                }else{
                    std::cout << "\033[31mThe file cannot be opened!" << "\033[0m\n";
                }
            }else{
                std::cout << "\033[31mThe file cannot be opened!" << "\033[0m\n";
            }
        }else if(Tokens[0] == "stat"){
           std::filesystem::path File = cwd;
            if(Tokens.size() > 1){
                if(Tokens[1] == "~"){ //遍历 根目录
                    File = up;
                }else if(Tokens[1].rfind("~/", 0) == 0 || Tokens[1].rfind("~\\", 0) == 0){
                    File = std::filesystem::path(up) / Tokens[1].substr(2);
                }else{
                   File = Tokens[1]; 
                }
                
            } //复用ls的逻辑
            if(!std::filesystem::exists(File)){ //是否不存在
                std::cout << "\033[31mThe file cannot be opened!" << "\033[0m\n";
            }else if(std::filesystem::is_regular_file(File)){ //是不是文件
                static const std::string units[] = {"B", "KB", "MB", "GB", "TB"}; //类型
                std::filesystem::file_time_type Last_write_time = std::filesystem::last_write_time(File);
                std::string File_name = File.filename().string();
                auto size = std::filesystem::file_size(File);
                int i = 0;
                double Byte = static_cast<double>(size);
                while (Byte >= 1024.0 && i < 4) {
                    Byte /= 1024.0;
                    i++;
                }
                auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(Last_write_time - std::filesystem::file_time_type::clock::now() + std::chrono::system_clock::now());
                std::time_t tt = std::chrono::system_clock::to_time_t(sctp);
                std::tm local = *std::localtime(&tt);
                std::cout << "File name: " << File_name << std::endl;
                std::cout << "File size: " << std::fixed << std::setprecision(2) << Byte << units[i] << std::endl;
                std::cout << "Last write time: " << std::put_time(&local, "%Y-%m-%d %H:%M:%S") << std::endl;

            }else if(std::filesystem::is_directory(File)){
                static const std::string units[] = {"B", "KB", "MB", "GB", "TB"}; //类型
                std::filesystem::file_time_type Last_write_time = std::filesystem::last_write_time(File);
                std::string File_name = File.filename().string();
                auto size = GetDirectorySize(File);
                int i = 0;
                double Byte = static_cast<double>(size);
                while (Byte >= 1024.0 && i < 4) {
                    Byte /= 1024.0;
                    i++;
                }
                auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(Last_write_time - std::filesystem::file_time_type::clock::now() + std::chrono::system_clock::now());
                std::time_t tt = std::chrono::system_clock::to_time_t(sctp);
                std::tm local = *std::localtime(&tt);
                std::cout << "Directory name: " << File_name << std::endl;
                std::cout << "Directory size: " << std::fixed << std::setprecision(2) << Byte << units[i] << std::endl;
                std::cout << "Last write time: " << std::put_time(&local, "%Y-%m-%d %H:%M:%S") << std::endl;

            }else{
                std::cout << "\033[31mThe file cannot be opened!" << "\033[0m\n";
            }
        }else if(Tokens[0] == "whoami"){
            std::cout << name << std::endl;
        }
    }
    return 0;
}
int main(int argc, char* argv[]){
    //opening();
    //std::cout << homeDir.string() << std::endl;
    if(argc > 1 && (strcmp(argv[1], "--debug")) == 0){
        routine_while();
        return 0;
    }
    LOGIN_RE:
    std::string Pyout = run_cmd("python \"" + homeDir.string() + "\\src\\python\\readjson.py\" IsUserDataEmpty"); //读取json文件中的IsUserDataEmpty值
    size_t PwError = 0;

    if(Pyout == "null\n"){//如果IsUserDataEmpty为True，则说明没有用户数据，需要注册
        RegisterUser();
        goto LOGIN_RE;
    }else if(Pyout == "has\n"){
        login:
        if(LoginUser() == 1){
            routine_while();
        }else{
            std::cout << "\033[31mIncorrect username or password!" << "\033[0m\n";
            if(PwError == 3){
                std::cout << "\033[31mToo many incorrect password attempts! Automatically closed!" << "\033[0m\n";
                Sleep(3000);
                exit(1);
            }
            PwError++;
            goto login;
        }
    }else{
        std::cout << "Error! Return value: " << Pyout << "\n";
    }

    return 0;
} 