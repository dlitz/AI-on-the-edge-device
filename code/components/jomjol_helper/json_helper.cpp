#include "json_helper.h"

#include <cassert>
#include <memory>

#include "cjson_cpp.h"

//static const char *TAG = "json_helper";

std::string StringVectorToJson(const std::vector<std::string> & vec) {
    JSON_Array cjArray;
    for (const std::string & s : vec) {
        cjArray.add_item(JSON_String(s.c_str()));
    }
    return cjArray.PrintUnformatted();
}

std::string StringToJson(const std::string & str) {
    auto cjStr = JSON_String(str);
    return cjStr.PrintUnformatted();
}

// vim:set ts=4 sw=4 sts=4 et:
