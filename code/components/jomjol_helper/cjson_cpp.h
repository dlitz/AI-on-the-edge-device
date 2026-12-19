#pragma once

#include <memory>

#include <cJSON.h>

class cJSONDeleter {
public:
    void operator()(cJSON *ptr) {
        cJSON_Delete(ptr);
    }
};

class cJSONFreer {
public:
    void operator()(void *ptr) {
        cJSON_free(ptr);
    }
};

using cJSONPtr = std::unique_ptr<cJSON, cJSONDeleter>;
using cJSONStrPtr = std::unique_ptr<char, cJSONFreer>;

class JSON {
protected:
    JSON(cJSON *ptr) : _cj(ptr) { }
    cJSONPtr _cj = nullptr;
public:
    cJSON *operator*() const { return get(); }
    cJSON *get() const { return _cj.get(); }
    cJSON *release() { return _cj.release(); }
    void reset() { _cj.reset(); }
    bool has_value() const { return !!_cj; }
    std::string PrintUnformatted(void) const;
    std::string Print(void) const;
};

class JSON_Null : public JSON {
public:
    JSON_Null() : JSON(cJSON_CreateNull()) { }
};

class JSON_Bool : public JSON {
public:
    JSON_Bool(bool val) : JSON(cJSON_CreateBool(static_cast<int>(val))) { }
    bool getvalue() const {
        auto ptr = get();
        assert(cJSON_IsBool(ptr));
        return cJSON_IsTrue(ptr);
    }
};

JSON_Bool JSON_True();
JSON_Bool JSON_False();

class JSON_Array : public JSON {
protected:
    using JSON::JSON;
public:
    JSON_Array() : JSON(cJSON_CreateArray()) { }
    bool add_item(JSON&& value);
    bool add_item(const std::string & value);
    bool add_item_bool(bool value);
    bool add_item_double(double value);
    bool add_item_reference(const JSON & value);
};

class JSON_Object : public JSON {
protected:
    using JSON::JSON;
public:
    JSON_Object() : JSON(cJSON_CreateObject()) { }
    bool add_item(const std::string & name, JSON&& value);
    bool add_item(const std::string & name, const std::string & value);
    bool add_item_bool(const std::string & name, bool value);
    bool add_item_double(const std::string & name, double value);
    bool add_item_reference(const std::string & name, const JSON & value);
};

class JSON_Number : public JSON {
public:
    JSON_Number(double num) : JSON(cJSON_CreateNumber(num)) { }
    double getvalue() const {
        return cJSON_GetNumberValue(get());
    }
};

class JSON_String : public JSON {
protected:
    using JSON::JSON;
public:
    JSON_String(const char *str) : JSON(cJSON_CreateString(str)) { }
    JSON_String(const std::string & str) : JSON_String(str.c_str()) { }
    std::string getvalue() const {
        return std::string(cJSON_GetStringValue(get()));
    }
};

class JSON_Raw : public JSON {
public:
    JSON_Raw(const char *str) : JSON(cJSON_CreateRaw(str)) { }
    JSON_Raw(const std::string & str) : JSON_Raw(str.c_str()) { }
};

// vim:set ts=4 sw=4 sts=4 et:
