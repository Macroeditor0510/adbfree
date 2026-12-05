#pragma once
#include <string>
#include <vector>
namespace ff {
struct Device { std::string serial; std::string state; std::string details; };
class AdbManager {
public:
 static std::string executable();
 static bool available();
 static std::string run(const std::string& args, unsigned timeoutMs=15000);
 static std::vector<Device> devices();
 static std::vector<std::string> autoConnect();
 static std::string runOn(const std::string& serial,const std::string& args,unsigned timeoutMs=15000);
 static bool launchFreeFire(const std::string& serial);
};
}
