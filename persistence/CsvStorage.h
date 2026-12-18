#ifndef CSV_STORAGE_H
#define CSV_STORAGE_H

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "../core/Models.h"

namespace CsvStorage {

inline std::string enumToString(TrangThai tt) {
    switch (tt) {
        case CHO_KHAM:  return "CHO_KHAM";
        case TAM_HOAN:  return "TAM_HOAN";
        case DANG_KHAM: return "DANG_KHAM";
        case DA_KHAM:   return "DA_KHAM";
        default:        return "CHO_KHAM";
    }
}

inline TrangThai stringToEnum(const std::string& s) {
    if (s == "CHO_KHAM")  return CHO_KHAM;
    if (s == "TAM_HOAN")  return TAM_HOAN;
    if (s == "DANG_KHAM") return DANG_KHAM;
    if (s == "DA_KHAM")   return DA_KHAM;
    return CHO_KHAM;
}

inline void saveToCSV(const std::string& filename, const std::vector<Patient>& patients) {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cout << "Loi: Khong mo duoc file de ghi!\n";
        return;
    }

    for (const auto& p : patients) {
        outFile << p.maBN << ","
                << p.hoTen << ","
                << p.mucDoKhanCap << ","
                << p.thoiDiemDangKy.nam << ","
                << p.thoiDiemDangKy.thang << ","
                << p.thoiDiemDangKy.ngay << ","
                << p.thoiDiemDangKy.gio << ","
                << p.thoiDiemDangKy.phut << ","
                << enumToString(p.trangThai) << ","
                << (p.isPriority ? 1 : 0) << "\n";
    }
    outFile.close();
}

inline std::vector<Patient> loadFromCSV(const std::string& filename) {
    std::vector<Patient> patients;
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cout << "Loi: Khong mo duoc file de doc!\n";
        return patients;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string token;
        Patient p;

        std::getline(ss, p.maBN, ',');
        std::getline(ss, p.hoTen, ',');

        std::getline(ss, token, ',');
        p.mucDoKhanCap = std::stoi(token);

        std::getline(ss, token, ',');
        p.thoiDiemDangKy.nam = std::stoi(token);

        std::getline(ss, token, ',');
        p.thoiDiemDangKy.thang = std::stoi(token);

        std::getline(ss, token, ',');
        p.thoiDiemDangKy.ngay = std::stoi(token);

        std::getline(ss, token, ',');
        p.thoiDiemDangKy.gio = std::stoi(token);

        std::getline(ss, token, ',');
        p.thoiDiemDangKy.phut = std::stoi(token);

        std::getline(ss, token, ',');
        p.trangThai = stringToEnum(token);

        std::getline(ss, token, ',');
        p.isPriority = (std::stoi(token) != 0);

        patients.push_back(p);
    }

    inFile.close();
    return patients;
}

} // namespace CsvStorage

#endif
