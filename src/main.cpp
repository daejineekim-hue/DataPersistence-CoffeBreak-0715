#include <iomanip>
#include <iostream>
#include <limits>

#include "repository/SampleRepository.h"

using persistence::model::Sample;
using persistence::repository::SampleRepository;

namespace {

void showList(const std::vector<Sample>& samples) {
    if (samples.empty()) {
        std::cout << "저장된 시료가 없습니다.\n";
        return;
    }
    std::cout << std::left << std::setw(10) << "ID" << std::setw(20) << "시료명"
               << std::setw(16) << "평균생산시간" << std::setw(10) << "수율" << "재고\n";
    for (const auto& s : samples) {
        std::cout << std::left << std::setw(10) << s.id << std::setw(20) << s.name
                   << std::setw(16) << s.avgProcessTimeMin << std::setw(10) << s.yieldRate
                   << s.stock << " ea\n";
    }
}

Sample promptSample() {
    Sample s;
    std::cout << "시료 ID       > ";
    std::getline(std::cin, s.id);
    std::cout << "시료명        > ";
    std::getline(std::cin, s.name);
    std::cout << "평균 생산시간(min) > ";
    std::cin >> s.avgProcessTimeMin;
    std::cout << "수율(0~1)     > ";
    std::cin >> s.yieldRate;
    std::cout << "초기 재고     > ";
    std::cin >> s.stock;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return s;
}

void showMenu() {
    std::cout << "\n---- 데이터 영속성 PoC (samples.json) ----\n";
    std::cout << " [1] 생성(Create)  [2] 전체 조회(Read)  [3] 단건 조회(Read)\n";
    std::cout << " [4] 수정(Update)  [5] 삭제(Delete)     [0] 종료\n";
    std::cout << "선택 > ";
}

}  // namespace

int main() {
    SampleRepository repo("data/samples.json");

    while (true) {
        showMenu();
        int choice = -1;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            choice = -1;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            Sample s = promptSample();
            repo.create(s);
            std::cout << "생성 완료: " << s.id << "\n";
        } else if (choice == 2) {
            showList(repo.readAll());
        } else if (choice == 3) {
            std::cout << "조회할 ID > ";
            std::string id;
            std::getline(std::cin, id);
            auto found = repo.readById(id);
            if (found) {
                showList({*found});
            } else {
                std::cout << "해당 ID의 시료가 없습니다: " << id << "\n";
            }
        } else if (choice == 4) {
            std::cout << "수정할 ID > ";
            std::string id;
            std::getline(std::cin, id);
            Sample updated = promptSample();
            updated.id = id;
            if (repo.update(id, updated)) {
                std::cout << "수정 완료: " << id << "\n";
            } else {
                std::cout << "해당 ID의 시료가 없습니다: " << id << "\n";
            }
        } else if (choice == 5) {
            std::cout << "삭제할 ID > ";
            std::string id;
            std::getline(std::cin, id);
            if (repo.remove(id)) {
                std::cout << "삭제 완료: " << id << "\n";
            } else {
                std::cout << "해당 ID의 시료가 없습니다: " << id << "\n";
            }
        } else if (choice == 0) {
            std::cout << "종료합니다. (data/samples.json 에 저장됨)\n";
            break;
        } else {
            std::cout << "잘못된 선택입니다.\n";
        }
    }

    return 0;
}
