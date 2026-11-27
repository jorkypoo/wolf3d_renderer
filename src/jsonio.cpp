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
