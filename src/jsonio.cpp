#include "jsonio.h"
#include <iostream>

json io::read_json_file(std::string path)
{
  std::ifstream file(path);
  if (!file.is_open()) {
    std::cerr<<"could not open "<<path<<"\n";
    return nullptr;
  }

  if (!json::accept(file)) {
    std::cerr<<"error in json file "<<path<<"\n";
    return nullptr;
  }

  file.seekg(0, std::ios::beg);

  json data = json::parse(file);
  if (data.is_discarded()) {
    std::cerr<<"discarded json file "<<path<<"\n";
    return nullptr;
  }

  return data;
}

int io::empty(const json& j, std::string str)
{
  return j["str"].empty();
}

uint io::getuint(const json& j, std::string str)
{
  return (j[str].is_number()) ? (uint) j[str] : 0;
}

int io::getint(const json& j, std::string str)
{
  return (j[str].is_number()) ? (int) j[str] : 0;
}

std::string io::getstr(const json& j, std::string str)
{
  return (j[str].is_string()) ? (std::string) j[str] : "";
}

size_t io::getsize(const json& j, std::string str)
{
  return (empty(j,str)) ? 0 : j[str].size();
}
