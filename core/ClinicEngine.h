#ifndef CLINIC_ENGINE_H
#define CLINIC_ENGINE_H

#include <string>
#include <vector>
#include "Models.h"
#include "HashTable.h"
#include "AppointmentIndex.h"
#include "TriageQueue.h"
#include "RecentList.h"

class ClinicEngine {
private:
    HashTable bangBam;
    AppointmentIndex chiMucLichHen;
    TriageQueue hangDoiCapCuu;
    RecentList danhSachVuaKham;

public:
    ClinicEngine() = default;

    bool themHoSo(Patient* benhNhan) {
        if (benhNhan == nullptr || benhNhan->maBN.empty()) {
            return false;
        }

        std::string maBN = benhNhan->maBN;
        if (!bangBam.insert(maBN, benhNhan)) {
            return false;
        }

        chiMucLichHen.insert(benhNhan);

        if (benhNhan->trangThai == CHO_KHAM) {
            if (!hangDoiCapCuu.add(benhNhan)) {
                chiMucLichHen.remove(benhNhan);
                bangBam.erase(maBN);
                return false;
            }
        }

        return true;
    }

    Patient* traCuuHoSo(const std::string& maBN) {
        if (maBN.empty()) {
            return nullptr;
        }

        std::string khoa = maBN;
        return bangBam.find(khoa);
    }

    bool tonTaiHoSo(const std::string& maBN) {
        return traCuuHoSo(maBN) != nullptr;
    }

    bool xoaHoSo(const std::string& maBN) {
        if (maBN.empty()) {
            return false;
        }

        Patient* benhNhan = traCuuHoSo(maBN);
        if (benhNhan == nullptr) {
            return false;
        }

        hangDoiCapCuu.removeAt(benhNhan);
        chiMucLichHen.remove(benhNhan);

        std::string khoa = maBN;
        return bangBam.erase(khoa);
    }

    std::vector<Patient*> locLichHen(const Date& tuNgay, const Date& denNgay) const {
        if (denNgay < tuNgay) {
            return {};
        }
        return chiMucLichHen.queryRange(tuNgay, denNgay);
    }

    Patient* xemBenhNhanUuTien() const {
        return hangDoiCapCuu.peek();
    }

    Patient* tiepNhanBenhNhanUuTien() {
        Patient* benhNhan = hangDoiCapCuu.poll();
        if (benhNhan != nullptr) {
            benhNhan->trangThai = DANG_KHAM;
        }
        return benhNhan;
    }

    bool capNhatMucDoKhanCap(const std::string& maBN, int mucDoMoi) {
        Patient* benhNhan = traCuuHoSo(maBN);
        if (benhNhan == nullptr) {
            return false;
        }
        return hangDoiCapCuu.updatePriority(benhNhan, mucDoMoi);
    }

    bool tamHoanKham(const std::string& maBN) {
        Patient* benhNhan = traCuuHoSo(maBN);
        if (benhNhan == nullptr || !hangDoiCapCuu.removeAt(benhNhan)) {
            return false;
        }
        benhNhan->trangThai = TAM_HOAN;
        return true;
    }

    bool tiepTucKham(const std::string& maBN) {
        Patient* benhNhan = traCuuHoSo(maBN);
        if (benhNhan == nullptr || benhNhan->trangThai != TAM_HOAN) {
            return false;
        }

        benhNhan->isPriority = true;
        benhNhan->trangThai = CHO_KHAM;
        return hangDoiCapCuu.add(benhNhan);
    }

    bool ghiNhanDaKham(const std::string& maBN) {
        Patient* benhNhan = traCuuHoSo(maBN);
        if (benhNhan == nullptr) {
            return false;
        }

        if (benhNhan->heapIndex >= 1) {
            hangDoiCapCuu.removeAt(benhNhan);
        }

        benhNhan->trangThai = DA_KHAM;
        danhSachVuaKham.recordVisited(benhNhan);
        return true;
    }

    int layDanhSachVuaKham(int soLuong, Patient* ketQua[], int sucChua) const {
        return danhSachVuaKham.getRecent(soLuong, ketQua, sucChua);
    }

    int soLichHen() const {
        return static_cast<int>(chiMucLichHen.size());
    }

    int soBenhNhanChoKham() const {
        return hangDoiCapCuu.getSize();
    }

    int soBenhNhanVuaKham() const {
        return danhSachVuaKham.size();
    }
};

#endif
