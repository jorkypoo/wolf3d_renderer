#include "jsonio.h"
#include <iostream>

json io::read_json_file(std::string path)
{
  std::ifstream file(path);
  json ret;

  if (!file.is_open()) {
    std::cerr<<"could not open "<<path<<"\n";
    return ret;
  }

  json data = json::parse(file,nullptr,false);
  if (data.is_discarded()) {
    std::cerr<<"the json file "<<path<<" is invalid"<<"\n";
    return ret;
  }

  return data;
}

int io::empty(json& j, std::string str)
{
  return j[str].empty();
}

uint io::getuint(json& j, std::string str)
{
  return (j[str].is_number()) ? (uint) j[str] : 0;
}

int io::getint(json& j, std::string str)
{
  return (j[str].is_number()) ? (int) j[str] : 0;
}

std::string io::getstr(json& j, std::string str)
{
  return (j[str].is_string()) ? (std::string) j[str] : "";
}

size_t io::getsize(json& j, std::string str)
{
  return (empty(j,str)) ? 0 : j[str].size();
}
