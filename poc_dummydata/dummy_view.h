#pragma once
#include <vector>
#include "dummy_record.h"

void print_menu();
void print_field_type_menu();
void print_schema(const DummySchema& s);
void print_schemas(const std::vector<DummySchema>& schemas);
void print_dataset_summary(const GeneratedDataset& d);
void print_datasets(const std::vector<GeneratedDataset>& datasets);
void print_records_preview(const nlohmann::json& records, int max_count = 3);
