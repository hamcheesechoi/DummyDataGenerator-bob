#pragma once
#include "dummy_record.h"
#include <random>

class DummyGenerator {
public:
    DummyGenerator();

    std::vector<nlohmann::json> generate_records(const DummySchema& schema, int count) const;

private:
    nlohmann::json gen_record(const DummySchema& schema) const;
    nlohmann::json gen_field_value(const DummyField& field) const;

    std::string gen_name_ko() const;
    std::string gen_email() const;
    std::string gen_phone_kr() const;
    std::string gen_timestamp() const;
    std::string gen_date() const;
    std::string gen_company_kr() const;
    int         gen_int(int min_val, int max_val) const;
    double      gen_double(double min_val, double max_val) const;
    bool        gen_bool() const;
    std::string gen_enum(const std::vector<std::string>& values) const;

    mutable std::mt19937 rng_;
};
