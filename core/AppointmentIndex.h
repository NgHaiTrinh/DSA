#ifndef APPOINTMENT_INDEX_H
#define APPOINTMENT_INDEX_H

#include <map>
#include <vector>
#include "Models.h"

class AppointmentIndex {
private:
    std::multimap<Date, Patient*> index;

public:
    void insert(Patient* p) {
        index.insert({p->thoiDiemDangKy, p});
    }

    bool remove(Patient* p) {
        // Phien ban dau: duyet tuan tu O(N)
        for (auto it = index.begin(); it != index.end(); ++it) {
            if (it->second == p) {
                index.erase(it);
                return true;
            }
        }
        return false;
    }

    std::vector<Patient*> queryRange(const Date& from, const Date& to) const {
        std::vector<Patient*> result;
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
