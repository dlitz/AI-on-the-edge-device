#include "cjson_cpp.h"

std::string JSON::PrintUnformatted(void) const {
    auto s = cJSONStrPtr(cJSON_PrintUnformatted(get()));
    return std::string(s.get());
}

std::string JSON::Print(void) const {
    auto s = cJSONStrPtr(cJSON_Print(get()));
    return std::string(s.get());
}

JSON_Bool JSON_True() {
    return JSON_Bool(true);
}

JSON_Bool JSON_False() {
    return JSON_Bool(false);
}

bool JSON_Array::add_item(JSON&& value) {
    return cJSON_AddItemToArray(get(), value.release());
}

bool JSON_Array::add_item(const std::string & value) {
    return add_item(JSON_String(value));
}

bool JSON_Array::add_item_bool(bool value) {
    return add_item(JSON_Bool(value));
}

bool JSON_Array::add_item_double(double value) {
    return add_item(JSON_Number(value));
}

bool JSON_Array::add_item_reference(const JSON & value) {
    return cJSON_AddItemReferenceToArray(get(), value.get());
}

bool JSON_Object::add_item(const std::string & name, JSON&& value) {
    return cJSON_AddItemToObject(get(), name.c_str(), value.release());
}

bool JSON_Object::add_item(const std::string & name, const std::string & value) {
    return add_item(name.c_str(), JSON_String(value));
}

bool JSON_Object::add_item_bool(const std::string & name, bool value) {
    return add_item(name.c_str(), JSON_Bool(value));
}

bool JSON_Object::add_item_double(const std::string & name, double value) {
    return add_item(name.c_str(), JSON_Number(value));
}

bool JSON_Object::add_item_reference(const std::string & name, const JSON & value) {
    return cJSON_AddItemReferenceToObject(get(), name.c_str(), value.get());
}

// vim:set ts=4 sw=4 sts=4 et:
