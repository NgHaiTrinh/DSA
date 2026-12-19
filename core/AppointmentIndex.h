#ifndef APPOINTMENT_INDEX_H
#define APPOINTMENT_INDEX_H

#include <map>
#include <vector>
#include "Models.h"

class AppointmentIndex {
private:
    std::multimap<Date, Patient*> index;

public:
    bool insert(Patient* p) {
        if (p == nullptr) {
            return false;
        }
        index.insert({p->thoiDiemDangKy, p});
        return true;
    }

    bool remove(Patient* p) {
        if (p == nullptr) {
            return false;
        }
        // Toi uu: chi tim trong nhom co cung thoiDiemDangKy -> O(log N + k)
        auto range = index.equal_range(p->thoiDiemDangKy);
        for (auto it = range.first; it != range.second; ++it) {
            if (it->second == p) {
                index.erase(it);
                return true;
            }
        }
        return false;
    }

    bool updateTime(Patient* p, const Date& newTime) {
        if (p == nullptr) {
            return false;
        }
        remove(p);
        p->thoiDiemDangKy = newTime;
        index.insert({p->thoiDiemDangKy, p});
        return true;
    }

    std::vector<Patient*> queryRange(const Date& from, const Date& to) const {
        std::vector<Patient*> result;
        // Chan truong hop nhap nguoc khung gio (to < from)
        if (to < from) {
            return result;
        }

        auto itStart = index.lower_bound(from);
        auto itEnd = index.upper_bound(to);

        for (auto it = itStart; it != itEnd; ++it) {
            result.push_back(it->second);
        }
        return result;
    }

    std::size_t size() const {
        return index.size();
    }

    void clear() {
        index.clear();
    }
};

#endif
