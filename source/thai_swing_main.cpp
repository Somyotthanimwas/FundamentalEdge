#include "ThaiSwingScanner.h"
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <windows.h>
int main(){
 char p[MAX_PATH]{};if(!GetModuleFileNameA(nullptr,p,MAX_PATH)){std::cerr<<"Cannot locate executable.\n";return 1;}
 auto root=std::filesystem::path(p).parent_path().parent_path(),data=root/"Data";
 auto csv=data/"thai_swing_ohlc.csv",js=root/"tools"/"export_thai_swing_ohlc.js";
 const char*w=std::getenv("WINDIR");auto cs=std::filesystem::path(w?w:"C:\\Windows")/"SysWOW64"/"CScript.exe";
 std::error_code ec;std::filesystem::create_directories(data,ec);
 if(ec||!std::filesystem::exists(js)||!std::filesystem::exists(cs)){std::cerr<<"Missing Data directory, exporter, or 32-bit CScript.\n";return 1;}
 std::filesystem::remove(csv,ec);if(ec){std::cerr<<"Cannot remove old dedicated OHLC file: "<<ec.message()<<"\n";return 1;}
 std::string cmd="cmd.exe /d /c \"\""+cs.string()+"\" //nologo \""+js.string()+"\" \""+csv.string()+"\"\"";
 std::cout<<"Exporting current AmiBroker symbols (latest quotation date only)...\n";
 int rc=std::system(cmd.c_str());if(rc||!std::filesystem::exists(csv)||std::filesystem::file_size(csv,ec)==0||ec){std::cerr<<"AmiBroker export failed, exit="<<rc<<"\n";return 1;}
 if(!ThaiSwingScanner::Run(root,csv)){std::cerr<<"Thai Swing scan failed.\n";return 1;}
 std::cout<<"Results: "<<(data/"thai_swing_results.csv")<<"\n";return 0;
}
