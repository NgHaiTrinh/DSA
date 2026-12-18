#ifndef CORE_CLINIC_ENGINE_H
#define CORE_CLINIC_ENGINE_H

#include "Models.h"
#include "RecentList.h"
#include <string>

// LUU Y: Day la ban giao dien (Stub/Mock) cua ClinicEngine de Thanh vien 4
// bien dich va chay thu giao dien ConsoleMenu + RecentList doc lap (khong dung std::vector).
// Khi ghep nhom (ngay 19-20/12), Thanh vien 1 se thay bang ClinicEngine that
// tich hop HashTable (TV1), AppointmentIndex (TV2), TriageQueue (TV3),
// RecentList (TV4) va CsvStorage (TV2).

class ClinicEngine {
private:
    Patient** allPatients;
    int patientCount;
    int patientCapacity;
    Patient* currentPatient;
    RecentList recentList;
    int maxQueueLimit;

    void growPatientsArray() {
        int newCap = (patientCapacity == 0) ? 16 : patientCapacity * 2;
        Patient** newArr = new Patient*[newCap];
        for (int i = 0; i < patientCount; ++i) {
            newArr[i] = allPatients[i];
        }
        delete[] allPatients;
        allPatients = newArr;
        patientCapacity = newCap;
    }

public:
    explicit ClinicEngine(int maxQueue = 100)
        : allPatients(nullptr),
          patientCount(0),
          patientCapacity(0),
          currentPatient(nullptr),
          recentList(50),
          maxQueueLimit(maxQueue) {}

    ~ClinicEngine() {
        for (int i = 0; i < patientCount; ++i) {
            delete allPatients[i];
        }
        delete[] allPatients;
        allPatients = nullptr;
        patientCount = 0;
        patientCapacity = 0;
    }

    int getMaxQueueLimit() const { return maxQueueLimit; }

    int amountWaiting() const {
        int cnt = 0;
        for (int i = 0; i < patientCount; ++i) {
            if (allPatients[i]->trangThai == CHO_KHAM) cnt++;
        }
        return cnt;
    }

    bool isOverloaded() const {
        return amountWaiting() >= maxQueueLimit;
    }

    Patient* getCurrentPatient() const {
        return currentPatient;
    }

    bool dangKyKham(const std::string& id, const std::string& hoTen, int mucDoKhanCap, const Date& thoiDiem) {
        if (id.empty() || mucDoKhanCap < 1 || mucDoKhanCap > 5) return false;
        if (traCuuHoSo(id) != nullptr) return false;
        if (patientCount >= patientCapacity) {
            growPatientsArray();
        }
        Patient* p = new Patient();
        p->maBN = id;
        p->hoTen = hoTen;
        p->mucDoKhanCap = mucDoKhanCap;
        p->thoiDiemDangKy = thoiDiem;
        p->trangThai = CHO_KHAM;
        p->isPriority = false;
        p->heapIndex = -1;
        allPatients[patientCount++] = p;
        return true;
    }

    Patient* traCuuHoSo(const std::string& id) const {
        for (int i = 0; i < patientCount; ++i) {
            if (allPatients[i]->maBN == id) return allPatients[i];
        }
        return nullptr;
    }

    bool huyLuotKham(const std::string& id) {
        for (int i = 0; i < patientCount; ++i) {
            if (allPatients[i]->maBN == id) {
                if (allPatients[i]->trangThai != CHO_KHAM) return false;
                delete allPatients[i];
                allPatients[i] = allPatients[patientCount - 1];
                patientCount--;
                return true;
            }
        }
        return false;
    }

    Patient* goiBNTiepTheo() {
        if (currentPatient != nullptr && currentPatient->trangThai == DANG_KHAM) {
            currentPatient->trangThai = DA_KHAM;
            recentList.recordVisited(currentPatient);
            currentPatient = nullptr;
        }

        Patient* best = nullptr;
        for (int i = 0; i < patientCount; ++i) {
            Patient* p = allPatients[i];
            if (p->trangThai != CHO_KHAM) continue;
            if (best == nullptr) {
                best = p;
            } else {
                bool better = false;
                if (p->isPriority != best->isPriority) {
                    better = p->isPriority;
                } else if (p->mucDoKhanCap != best->mucDoKhanCap) {
                    better = p->mucDoKhanCap > best->mucDoKhanCap;
                } else {
                    better = p->thoiDiemDangKy < best->thoiDiemDangKy;
                }
                if (better) best = p;
            }
        }

        if (best != nullptr) {
            best->trangThai = DANG_KHAM;
            currentPatient = best;
        }
        return currentPatient;
    }

    bool tamHoan() {
        if (currentPatient == nullptr || currentPatient->trangThai != DANG_KHAM) return false;
        currentPatient->isPriority = true;
        currentPatient->trangThai = TAM_HOAN;
        currentPatient = nullptr;
        return true;
    }

    bool tiepTucKham(const std::string& id) {
        Patient* p = traCuuHoSo(id);
        if (p == nullptr || p->trangThai != TAM_HOAN) return false;
        p->trangThai = CHO_KHAM;
        return true;
    }

    bool capNhatMucDoUuTien(const std::string& id, int newLevel) {
        Patient* p = traCuuHoSo(id);
        if (p == nullptr || p->trangThai != CHO_KHAM || newLevel < 1 || newLevel > 5 || p->mucDoKhanCap == newLevel) {
            return false;
        }
        p->mucDoKhanCap = newLevel;
        return true;
    }

    int findInRange(const Date& fromDate, const Date& toDate, Patient* outBuffer[], int bufferCapacity) const {
        if (toDate < fromDate || outBuffer == nullptr || bufferCapacity <= 0) return 0;
        int count = 0;
        for (int i = 0; i < patientCount && count < bufferCapacity; ++i) {
            Patient* p = allPatients[i];
            // Chi dung operator< cua Models.h: fromDate <= d && d <= toDate
            if (!(p->thoiDiemDangKy < fromDate) && !(toDate < p->thoiDiemDangKy)) {
                // Chen tang dan theo thoiDiemDangKy (insertion sort tai cho)
                int pos = count;
                while (pos > 0 && p->thoiDiemDangKy < outBuffer[pos - 1]->thoiDiemDangKy) {
                    outBuffer[pos] = outBuffer[pos - 1];
                    pos--;
                }
                outBuffer[pos] = p;
                count++;
            }
        }
        return count;
    }

    int getRecentVisited(int k, Patient* outBuffer[], int bufferCapacity) const {
        return recentList.getRecent(k, outBuffer, bufferCapacity);
    }

    int recentCount() const {
        return recentList.size();
    }

    int getAllPatientsCount() const {
        return patientCount;
    }

    Patient* getPatientAt(int index) const {
        if (index < 0 || index >= patientCount) return nullptr;
        return allPatients[index];
    }

    // Stub luu/nap (TV2 se cung cap CsvStorage that khi ghep)
    bool loadFromFile(const std::string& /*filename*/) { return true; }
    bool saveToFile(const std::string& /*filename*/) const { return true; }
};

#endif // CORE_CLINIC_ENGINE_H
