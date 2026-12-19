#ifndef CSV_STORAGE_H
#define CSV_STORAGE_H

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "../core/Models.h"
#include "../core/ClinicEngine.h"

class CsvStorage {
private:
    static std::string enumToString(TrangThai tt) {
        switch (tt) {
            case CHO_KHAM:  return "CHO_KHAM";
            case TAM_HOAN:  return "TAM_HOAN";
            case DANG_KHAM: return "DANG_KHAM";
            case DA_KHAM:   return "DA_KHAM";
            default:        return "CHO_KHAM";
        }
    }

    static bool tryParseEnum(const std::string& s, TrangThai& out) {
        if (s == "CHO_KHAM")  { out = CHO_KHAM;  return true; }
        if (s == "TAM_HOAN")  { out = TAM_HOAN;  return true; }
        if (s == "DANG_KHAM") { out = DANG_KHAM; return true; }
        if (s == "DA_KHAM")   { out = DA_KHAM;   return true; }
        return false;
    }

public:
    static bool saveToCSV(const ClinicEngine& engine, const std::string& filename) {
        std::ofstream outFile(filename);
        if (!outFile.is_open()) {
            return false;
        }

        // Ghi dong tieu de de file CSV de doc va dong bo
        outFile << "maBN,hoTen,mucDoKhanCap,nam,thang,ngay,gio,phut,trangThai,isPriority\n";

        for (const Patient* p : engine.danhSachHoSo) {
            if (p == nullptr) continue;
            outFile << p->maBN << ","
                    << p->hoTen << ","
                    << p->mucDoKhanCap << ","
                    << p->thoiDiemDangKy.nam << ","
                    << p->thoiDiemDangKy.thang << ","
                    << p->thoiDiemDangKy.ngay << ","
                    << p->thoiDiemDangKy.gio << ","
                    << p->thoiDiemDangKy.phut << ","
                    << enumToString(p->trangThai) << ","
                    << (p->isPriority ? 1 : 0) << "\n";
        }

        outFile.flush();
        return outFile.good();
    }

    static bool loadFromCSV(ClinicEngine& engine,
                            const std::string& filename,
                            int* skippedLines = nullptr) {
        if (skippedLines != nullptr) {
            *skippedLines = 0;
        }

        std::ifstream inFile(filename);
        if (!inFile.is_open()) {
            return false;
        }

        std::string line;
        bool isFirstLine = true;

        while (std::getline(inFile, line)) {
            // Bo ky tu '\r' neu file CSV duoc tao tren Windows
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.empty()) {
                continue;
            }

            // Bo qua dong tieu de (header) o dong dau tien
            if (isFirstLine) {
                isFirstLine = false;
                if (line.rfind("maBN,", 0) == 0) {
                    continue;
                }
            }

            std::vector<std::string> cols;
            std::stringstream ss(line);
            std::string token;
            while (std::getline(ss, token, ',')) {
                cols.push_back(token);
            }

            if (cols.size() != 10) {
                if (skippedLines != nullptr) ++(*skippedLines);
                continue;
            }

            Patient* p = new Patient;
            try {
                p->maBN = cols[0];
                p->hoTen = cols[1];
                p->mucDoKhanCap = std::stoi(cols[2]);
                p->thoiDiemDangKy.nam = std::stoi(cols[3]);
                p->thoiDiemDangKy.thang = std::stoi(cols[4]);
                p->thoiDiemDangKy.ngay = std::stoi(cols[5]);
                p->thoiDiemDangKy.gio = std::stoi(cols[6]);
                p->thoiDiemDangKy.phut = std::stoi(cols[7]);

                TrangThai parsedStatus;
                if (!tryParseEnum(cols[8], parsedStatus)) {
                    delete p;
                    if (skippedLines != nullptr) ++(*skippedLines);
                    continue;
                }
                p->trangThai = parsedStatus;

                int priorityFlag = std::stoi(cols[9]);
                p->isPriority = (priorityFlag != 0);
                p->heapIndex = -1;

                if (!engine.themBenhNhanVaoHeThong(p)) {
                    delete p;
                    if (skippedLines != nullptr) ++(*skippedLines);
                }
            } catch (...) {
                delete p;
                if (skippedLines != nullptr) ++(*skippedLines);
            }
        }

        return true;
    }
};

#endif
