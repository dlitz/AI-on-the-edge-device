#include "json_helper.h"

#include <cassert>
#include <memory>

#include "cJSON.h"

//static const char *TAG = "json_helper";

std::string StringVectorToJson(const std::vector<std::string> & vec) {
	using cJSONPtr = std::unique_ptr<cJSON,decltype([](cJSON *p){ cJSON_Delete(p); })>;
	using cJSONStrPtr = std::unique_ptr<char,decltype([](char *p){ cJSON_free(p); })>;
	auto cjArray = cJSONPtr(cJSON_CreateArray());
	for (const std::string & s : vec) {
		cJSON_AddItemToArray(cjArray.get(), cJSON_CreateString(s.c_str()));
	}
	auto cjString = cJSONStrPtr(cJSON_PrintUnformatted(cjArray.get()));
	assert(cjString);
	return std::string(cjString.get());
}
