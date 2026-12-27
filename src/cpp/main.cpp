#include <iostream>
#include <conio.h>
#include <string>
#include <fstream>
#include <filesystem>
#include <system_error>
#include <algorithm>
#include <sstream>
#include <windows.h>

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
    std::istringstream iss(cmd);
    std::vector<std::string> tokens;
    std::string word;
    while (iss >> word) {
        tokens.push_back(word);
    }
    return tokens;
}
int routine_while(){
    std::string name = run_cmd("python \"" + homeDir.string() + "\\src\\python\\readjson.py\" Username");
    name.erase(std::remove(name.begin(), name.end(), '\n'), name.end());
    name.erase(std::remove(name.begin(), name.end(), '\r'), name.end());
    const char* host = std::getenv("COMPUTERNAME");
    std::string hostname = host ? host : "localhost";
    while(true){
        std::string command;
        std::cout << "\033[32m" << name << "@"<< hostname<<":~$ " << "\033[0m";
        std::getline(std::cin, command);
        auto isSpace = [](unsigned char ch) {
            return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
        };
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
        if(Tokens[0] == "exit"){ //退出
            return 0;
        }else if(Tokens[0] == "version"){
            std::cout << run_cmd("python \"" + homeDir.string() + "\\src\\python\\readjson.py\" Version") << std::endl;
        }else if (Tokens[0] == "clear" || Tokens[0] == "cls") {
            std::cout << "\033[2J\033[3J\033[H" << std::flush;
        }else if (Tokens[0] == "clear" || Tokens[0] == "cls") {
            
        }
    }
    return 0;
}
int main(){
    //opening();
    //std::cout << homeDir.string() << std::endl;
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