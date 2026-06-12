#include "console_io.h"
#include "dummy_view.h"
#include "dummy_controller.h"
#include "dummy_repository.h"
#include <functional>
#include <iostream>
#include <map>

int main() {
    setup_console();

    try {
        DummyRepository repo("dummy_data.json");
        DummyController ctrl(repo);

        const std::map<int, std::function<void()>> commands = {
            {1, [&]{ ctrl.add_schema();           }},
            {2, [&]{ ctrl.list_schemas();         }},
            {3, [&]{ ctrl.view_schema();          }},
            {4, [&]{ ctrl.remove_schema();        }},
            {5, [&]{ ctrl.generate_data();        }},
            {6, [&]{ ctrl.list_datasets();        }},
            {7, [&]{ ctrl.export_dataset();       }},
            {8, [&]{ ctrl.load_example_schemas(); }},
        };

        while (true) {
            print_menu();
            int choice = read_int("선택: ");

            if (choice == 0) {
                std::cout << "종료합니다.\n";
                break;
            }

            auto it = commands.find(choice);
            if (it != commands.end())
                it->second();
            else
                std::cout << "잘못된 선택입니다. 다시 입력해주세요.\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "[오류] " << e.what() << "\n";
        return 1;
    }
}
