
#ifndef CLINIC_ENGINE_H
#define CLINIC_ENGINE_H

#include <string>
#include <vector>
#include "Models.h"
#include "HashTable.h"
#include "AppointmentIndex.h"
#include "TriageQueue.h"
#include "RecentList.h"

class CsvStorage;

class ClinicEngine {
    friend class CsvStorage;

private:
    HashTable bangBam;
    AppointmentIndex chiMucLichHen;
    TriageQueue hangDoiCapCuu;
    RecentList danhSachVuaKham;

    std::vector<Patient*> danhSachHoSo;
    Patient* benhNhanDangKham = nullptr;

    static constexpr int MAX_QUEUE_LIMIT = 10000;

    static bool isLeapYear(int year) {
        return (year % 4 == 0 && year % 100 != 0) ||
               (year % 400 == 0);
    }

    static bool isValidDate(const Date& d) {
        if (d.nam < 1900 || d.thang < 1 || d.thang > 12)
            return false;

        if (d.gio < 0 || d.gio > 23 ||
            d.phut < 0 || d.phut > 59)
            return false;

        int daysInMonth[] = {
            0, 31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        };

        if (isLeapYear(d.nam)) {
            daysInMonth[2] = 29;
        }

        return d.ngay >= 1 &&
               d.ngay <= daysInMonth[d.thang];
    }

    static bool isValidStatus(TrangThai tt) {
        return tt == CHO_KHAM ||
               tt == TAM_HOAN ||
               tt == DANG_KHAM ||
               tt == DA_KHAM;
    }

    bool themBenhNhanVaoHeThong(Patient* p) {
        if (p == nullptr ||
            p->maBN.empty() ||
            p->hoTen.empty() ||
            p->mucDoKhanCap < 1 ||
            p->mucDoKhanCap > 5 ||
            !isValidDate(p->thoiDiemDangKy) ||
            !isValidStatus(p->trangThai)) {
            return false;
        }

        if (bangBam.find(p->maBN) != nullptr) {
            return false;
        }

        // Chi cho phep mot benh nhan dang kham
        if (p->trangThai == DANG_KHAM &&
            benhNhanDangKham != nullptr) {
            return false;
        }

        // Kiem tra gioi han hang doi
        if (p->trangThai == CHO_KHAM &&
            isOverloaded()) {
            return false;
        }

        if (!bangBam.insert(p->maBN, p)) {
            return false;
        }

        chiMucLichHen.insert(p);
        danhSachHoSo.push_back(p);

        if (p->trangThai == CHO_KHAM) {
            if (!hangDoiCapCuu.add(p)) {
                chiMucLichHen.remove(p);
                bangBam.erase(p->maBN);
                danhSachHoSo.pop_back();
                return false;
            }
        }
        else if (p->trangThai == DANG_KHAM) {
            benhNhanDangKham = p;
        }
        else if (p->trangThai == DA_KHAM) {
            danhSachVuaKham.recordVisited(p);
        }

        return true;
    }

public:
    ClinicEngine() = default;

    ClinicEngine(const ClinicEngine&) = delete;
    ClinicEngine& operator=(const ClinicEngine&) = delete;

    ~ClinicEngine() {
        for (Patient* p : danhSachHoSo) {
            delete p;
        }
    }

    // Dang ky benh nhan
    bool dangKyKham(const std::string& maBN,
                    const std::string& hoTen,
                    int mucDoKhanCap,
                    const Date& thoiDiem) {

        if (maBN.empty() || hoTen.empty()) return false;
        if (mucDoKhanCap < 1 || mucDoKhanCap > 5) return false;
        if (!isValidDate(thoiDiem)) return false;
        if (bangBam.find(maBN) != nullptr) return false;
        if (isOverloaded()) return false;

        Patient* p = new Patient;

        p->maBN = maBN;
        p->hoTen = hoTen;
        p->mucDoKhanCap = mucDoKhanCap;
        p->thoiDiemDangKy = thoiDiem;
        p->trangThai = CHO_KHAM;
        p->isPriority = false;

        if (!themBenhNhanVaoHeThong(p)) {
            delete p;
            return false;
        }

        return true;
    }

    // Tra cuu ho so
    Patient* traCuuHoSo(const std::string& maBN) const {
        if (maBN.empty()) return nullptr;
        return bangBam.find(maBN);
    }

    bool tonTaiHoSo(const std::string& maBN) const {
        return traCuuHoSo(maBN) != nullptr;
    }

    // So luong benh nhan dang cho
    int amountWaiting() const {
        return hangDoiCapCuu.getSize();
    }

    int getMaxQueueLimit() const {
        return MAX_QUEUE_LIMIT;
    }

    bool isOverloaded() const {
        return amountWaiting() >= getMaxQueueLimit();
    }

    // Goi benh nhan tiep theo
    Patient* goiBNTiepTheo() {
        if (benhNhanDangKham != nullptr) return nullptr;

        Patient* p = hangDoiCapCuu.poll();

        if (p != nullptr) {
            p->trangThai = DANG_KHAM;
            benhNhanDangKham = p;
        }

        return p;
    }

    Patient* tiepNhanBenhNhanUuTien() {
        return goiBNTiepTheo();
    }

    Patient* xemBenhNhanUuTien() const {
        return hangDoiCapCuu.peek();
    }

    // Huy luot kham
    bool huyLuotKham(const std::string& maBN) {
        Patient* p = traCuuHoSo(maBN);

        if (p == nullptr || p->trangThai != CHO_KHAM) {
            return false;
        }

        if (!hangDoiCapCuu.removeAt(p)) return false;

        chiMucLichHen.remove(p);
        bangBam.erase(maBN);

        for (std::size_t i = 0; i < danhSachHoSo.size(); ++i) {
            if (danhSachHoSo[i] == p) {
                danhSachHoSo[i] = danhSachHoSo.back();
                danhSachHoSo.pop_back();
                break;
            }
        }

        delete p;
        return true;
    }

    bool xoaHoSo(const std::string& maBN) {
        return huyLuotKham(maBN);
    }

    // Tam hoan benh nhan dang kham
    bool tamHoan() {
        if (benhNhanDangKham == nullptr) return false;

        benhNhanDangKham->trangThai = TAM_HOAN;
        benhNhanDangKham->isPriority = true;
        benhNhanDangKham = nullptr;

        return true;
    }

    bool tamHoanKham(const std::string& maBN) {
        Patient* p = traCuuHoSo(maBN);

        if (p == nullptr) return false;

        if (p->trangThai == CHO_KHAM) {
            if (!hangDoiCapCuu.removeAt(p)) return false;
        }
        else if (p->trangThai == DANG_KHAM) {
            if (benhNhanDangKham != p) return false;
            benhNhanDangKham = nullptr;
        }
        else {
            return false;
        }

        p->trangThai = TAM_HOAN;
        p->isPriority = true;

        return true;
    }

    // Tiep tuc kham
    bool tiepTucKham(const std::string& maBN) {
        Patient* p = traCuuHoSo(maBN);

        if (p == nullptr || p->trangThai != TAM_HOAN) {
            return false;
        }

        if (isOverloaded()) return false;

        p->isPriority = true;

        if (!hangDoiCapCuu.add(p)) return false;

        p->trangThai = CHO_KHAM;
        return true;
    }

    // Cap nhat muc do khan cap
    bool capNhatMucDoUuTien(const std::string& maBN, int mucDoMoi) {
        Patient* p = traCuuHoSo(maBN);

        if (p == nullptr || p->trangThai != CHO_KHAM) return false;
        if (mucDoMoi < 1 || mucDoMoi > 5) return false;

        return hangDoiCapCuu.updatePriority(p, mucDoMoi);
    }

    bool capNhatMucDoKhanCap(const std::string& maBN, int mucDoMoi) {
        return capNhatMucDoUuTien(maBN, mucDoMoi);
    }

    // Loc lich hen
    std::vector<Patient*> locLichHen(const Date& tuNgay,
                                     const Date& denNgay) const {
        if (denNgay < tuNgay) return {};
        return chiMucLichHen.queryRange(tuNgay, denNgay);
    }

    int findInRange(const Date& tuNgay,
                    const Date& denNgay,
                    Patient* ketQua[],
                    int sucChua) const {

        if (ketQua == nullptr || sucChua <= 0) return 0;

        std::vector<Patient*> ketQuaLoc = locLichHen(tuNgay, denNgay);

        int count = 0;

        for (Patient* p : ketQuaLoc) {
            if (count >= sucChua) break;
            ketQua[count++] = p;
        }

        return count;
    }

    // Danh sach vua kham
    int recentCount() const {
        return danhSachVuaKham.size();
    }

    int getRecentVisited(int soLuong,
                         Patient* ketQua[],
                         int sucChua) const {
        return danhSachVuaKham.getRecent(soLuong, ketQua, sucChua);
    }

    int layDanhSachVuaKham(int soLuong,
                           Patient* ketQua[],
                           int sucChua) const {
        return getRecentVisited(soLuong, ketQua, sucChua);
    }

    // Ghi nhan da kham
    bool ghiNhanDaKham(const std::string& maBN) {
        Patient* p = traCuuHoSo(maBN);

        if (p == nullptr) return false;

        if (p->trangThai == DANG_KHAM) {
            if (benhNhanDangKham != p) return false;
            benhNhanDangKham = nullptr;
        }
        else if (p->trangThai == CHO_KHAM) {
            if (!hangDoiCapCuu.removeAt(p)) return false;
        }
        else {
            return false;
        }

        p->trangThai = DA_KHAM;
        danhSachVuaKham.recordVisited(p);

        return true;
    }

    // Lay thong tin benh nhan
    int getAllPatientsCount() const {
        return static_cast<int>(danhSachHoSo.size());
    }

    Patient* getPatientAt(int index) const {
        if (index < 0 || index >= getAllPatientsCount()) {
            return nullptr;
        }

        return danhSachHoSo[index];
    }

    Patient* getCurrentPatient() const {
        return benhNhanDangKham;
    }

    int soLichHen() const {
        return static_cast<int>(chiMucLichHen.size());
    }

    int soBenhNhanChoKham() const {
        return amountWaiting();
    }

    int soBenhNhanVuaKham() const {
        return recentCount();
    }
};

#endif
