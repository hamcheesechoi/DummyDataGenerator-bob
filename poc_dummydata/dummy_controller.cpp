#include "dummy_controller.h"
#include "dummy_view.h"
#include "console_io.h"
#include <iostream>
#include <sstream>

DummyController::DummyController(IDummyRepository& repo)
    : repo_(repo) {}

// ---------- 스키마 관리 ----------

void DummyController::add_schema() {
    std::string name = read_line("스키마 이름: ");
    if (name.empty()) {
        std::cout << "스키마 이름을 입력해주세요.\n";
        return;
    }
    if (repo_.find_schema_by_name(name)) {
        std::cout << "'" << name << "' 스키마가 이미 존재합니다.\n";
        return;
    }

    static const char* type_labels[] = {
        "", "name_ko", "email", "phone_kr", "int", "double",
        "bool", "enum", "timestamp", "date", "company_kr"
    };

    std::vector<DummyField> fields;
    while (true) {
        char yn = read_char("필드 추가 (y/n): ");
        if (yn != 'y' && yn != 'Y') break;

        DummyField f;
        f.name = read_line("  필드 이름: ");
        if (f.name.empty()) continue;

        print_field_type_menu();
        int type_choice = read_int("  타입 선택: ");
        if (type_choice < 1 || type_choice > 10) {
            std::cout << "  잘못된 선택입니다.\n";
            continue;
        }
        f.type = type_labels[type_choice];

        if (f.type == "int" || f.type == "double") {
            f.min_val = read_double("  최솟값: ");
            f.max_val = read_double("  최댓값: ");
        } else if (f.type == "enum") {
            std::string raw = read_line("  값 목록 (쉼표 구분): ");
            std::stringstream ss(raw);
            std::string token;
            while (std::getline(ss, token, ',')) {
                // 앞뒤 공백 제거
                size_t start = token.find_first_not_of(" \t");
                size_t end   = token.find_last_not_of(" \t");
                if (start != std::string::npos)
                    f.enum_values.push_back(token.substr(start, end - start + 1));
            }
        }
        fields.push_back(f);
    }

    if (fields.empty()) {
        std::cout << "필드가 없어 스키마를 저장하지 않았습니다.\n";
        return;
    }

    auto s = repo_.add_schema(name, fields);
    std::cout << "스키마 '" << s.name << "'이(가) 저장되었습니다. (ID=" << s.id << ", "
              << s.fields.size() << "개 필드)\n";
}

void DummyController::list_schemas() const {
    print_schemas(repo_.find_all_schemas());
}

void DummyController::view_schema() const {
    std::string name = read_line("스키마 이름: ");
    auto result = repo_.find_schema_by_name(name);
    if (!result) {
        std::cout << "'" << name << "' 스키마를 찾을 수 없습니다.\n";
        return;
    }
    print_schema(*result);

    // 해당 스키마로 생성된 데이터셋 목록
    std::vector<GeneratedDataset> related;
    for (const auto& d : repo_.find_all_datasets()) {
        if (d.schema_name == name)
            related.push_back(d);
    }

    if (related.empty()) {
        std::cout << "\n  아직 생성된 데이터셋이 없습니다.\n";
        return;
    }

    std::cout << "\n  ===== 생성된 데이터셋 (" << related.size() << "개) =====\n";
    for (const auto& d : related) {
        std::cout << "  [Dataset #" << d.id << "]  "
                  << d.count << "건  " << d.generated_at << "\n";
    }

    // 유효한 ID 집합 구성 후 프롬프트에 표시
    std::string valid_ids;
    for (size_t i = 0; i < related.size(); ++i) {
        if (i) valid_ids += ", ";
        valid_ids += std::to_string(related[i].id);
    }

    // 유효한 ID가 입력될 때까지 재시도
    std::optional<GeneratedDataset> ds;
    while (true) {
        int pick = read_int("\n  미리볼 데이터셋 ID [" + valid_ids + "] (0=건너뜀): ");
        if (pick == 0) return;

        for (const auto& d : related) {
            if (d.id == pick) { ds = d; break; }
        }
        if (ds) break;
        std::cout << "  잘못된 ID입니다. 목록의 ID만 입력할 수 있습니다. [" << valid_ids << "]\n";
    }

    int preview_count = read_int("  미리볼 레코드 수 (기본 5): ");
    if (preview_count <= 0) preview_count = 5;

    std::cout << "\n  [Dataset #" << ds->id << " 레코드 미리보기]\n";
    print_records_preview(ds->records, preview_count);
}

void DummyController::remove_schema() {
    std::string name = read_line("삭제할 스키마 이름: ");
    auto result = repo_.find_schema_by_name(name);
    if (!result) {
        std::cout << "'" << name << "' 스키마를 찾을 수 없습니다.\n";
        return;
    }
    char yn = read_char("정말 삭제하시겠습니까? (y/n): ");
    if (yn != 'y' && yn != 'Y') {
        std::cout << "취소되었습니다.\n";
        return;
    }
    repo_.remove_schema(name);
    std::cout << "'" << name << "' 스키마가 삭제되었습니다.\n";
}

// ---------- 데이터 생성 ----------

void DummyController::generate_data() {
    auto schemas = repo_.find_all_schemas();
    if (schemas.empty()) {
        std::cout << "등록된 스키마가 없습니다. 먼저 스키마를 추가하거나 예제 스키마를 로드하세요.\n";
        return;
    }

    print_schemas(schemas);
    std::string name = read_line("사용할 스키마 이름: ");
    auto schema = repo_.find_schema_by_name(name);
    if (!schema) {
        std::cout << "'" << name << "' 스키마를 찾을 수 없습니다.\n";
        return;
    }

    int count = read_int("생성할 레코드 수: ");
    if (count <= 0) {
        std::cout << "1 이상의 수를 입력해주세요.\n";
        return;
    }
    if (count > 100000) {
        std::cout << "최대 100,000건까지 생성 가능합니다.\n";
        return;
    }

    std::cout << "생성 중...\n";
    auto records = generator_.generate_records(*schema, count);
    auto dataset = repo_.save_dataset(schema->name, records);

    std::cout << "\n[생성 완료]\n";
    print_dataset_summary(dataset);
    std::cout << "\n[미리보기 (최대 3건)]\n";
    print_records_preview(dataset.records, 3);
}

// ---------- 데이터셋 관리 ----------

void DummyController::list_datasets() const {
    print_datasets(repo_.find_all_datasets());
}

void DummyController::export_dataset() const {
    auto datasets = repo_.find_all_datasets();
    if (datasets.empty()) {
        std::cout << "생성된 데이터셋이 없습니다.\n";
        return;
    }

    print_datasets(datasets);
    int id = read_int("내보낼 데이터셋 ID: ");
    auto result = repo_.find_dataset_by_id(id);
    if (!result) {
        std::cout << "ID=" << id << " 데이터셋을 찾을 수 없습니다.\n";
        return;
    }

    std::string default_path = result->schema_name + "_" + std::to_string(id) + ".json";
    std::cout << "출력 파일 경로 (기본값: " << default_path << "): ";
    std::string path;
    std::getline(std::cin, path);
    if (path.empty()) path = default_path;

    if (repo_.export_dataset(id, path))
        std::cout << "'" << path << "'에 내보내기 완료. (" << result->count << "건)\n";
    else
        std::cout << "내보내기에 실패했습니다.\n";
}

// ---------- 예제 스키마 ----------

void DummyController::load_example_schemas() {
    // 예제 1: member (DataPersistence-bob 대응)
    std::vector<DummyField> member_fields = {
        {"id",         "int",      1.0,      10000.0, {}},
        {"name",       "name_ko",  0.0,      0.0,     {}},
        {"email",      "email",    0.0,      0.0,     {}},
        {"phone",      "phone_kr", 0.0,      0.0,     {}},
        {"age",        "int",      18.0,     80.0,    {}},
        {"created_at", "timestamp",0.0,      0.0,     {}},
    };

    // 예제 2: sensor_data (DataMonitor-bob 대응)
    std::vector<DummyField> sensor_fields = {
        {"id",          "int",       1.0,   100000.0, {}},
        {"timestamp",   "timestamp", 0.0,   0.0,      {}},
        {"data_type",   "enum",      0.0,   0.0,      {"temperature", "cpu_usage", "memory", "humidity"}},
        {"value",       "double",    0.0,   100.0,    {}},
        {"unit",        "enum",      0.0,   0.0,      {"C", "%", "MB", "hPa"}},
        {"status",      "enum",      0.0,   0.0,      {"normal", "warning", "critical"}},
        {"description", "enum",      0.0,   0.0,      {"정상 범위", "주의 필요", "즉시 조치 필요"}},
    };

    // 예제 3: order (주문 데이터)
    std::vector<DummyField> order_fields = {
        {"id",         "int",    1.0,      99999.0,   {}},
        {"customer",   "name_ko",0.0,      0.0,       {}},
        {"product",    "enum",   0.0,      0.0,       {"노트북", "스마트폰", "태블릿", "이어폰", "스마트워치"}},
        {"quantity",   "int",    1.0,      10.0,      {}},
        {"price",      "double", 10000.0,  2000000.0, {}},
        {"status",     "enum",   0.0,      0.0,       {"pending", "processing", "shipped", "delivered", "cancelled"}},
        {"order_date", "date",   0.0,      0.0,       {}},
        {"company",    "company_kr", 0.0,  0.0,       {}},
    };

    const struct { const char* name; std::vector<DummyField>* fields; } examples[] = {
        {"member",      &member_fields},
        {"sensor_data", &sensor_fields},
        {"order",       &order_fields},
    };

    int loaded = 0, skipped = 0;
    for (const auto& ex : examples) {
        if (repo_.find_schema_by_name(ex.name)) {
            std::cout << "[건너뜀] '" << ex.name << "' 스키마가 이미 존재합니다.\n";
            ++skipped;
        } else {
            auto s = repo_.add_schema(ex.name, *ex.fields);
            std::cout << "[추가됨] '" << s.name << "' (" << s.fields.size() << "개 필드)\n";
            ++loaded;
        }
    }
    std::cout << loaded << "개 로드, " << skipped << "개 건너뜀.\n";
}
