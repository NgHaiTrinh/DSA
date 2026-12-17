#ifndef MODELS_H
#define MODELS_H

#include <string>
struct Date{
    int nam = 0;
    int thang = 0;
    int ngay = 0;
    int gio = 0;
    int phut = 0;

    bool operator<(const Date& other) const{
        if (nam != other.nam){
            return nam < other.nam;
        }
        if (thang != other.thang){
            return thang < other.thang;
        }
        if (ngay != other.ngay){
            return ngay < other.ngay;
        }
        if (gio != other.gio){
            return gio < other.gio;
        }
        return phut < other.phut;
    }
};

enum TrangThai{
    CHO_KHAM,
    TAM_HOAN,
    DANG_KHAM,
    DA_KHAM
};

struct Patient{
    std::string maBN;
    std::string hoTen;
    int mucDoKhanCap = 1;
    Date thoiDiemDangKy;
    TrangThai trangThai = CHO_KHAM;
    bool isPriority = false;
    int heapIndex = -1;
};

#endif
