#pragma once
#include "i_dummy_repository.h"
#include "dummy_generator.h"

class DummyController {
public:
    explicit DummyController(IDummyRepository& repo);

    void add_schema();
    void list_schemas() const;
    void view_schema() const;
    void remove_schema();
    void generate_data();
    void list_datasets() const;
    void export_dataset() const;
    void load_example_schemas();

private:
    IDummyRepository& repo_;
    DummyGenerator    generator_;
};
