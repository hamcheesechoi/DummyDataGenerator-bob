#pragma once
#include <string>
#include <vector>
#include "include/nlohmann/json.hpp"

// 스키마 내 개별 필드 정의
struct DummyField {
    std::string              name;
    std::string              type;       // "name_ko", "email", "phone_kr", "int", "double",
                                         // "bool", "enum", "timestamp", "date", "company_kr"
    double                   min_val = 0.0;
    double                   max_val = 100.0;
    std::vector<std::string> enum_values;
};

// 데이터 생성 템플릿
struct DummySchema {
    int                     id;
    std::string             name;
    std::vector<DummyField> fields;
};

// 생성된 데이터셋
struct GeneratedDataset {
    int            id;
    std::string    schema_name;
    std::string    generated_at;
    int            count;
    nlohmann::json records;
};

// ---------- JSON 직렬화/역직렬화 ----------

inline DummyField field_from_json(const nlohmann::json& j) {
    DummyField f;
    f.name    = j.at("name").get<std::string>();
    f.type    = j.at("type").get<std::string>();
    f.min_val = j.value("min_val", 0.0);
    f.max_val = j.value("max_val", 100.0);
    if (j.contains("enum_values")) {
        for (const auto& v : j["enum_values"])
            f.enum_values.push_back(v.get<std::string>());
    }
    return f;
}

inline nlohmann::json field_to_json(const DummyField& f) {
    nlohmann::json j;
    j["name"]        = f.name;
    j["type"]        = f.type;
    j["min_val"]     = f.min_val;
    j["max_val"]     = f.max_val;
    j["enum_values"] = f.enum_values;
    return j;
}

inline DummySchema schema_from_json(const nlohmann::json& j) {
    DummySchema s;
    s.id   = j.at("id").get<int>();
    s.name = j.at("name").get<std::string>();
    for (const auto& fi : j.at("fields"))
        s.fields.push_back(field_from_json(fi));
    return s;
}

inline nlohmann::json schema_to_json(const DummySchema& s) {
    nlohmann::json j;
    j["id"]     = s.id;
    j["name"]   = s.name;
    j["fields"] = nlohmann::json::array();
    for (const auto& f : s.fields)
        j["fields"].push_back(field_to_json(f));
    return j;
}

inline GeneratedDataset dataset_from_json(const nlohmann::json& j) {
    GeneratedDataset d;
    d.id           = j.at("id").get<int>();
    d.schema_name  = j.at("schema_name").get<std::string>();
    d.generated_at = j.at("generated_at").get<std::string>();
    d.count        = j.at("count").get<int>();
    d.records      = j.at("records");
    return d;
}

inline nlohmann::json dataset_to_json(const GeneratedDataset& d) {
    nlohmann::json j;
    j["id"]           = d.id;
    j["schema_name"]  = d.schema_name;
    j["generated_at"] = d.generated_at;
    j["count"]        = d.count;
    j["records"]      = d.records;
    return j;
}
