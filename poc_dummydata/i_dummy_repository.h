#pragma once
#include <string>
#include <vector>
#include <optional>
#include "dummy_record.h"

class IDummyRepository {
public:
    virtual ~IDummyRepository() = default;

    virtual DummySchema                     add_schema(const std::string& name,
                                                        const std::vector<DummyField>& fields) = 0;
    virtual std::vector<DummySchema>        find_all_schemas() const = 0;
    virtual std::optional<DummySchema>      find_schema_by_name(const std::string& name) const = 0;
    virtual bool                            remove_schema(const std::string& name) = 0;

    virtual GeneratedDataset                save_dataset(const std::string& schema_name,
                                                          const std::vector<nlohmann::json>& records) = 0;
    virtual std::vector<GeneratedDataset>   find_all_datasets() const = 0;
    virtual std::optional<GeneratedDataset> find_dataset_by_id(int id) const = 0;
    virtual bool                            remove_dataset(int id) = 0;
    virtual bool                            export_dataset(int id,
                                                            const std::string& out_path) const = 0;
};
