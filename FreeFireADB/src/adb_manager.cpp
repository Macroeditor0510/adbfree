#include "adb_manager.hpp"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <filesystem>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cstdlib>
namespace fs = std::filesystem;
namespace ff {
static std::string quote(const std::string& s){ return "\""+s+"\""; }
static void addIfExists(std::vector<fs::path>& v,const fs::path& p){ std::error_code ec; if(fs::exists(p,ec)&&!ec) v.push_back(p); }
std::string AdbManager::executable(){
 std::vector<fs::path> c; char* pf=nullptr; size_t n=0;
 if(_dupenv_s(&pf,&n,"ProgramW6432")==0&&pf){fs::path b(pf);addIfExists(c,b/"BlueStacks_nxt/HD-Adb.exe");addIfExists(c,b/"BlueStacks/HD-Adb.exe");free(pf);}
 if(_dupenv_s(&pf,&n,"ProgramFiles")==0&&pf){fs::path b(pf);addIfExists(c,b/"BlueStacks_nxt/HD-Adb.exe");addIfExists(c,b/"BlueStacks/HD-Adb.exe");addIfExists(c,b/"BlueStacks_msi5/HD-Adb.exe");addIfExists(c,b/"MSI/MSI App Player/HD-Adb.exe");free(pf);}
 if(_dupenv_s(&pf,&n,"ProgramFiles(x86)")==0&&pf){fs::path b(pf);addIfExists(c,b/"BlueStacks/HD-Adb.exe");addIfExists(c,b/"MSI/MSI App Player/HD-Adb.exe");free(pf);}
 if(_dupenv_s(&pf,&n,"LOCALAPPDATA")==0&&pf){fs::path b(pf);addIfExists(c,b/"BlueStacks/HD-Adb.exe");free(pf);}
 if(!c.empty()) return c.front().string(); return "adb.exe";
}
std::string AdbManager::run(const std::string& args,unsigned timeout){
 SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE}; HANDLE rd=nullptr,wr=nullptr;
 if(!CreatePipe(&rd,&wr,&sa,0)) return "ERROR: CreatePipe"; SetHandleInformation(rd,HANDLE_FLAG_INHERIT,0);
 STARTUPINFOA si{};si.cb=sizeof(si);si.dwFlags=STARTF_USESTDHANDLES|STARTF_USESHOWWINDOW;si.hStdOutput=wr;si.hStdError=wr;si.wShowWindow=SW_HIDE;
 PROCESS_INFORMATION pi{};std::string cmd=quote(executable())+" "+args;std::vector<char>b(cmd.begin(),cmd.end());b.push_back(0);
 BOOL ok=CreateProcessA(nullptr,b.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi);CloseHandle(wr);
 if(!ok){CloseHandle(rd);return "ERROR: no se pudo iniciar ADB; instala Platform Tools o agrega adb.exe al PATH.";}
 std::string out;char buf[4096];DWORD avail=0,got=0;ULONGLONG start=GetTickCount64();
 for(;;){while(PeekNamedPipe(rd,nullptr,0,nullptr,&avail,nullptr)&&avail){DWORD take=std::min<DWORD>(avail,sizeof(buf));if(!ReadFile(rd,buf,take,&got,nullptr)||!got)break;out.append(buf,got);}DWORD w=WaitForSingleObject(pi.hProcess,20);if(w==WAIT_OBJECT_0){while(PeekNamedPipe(rd,nullptr,0,nullptr,&avail,nullptr)&&avail){DWORD take=std::min<DWORD>(avail,sizeof(buf));if(!ReadFile(rd,buf,take,&got,nullptr)||!got)break;out.append(buf,got);}break;}if(GetTickCount64()-start>timeout){TerminateProcess(pi.hProcess,1);out+="\nERROR: timeout";break;}}
 CloseHandle(pi.hThread);CloseHandle(pi.hProcess);CloseHandle(rd);return out;
}
bool AdbManager::available(){return run("version",5000).find("Android Debug Bridge")!=std::string::npos;}
std::vector<Device> AdbManager::devices(){std::vector<Device> v;std::istringstream ss(run("devices -l",8000));std::string line;while(std::getline(ss,line)){if(line.empty()||line.find("List of devices")!=std::string::npos)continue;std::istringstream row(line);Device d;row>>d.serial>>d.state;if(d.serial.empty()||d.state.empty())continue;std::getline(row,d.details);v.push_back(d);}return v;}
std::vector<std::string> AdbManager::autoConnect(){run("start-server",10000);std::vector<std::string> tried;auto before=devices();if(!before.empty())return tried;
 // Common local ADB endpoints used by desktop Android emulators. Existing device listings take precedence.
 const int ports[]={5555,5556,5565,5566,5575,5576,5585,5586,5595,5596,7555,21503,62001};
 for(int p:ports){std::string ep="127.0.0.1:"+std::to_string(p);std::string r=run("connect "+ep,3500);tried.push_back(ep+" -> "+r);}
 return tried;
}
std::string AdbManager::runOn(const std::string&s,const std::string&a,unsigned t){return run("-s "+quote(s)+" "+a,t);}
bool AdbManager::launchFreeFire(const std::string&s){const std::string pkg="com.dts.freefireth";auto exists=runOn(s,"shell pm path "+pkg,10000);if(exists.find("package:")==std::string::npos)return false;auto out=runOn(s,"shell monkey -p "+pkg+" -c android.intent.category.LAUNCHER 1",30000);return out.find("No activities found")==std::string::npos&&out.find("ERROR:")==std::string::npos;}
}
