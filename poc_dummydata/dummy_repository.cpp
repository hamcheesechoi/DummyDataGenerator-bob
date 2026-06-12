#include "dummy_repository.h"
#include <fstream>
#include <stdexcept>
#include <ctime>

DummyRepository::DummyRepository(const std::string& file_path)
    : file_path_(file_path) {}

nlohmann::json DummyRepository::load() const {
    std::ifstream file(file_path_);
    if (!file.is_open()) {
        return nlohmann::json{
            {"schemas",          nlohmann::json::array()},
            {"datasets",         nlohmann::json::array()},
            {"next_schema_id",   1},
            {"next_dataset_id",  1}
        };
    }
    try {
        nlohmann::json doc;
        file >> doc;
        return doc;
    } catch (const nlohmann::json::parse_error& e) {
        throw std::runtime_error(std::string("JSON 파싱 오류: ") + e.what());
    }
}

void DummyRepository::save(const nlohmann::json& doc) const {
    std::ofstream file(file_path_);
    if (!file.is_open())
        throw std::runtime_error("파일을 저장할 수 없습니다: " + file_path_);
    file << doc.dump(2);
}

DummySchema DummyRepository::add_schema(const std::string& name,
                                         const std::vector<DummyField>& fields) {
    auto doc = load();
    for (const auto& item : doc["schemas"]) {
        if (item.at("name").get<std::string>() == name)
            throw std::runtime_error("'" + name + "' 스키마가 이미 존재합니다.");
    }

    DummySchema s;
    s.id     = doc["next_schema_id"].get<int>();
    s.name   = name;
    s.fields = fields;

    doc["next_schema_id"] = s.id + 1;
    doc["schemas"].push_back(schema_to_json(s));
    save(doc);
    return s;
}

std::vector<DummySchema> DummyRepository::find_all_schemas() const {
    auto doc = load();
    std::vector<DummySchema> result;
    for (const auto& item : doc["schemas"])
        result.push_back(schema_from_json(item));
    return result;
}

std::optional<DummySchema> DummyRepository::find_schema_by_name(const std::string& name) const {
    for (const auto& s : find_all_schemas()) {
        if (s.name == name)
            return s;
    }
    return std::nullopt;
}

bool DummyRepository::remove_schema(const std::string& name) {
    auto doc = load();
    auto& arr = doc["schemas"];
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        if ((*it)["name"].get<std::string>() == name) {
            arr.erase(it);
            save(doc);
            return true;
        }
    }
    return false;
}

static std::string now_timestamp() {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
    localtime_s(&tm, &t);
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
    return buf;
}

GeneratedDataset DummyRepository::save_dataset(const std::string& schema_name,
                                                 const std::vector<nlohmann::json>& records) {
    auto doc = load();

    GeneratedDataset d;
    d.id           = doc["next_dataset_id"].get<int>();
    d.schema_name  = schema_name;
    d.generated_at = now_timestamp();
    d.count        = static_cast<int>(records.size());
    d.records      = nlohmann::json::array();
    for (const auto& r : records)
        d.records.push_back(r);

    doc["next_dataset_id"] = d.id + 1;
    doc["datasets"].push_back(dataset_to_json(d));
    save(doc);
    return d;
}

std::vector<GeneratedDataset> DummyRepository::find_all_datasets() const {
    auto doc = load();
    std::vector<GeneratedDataset> result;
    for (const auto& item : doc["datasets"])
        result.push_back(dataset_from_json(item));
    return result;
}

std::optional<GeneratedDataset> DummyRepository::find_dataset_by_id(int id) const {
    for (const auto& d : find_all_datasets()) {
        if (d.id == id)
            return d;
    }
    return std::nullopt;
}

bool DummyRepository::remove_dataset(int id) {
    auto doc = load();
    auto& arr = doc["datasets"];
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        if ((*it)["id"].get<int>() == id) {
            arr.erase(it);
            save(doc);
            return true;
        }
    }
    return false;
}

bool DummyRepository::export_dataset(int id, const std::string& out_path) const {
    auto result = find_dataset_by_id(id);
    if (!result)
        return false;

    std::ofstream file(out_path);
    if (!file.is_open())
        throw std::runtime_error("출력 파일을 열 수 없습니다: " + out_path);

    nlohmann::json out;
    out["schema_name"]  = result->schema_name;
    out["generated_at"] = result->generated_at;
    out["count"]        = result->count;
    out["records"]      = result->records;
    file << out.dump(2);
    return true;
}
