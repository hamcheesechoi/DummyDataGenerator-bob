#include "dummy_view.h"
#include <iostream>
#include <iomanip>

void print_menu() {
    std::cout << "\n=============================\n"
              << "   더미 데이터 생성 도구\n"
              << "=============================\n"
              << "1. 스키마 추가\n"
              << "2. 스키마 목록\n"
              << "3. 스키마 상세 조회\n"
              << "4. 스키마 삭제\n"
              << "5. 더미 데이터 생성\n"
              << "6. 생성된 데이터셋 목록\n"
              << "7. 데이터셋 내보내기 (JSON)\n"
              << "8. 예제 스키마 로드\n"
              << "-----------------------------\n"
              << "0. 종료\n"
              << "=============================\n";
}

void print_field_type_menu() {
    std::cout << "  필드 타입:\n"
              << "    1. 한국 이름       (name_ko)\n"
              << "    2. 이메일          (email)\n"
              << "    3. 한국 전화번호   (phone_kr)\n"
              << "    4. 정수            (int)\n"
              << "    5. 실수            (double)\n"
              << "    6. 불리언          (bool)\n"
              << "    7. 열거형          (enum)\n"
              << "    8. 타임스탬프      (timestamp)\n"
              << "    9. 날짜            (date)\n"
              << "   10. 한국 회사명     (company_kr)\n";
}

void print_schema(const DummySchema& s) {
    std::cout << "  ID    : " << s.id << "\n"
              << "  이름  : " << s.name << "\n"
              << "  필드  : " << s.fields.size() << "개\n"
              << "  -------------------------\n";
    for (const auto& f : s.fields) {
        std::cout << "    [" << f.name << "] type=" << f.type;
        if (f.type == "int" || f.type == "double")
            std::cout << "  [" << f.min_val << " ~ " << f.max_val << "]";
        if (f.type == "enum" && !f.enum_values.empty()) {
            std::cout << "  {";
            for (size_t i = 0; i < f.enum_values.size(); ++i) {
                if (i) std::cout << ", ";
                std::cout << f.enum_values[i];
            }
            std::cout << "}";
        }
        std::cout << "\n";
    }
}

void print_schemas(const std::vector<DummySchema>& schemas) {
    if (schemas.empty()) {
        std::cout << "등록된 스키마가 없습니다.\n";
        return;
    }
    std::cout << "총 " << schemas.size() << "개 스키마\n"
              << "-----------------------------\n";
    for (const auto& s : schemas) {
        std::cout << "  [" << s.id << "] " << s.name
                  << "  (" << s.fields.size() << "개 필드)\n";
    }
}

void print_dataset_summary(const GeneratedDataset& d) {
    std::cout << "  ID           : " << d.id << "\n"
              << "  스키마       : " << d.schema_name << "\n"
              << "  생성일시     : " << d.generated_at << "\n"
              << "  레코드 수    : " << d.count << "개\n";
}

void print_datasets(const std::vector<GeneratedDataset>& datasets) {
    if (datasets.empty()) {
        std::cout << "생성된 데이터셋이 없습니다.\n";
        return;
    }
    std::cout << "총 " << datasets.size() << "개 데이터셋\n"
              << "-----------------------------\n";
    for (const auto& d : datasets) {
        std::cout << "  [" << d.id << "] "
                  << d.schema_name << "  "
                  << d.count << "건  "
                  << d.generated_at << "\n";
    }
}

void print_records_preview(const nlohmann::json& records, int max_count) {
    int shown = 0;
    for (const auto& rec : records) {
        if (shown >= max_count) break;
        std::cout << "  --- 레코드 " << (shown + 1) << " ---\n";
        for (auto it = rec.begin(); it != rec.end(); ++it) {
            std::cout << "    " << std::setw(16) << std::left << it.key()
                      << ": " << it.value().dump() << "\n";
        }
        ++shown;
    }
    int total = static_cast<int>(records.size());
    if (total > max_count)
        std::cout << "  ... 외 " << (total - max_count) << "건 생략\n";
}
