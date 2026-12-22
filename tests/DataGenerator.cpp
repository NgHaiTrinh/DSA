#include "../core/Models.h"
#include <iostream>
#include <vector>
#include <random>
#include <string>
#include <iomanip>
#include <sstream>
#include <fstream>
using namespace std;

vector<Patient> generatePatients(int n) {
    vector<Patient> patients;
    mt19937 rng(random_device{}());
    uniform_int_distribution<int> khan_cap(1, 5);
    uniform_int_distribution<int> ngay(1, 28);
    uniform_int_distribution<int> thang(1, 12);
    uniform_int_distribution<int> gio(7, 19);
    uniform_int_distribution<int> phut(0, 59);
    uniform_int_distribution<int> trang_thai(0, 3);
    uniform_int_distribution<int> uu_tien(0, 1);
    string ho[] = { "Nguyen","Tran","Le","Pham","Hoang","Vo","Dang","Bui" };
    string ten[] = { "An","Binh","Cuong","Dung","Giang","Hanh","Khanh","Linh","Minh","Nam" };
    for (int i = 1; i <= n; i++) {
        Patient p;
        stringstream ma;
        ma << "BN" << setw(6) << setfill('0') << i;
        p.maBN = ma.str();
        p.hoTen = ho[rng() % 8] + " " + ten[rng() % 10];
        p.mucDoKhanCap = khan_cap(rng);
        p.thoiDiemDangKy.nam = 2026;
        p.thoiDiemDangKy.thang = thang(rng);
        p.thoiDiemDangKy.ngay = ngay(rng);
        p.thoiDiemDangKy.gio = gio(rng);
        p.thoiDiemDangKy.phut = phut(rng);
        p.trangThai = static_cast<TrangThai>(trang_thai(rng));
        p.isPriority = uu_tien(rng);
        p.heapIndex = -1;
        patients.push_back(p);
    }
    return patients;
}
string trangThaiToString(TrangThai t) {
    switch (t) {
        case CHO_KHAM:  return "CHO_KHAM";
        case TAM_HOAN:  return "TAM_HOAN";
        case DANG_KHAM: return "DANG_KHAM";
        case DA_KHAM:   return "DA_KHAM";
        default:        return "CHO_KHAM";
    }
}

void savePatientsToCSV(const string& filename, const vector<Patient>& patients) {
    ofstream out(filename);
    if (!out.is_open()) {
        cerr << "Khong mo duoc file: " << filename << "\n";
        return;
    }

    out << "maBN,hoTen,mucDoKhanCap,nam,thang,ngay,gio,phut,trangThai,isPriority\n";

    for (const auto& p : patients) {
        out << p.maBN << ","
            << p.hoTen << ","
            << p.mucDoKhanCap << ","
            << p.thoiDiemDangKy.nam << ","
            << p.thoiDiemDangKy.thang << ","
            << p.thoiDiemDangKy.ngay << ","
            << p.thoiDiemDangKy.gio << ","
            << p.thoiDiemDangKy.phut << ","
            << trangThaiToString(p.trangThai) << ","
            << p.isPriority << "\n";
    }
    out.close();
}

int main() {
    vector<Patient> patients10k = generatePatients(10000);
    vector<Patient> patients100k = generatePatients(100000);
    savePatientsToCSV("patients_10k.csv", patients10k);
    savePatientsToCSV("patients_100k.csv", patients100k);
    cout << "Da tao xong 2 bo du lieu!\n";
    return 0;
}

