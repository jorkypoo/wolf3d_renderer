#ifndef _JSONIO_
#define _JSONIO_

#include <fstream>
#include <string>
#include "thirdparty/json.hpp"
using namespace nlohmann;

namespace io {

json read_json_file(std::string path);
int  empty(json& j, std::string str);
uint getuint(json& j, std::string str);
int  getint(json& j, std::string str);
std::string getstr(json& j, std::string str);
size_t getsize(json& j, std::string str);

}

#endif
