#pragma once
#include "i_dummy_repository.h"

class DummyRepository : public IDummyRepository {
public:
    explicit DummyRepository(const std::string& file_path);

    DummySchema                     add_schema(const std::string& name,
                                                const std::vector<DummyField>& fields) override;
    std::vector<DummySchema>        find_all_schemas() const override;
    std::optional<DummySchema>      find_schema_by_name(const std::string& name) const override;
    bool                            remove_schema(const std::string& name) override;

    GeneratedDataset                save_dataset(const std::string& schema_name,
                                                  const std::vector<nlohmann::json>& records) override;
    std::vector<GeneratedDataset>   find_all_datasets() const override;
    std::optional<GeneratedDataset> find_dataset_by_id(int id) const override;
    bool                            remove_dataset(int id) override;
    bool                            export_dataset(int id,
                                                    const std::string& out_path) const override;

private:
    std::string    file_path_;
    nlohmann::json load() const;
    void           save(const nlohmann::json& doc) const;
};
