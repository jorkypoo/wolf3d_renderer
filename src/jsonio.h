#ifndef _JSONIO_
#define _JSONIO_

#include <fstream>
#include <string>
#include "thirdparty/json.hpp"
using namespace nlohmann;

namespace io {

json read_json_file(std::string path);
int  empty(const json& j, std::string str);
uint getuint(const json& j, std::string str);
int  getint(const json& j, std::string str);
std::string getstr(const json& j, std::string str);
size_t getsize(const json& j, std::string str);

}

#endif
