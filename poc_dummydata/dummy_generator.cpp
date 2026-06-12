#include "dummy_generator.h"
#include <stdexcept>
#include <cstdio>

DummyGenerator::DummyGenerator()
    : rng_(std::random_device{}()) {}

// ---------- 공개 인터페이스 ----------

std::vector<nlohmann::json> DummyGenerator::generate_records(const DummySchema& schema,
                                                               int count) const {
    std::vector<nlohmann::json> result;
    result.reserve(count);
    for (int i = 0; i < count; ++i)
        result.push_back(gen_record(schema));
    return result;
}

// ---------- 레코드/필드 생성 ----------

nlohmann::json DummyGenerator::gen_record(const DummySchema& schema) const {
    nlohmann::json rec = nlohmann::json::object();
    for (const auto& field : schema.fields)
        rec[field.name] = gen_field_value(field);
    return rec;
}

nlohmann::json DummyGenerator::gen_field_value(const DummyField& field) const {
    if (field.type == "int")        return gen_int(static_cast<int>(field.min_val),
                                                    static_cast<int>(field.max_val));
    if (field.type == "double")     return gen_double(field.min_val, field.max_val);
    if (field.type == "bool")       return gen_bool();
    if (field.type == "enum")       return gen_enum(field.enum_values);
    if (field.type == "name_ko")    return gen_name_ko();
    if (field.type == "email")      return gen_email();
    if (field.type == "phone_kr")   return gen_phone_kr();
    if (field.type == "timestamp")  return gen_timestamp();
    if (field.type == "date")       return gen_date();
    if (field.type == "company_kr") return gen_company_kr();
    return "unknown_type";
}

// ---------- 타입별 생성기 ----------

int DummyGenerator::gen_int(int min_val, int max_val) const {
    if (min_val > max_val) std::swap(min_val, max_val);
    return std::uniform_int_distribution<int>{min_val, max_val}(rng_);
}

double DummyGenerator::gen_double(double min_val, double max_val) const {
    if (min_val > max_val) std::swap(min_val, max_val);
    double raw = std::uniform_real_distribution<double>{min_val, max_val}(rng_);
    // 소수점 두 자리로 반올림
    return std::round(raw * 100.0) / 100.0;
}

bool DummyGenerator::gen_bool() const {
    return std::uniform_int_distribution<int>{0, 1}(rng_) == 1;
}

std::string DummyGenerator::gen_enum(const std::vector<std::string>& values) const {
    if (values.empty()) return "";
    int idx = gen_int(0, static_cast<int>(values.size()) - 1);
    return values[idx];
}

std::string DummyGenerator::gen_name_ko() const {
    static const char* surnames[] = {
        "김", "이", "박", "최", "정",
        "강", "조", "윤", "장", "임"
    };
    static const char* given_names[] = {
        "민준", "서준", "예준", "도윤", "시우",
        "주원", "하준", "지후", "지호", "준서",
        "서연", "서윤", "지아", "하은", "하윤",
        "윤서", "지유", "채원", "수아", "지민",
        "재원", "현준", "승우", "우진", "민재",
        "지훈", "승현", "정우", "동현", "태양",
        "민지", "수빈", "은지", "유진", "나연",
        "소연", "혜진", "은혜", "수현", "미래"
    };
    static constexpr int S = 10, G = 40;
    return std::string(surnames[gen_int(0, S - 1)]) + given_names[gen_int(0, G - 1)];
}

std::string DummyGenerator::gen_email() const {
    static const char* prefixes[] = {
        "user", "test", "member", "admin", "dev",
        "kim", "lee", "park", "choi", "jung"
    };
    static const char* domains[] = {
        "example.com", "test.co.kr", "mail.kr",
        "dummy.com", "sample.net", "poc.kr"
    };
    static constexpr int P = 10, D = 6;
    char buf[64];
    snprintf(buf, sizeof(buf), "%s%d@%s",
             prefixes[gen_int(0, P - 1)],
             gen_int(100, 9999),
             domains[gen_int(0, D - 1)]);
    return buf;
}

std::string DummyGenerator::gen_phone_kr() const {
    char buf[16];
    snprintf(buf, sizeof(buf), "010-%04d-%04d",
             gen_int(0, 9999), gen_int(0, 9999));
    return buf;
}

std::string DummyGenerator::gen_timestamp() const {
    char buf[20];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d",
             gen_int(2020, 2026), gen_int(1, 12), gen_int(1, 28),
             gen_int(0, 23),      gen_int(0, 59), gen_int(0, 59));
    return buf;
}

std::string DummyGenerator::gen_date() const {
    char buf[11];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d",
             gen_int(2020, 2026), gen_int(1, 12), gen_int(1, 28));
    return buf;
}

std::string DummyGenerator::gen_company_kr() const {
    static const char* prefixes[] = { "주식회사 ", "(주)" };
    static const char* names[] = {
        "한국테크",       "미래솔루션",     "글로벌서비스",
        "스마트시스템즈", "이노베이션코리아", "디지털네트웍스",
        "테크플랫폼",     "데이터솔루션",   "코리아디지털",
        "넥스트이노",     "스마트데이터",   "퓨처테크",
        "알파솔루션",     "베타테크놀로지", "한텍시스템",
        "감마서비스",     "델타이노",       "엡실론코리아"
    };
    static constexpr int PRE = 2, NAM = 18;
    return std::string(prefixes[gen_int(0, PRE - 1)]) + names[gen_int(0, NAM - 1)];
}
