// Khai bao thu vien
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

// Tạo lớp đối tượng TaiKhoan
class TaiKhoan {
protected:
    string soTK;
    string tenChuTK;
    double soDu;

public:
    //Khoi tao mac dinh
    TaiKhoan() {
        soTK = "";
        tenChuTK = "";
        soDu = 0;
    }
    //Khoi tao co tham so
    TaiKhoan(string _soTK = "", string _tenChuTK = "", double _soDu = 0.0) {
        soTK = _soTK;
        tenChuTK = _tenChuTK;
        soDu = _soDu;
    }
    //Khoi tao sao chep
    TaiKhoan(const TaiKhoan& tk) {
        soTK = tk.soTK;
        tenChuTK = tk.tenChuTK;
        soDu = tk.soDu;
    }


    //getter - setter
    void setTaiKhoan(string _soTK, string _tenChuTK, double _soDu) {
        soTK = _soTK;
        tenChuTK = _tenChuTK;
        soDu = _soDu;
    }


    string getSoTK() { return soTK; }
    string getTenChuTK() { return tenChuTK; }
    double getSoDu() { return soDu; }

    // huy
    ~TaiKhoan() {};

    //PHUONG THUC DA HINH
    //Rut tien
    virtual bool rutTien(double soTien) = 0;
    //Hien thi thong tin tai khoan
    virtual void hienThiThongTin() = 0;

};

//========================= TAI KHOAN TIET KIEM =====================================
// tao lop doi tuong TaiKhoanTietKiem kế thừa TaiKhoan
class TaiKhoanTietKiem : public TaiKhoan {

private:
    double laiSuat;

public:
    //Khoi tao mac dinh
    // TaiKhoanTietKiem() : TaiKhoan() {
    //     laiSuat = 0;
    // }
    //Khoi tao co tham so
    TaiKhoanTietKiem(string _soTK = "", string _tenChuTK = "", double _soDu = 0.0, float _laiSuat = 0) : TaiKhoan(_soTK, _tenChuTK, _soDu)
    {
        laiSuat = _laiSuat;
    }
    //Khoi tao sao chep
    TaiKhoanTietKiem(const TaiKhoanTietKiem& tktk) :TaiKhoan(tktk) {
        laiSuat = tktk.laiSuat;
    }

    //getter - setter
    void setTKTK(double _laiSuat) {
        laiSuat = _laiSuat;
    }
    double getLaiSuat() { return  laiSuat; }

    //huy
    ~TaiKhoanTietKiem() {}
    // toan tu nhap - xuat
    friend ostream& operator<<(ostream& os, const TaiKhoanTietKiem& tk) {
        os << "So TK: " << tk.soTK
            << "\nTen Chu TK: " << tk.tenChuTK
            << "\nSo Du: " << tk.soDu
            << "\nLai Suat: " << tk.laiSuat;

        return os;
    }

    friend istream& operator>>(istream& is, TaiKhoanTietKiem& tk) {
        cout << "\n================================================================================\n";
        cout << "|                          NHAP THONG TIN TAI KHOAN TIET KIEM                  |\n";
        cout << "================================================================================\n";

        cout << "| " << left << setw(22) << "So Tai Khoan" << ": ";
        getline(is, tk.soTK);
        cout << "|\n";

        cout << "| " << left << setw(22) << "Ten Chu Tai Khoan" << ": ";
        getline(is, tk.tenChuTK);
        cout << "|\n";

        cout << "| " << left << setw(22) << "So Du" << ": ";
        is >> tk.soDu;
        cout << "|\n";

        cout << "| " << left << setw(22) << "Lai Suat (%)" << ": ";
        is >> tk.laiSuat;
        is.ignore();

        cout << "================================================================================\n";
        return is;
    }

    // rut tien
    bool rutTien(double soTien)  {
        if (soTien <= 0) {
            cout << "|=> Loi: So tien rut phai lon hon 0.                                             \n";
            cout << "================================================================================\n";
            return false;
        }

        if (soTien > soDu) {
            cout << "|=> Loi: Khong du so du de rut tien!                                             \n";
            cout << "================================================================================\n";
            return false;
        }

        soDu -= soTien;
        cout << "|=> Rut tien thanh cong. So du moi: " << fixed << setprecision(2)
            << setw(43 - to_string(int(soDu)).length()) << soDu << "\n";
        cout << "================================================================================\n";
        return true;
    }

    //hien thi thong tin
    void hienThiThongTin()  {
        cout << "\n================================================================================\n";
        cout << "|                           THONG TIN TAI KHOAN TIET KIEM                      |\n";
        cout << "================================================================================\n";
        cout << "| So Tai Khoan       : " << setw(50) << left << soTK << "      |\n";
        cout << "| Ten Chu Tai Khoan  : " << setw(50) << left << tenChuTK << "      |\n";
        cout << "| So Du              : " << setw(50) << left << fixed << setprecision(2) << soDu << "      |\n";
        cout << "| Lai Suat (%)       : " << setw(50) << left << fixed << setprecision(2) << laiSuat << "      |\n";
        cout << "================================================================================\n";
    }

    void ghiFile(const string& tenFile = "TietKiem.txt") {
        ofstream outFile(tenFile, ios::app);
        if (outFile.is_open()) {
            outFile << soTK << ","
                << tenChuTK << ","
                << fixed << setprecision(2) << soDu << ","
                << fixed << setprecision(2) << laiSuat << "\n";
            outFile.close();
        }
    }



    double tienLai(int soThang) {
        return (soDu * laiSuat * soThang) / 100;
    }
};

//========================= TAI KHOAN THANH TOAN =====================================
//tao lop doi tuong TaiKhoanThanhToan kế thừa TaiKhoan
class TaiKhoanThanhToan : public TaiKhoan {
private:
    double hanMucTinDung;

public:
    //Khoi tao co tham so
    TaiKhoanThanhToan(string _soTK = "", string _tenChuTK = "", double _soDu = 0.0, double _hanMucTinDung = 0.0) : TaiKhoan(_soTK, _tenChuTK, _soDu)
    {
        hanMucTinDung = _hanMucTinDung;
    }
    //Khoi tao sao chep
    TaiKhoanThanhToan(const TaiKhoanThanhToan& tktt) :TaiKhoan(tktt) {
        hanMucTinDung = tktt.hanMucTinDung;
    }

    //getter - setter
    void setTKTT(double _hanMucTinDung) {
        hanMucTinDung = _hanMucTinDung;
    }

    int getTKTT() { return hanMucTinDung; }

    //huy
    ~TaiKhoanThanhToan() {};

    // toan tu nhap - xuat
    friend ostream& operator<<(ostream& os, TaiKhoanThanhToan tt) {
        os << "So TK: " << tt.soTK
            << "\nTen Chu TK: " << tt.tenChuTK
            << "\nSo Du: " << tt.soDu
            << "\nHan Muc Tin Dung: " << tt.hanMucTinDung;

        return os;
    }

    friend istream& operator>>(istream& is, TaiKhoanThanhToan& tt) {
        cout << "\n================================================================================\n";
        cout << "|                          NHAP THONG TIN TAI KHOAN THANH TOAN                 |\n";
        cout << "================================================================================\n";

        cout << "| " << left << setw(22) << "So Tai Khoan" << ": ";
        getline(is, tt.soTK);
        cout << "|\n";

        cout << "| " << left << setw(22) << "Ten Chu Tai Khoan" << ": ";
        getline(is, tt.tenChuTK);
        cout << "|\n";

        cout << "| " << left << setw(22) << "So Du" << ": ";
        is >> tt.soDu;
        cout << "|\n";

        cout << "| " << left << setw(22) << "Han Muc Tin Dung" << ": ";
        is >> tt.hanMucTinDung;
        is.ignore(); // Bỏ ký tự newline còn sót sau khi nhập số

        cout << "================================================================================\n";
        return is;
    }


    // rut tien
    bool rutTien(double soTien) {
        if (soTien <= 0) {
            cout << "|=> Loi: So tien rut phai lon hon 0.                                             \n";
            cout << "================================================================================\n";
            return false;
        }

        if (soTien > soDu + hanMucTinDung) {
            cout << "|=> Loi: Vuot qua han muc tin dung.                                              \n";
            cout << "================================================================================\n";
            return false;
        }

        soDu -= soTien;
        cout << "|=> Rut tien thanh cong. So du moi: " << fixed << setprecision(2)
            << setw(43 - to_string(int(soDu)).length()) << soDu << "\n";
        cout << "================================================================================\n";
        return true;
    }


    void ghiFile(const string& tenFile = "ThanhToan.txt") {
        ofstream outFile(tenFile, ios::app);
        if (outFile.is_open()) {
            outFile << soTK << ","
                << tenChuTK << ","
                << fixed << setprecision(2) << soDu << ","
                << fixed << setprecision(2) << hanMucTinDung << "\n";
            outFile.close();
        }
    }


    void hienThiThongTin()  {
        cout << "\n================================================================================\n";
        cout << "|                          THONG TIN TAI KHOAN THANH TOAN                      |\n";
        cout << "================================================================================\n";
        cout << "| " << left << setw(22) << "So Tai Khoan" << ": " << setw(50) << soTK << "   |\n";
        cout << "| " << left << setw(22) << "Ten Chu Tai Khoan" << ": " << setw(50) << tenChuTK << "   |\n";
        cout << "| " << left << setw(22) << "So Du" << ": " << setw(50) << fixed << setprecision(2) << soDu << "   |\n";
        cout << "| " << left << setw(22) << "Han Muc Tin Dung" << ": " << setw(50) << fixed << setprecision(2) << hanMucTinDung << "   |\n";
        cout << "================================================================================\n";
    }

};




static void docFileTietKiem(vector<TaiKhoanTietKiem>& danhSach, const string& tenFile = "TietKiem.txt") {
    ifstream inFile(tenFile);
    if (!inFile.is_open()) return;

    while (!inFile.eof()) {
        string soTK, tenChuTK;
        double soDu, laiSuat;

        getline(inFile, soTK);
        if (soTK.empty()) break;
        getline(inFile, tenChuTK);
        inFile >> soDu >> laiSuat;
        inFile.ignore();
        string gach;
        getline(inFile, gach);

        TaiKhoanTietKiem tk(soTK, tenChuTK, soDu, laiSuat);
        danhSach.push_back(tk);
    }

    inFile.close();
}

static void docFileThanhToan(vector<TaiKhoanThanhToan>& danhSach, const string& tenFile = "ThanhToan.txt") {
    ifstream inFile(tenFile);
    if (!inFile.is_open()) return;

    while (!inFile.eof()) {
        string soTK, tenChuTK;
        double soDu, hanMuc;

        getline(inFile, soTK);
        if (soTK.empty()) break;
        getline(inFile, tenChuTK);
        inFile >> soDu >> hanMuc;
        inFile.ignore();
        string gach;
        getline(inFile, gach);

        TaiKhoanThanhToan tk(soTK, tenChuTK, soDu, hanMuc);
        danhSach.push_back(tk);
    }

    inFile.close();
}


int main() {
    vector<TaiKhoanTietKiem> danhSachTietKiem;
    vector<TaiKhoanThanhToan> danhSachThanhToan;

    docFileTietKiem(danhSachTietKiem);
    docFileThanhToan(danhSachThanhToan);
    

    cout << R"(
/==================================================================================================================\
|| _   _  ____ __  __ _   _ _____   ____    _    _   _ _  _____ _   _  ____   ______   ______ _____ _____ __  __  ||
||| | | |/ ___|  \/  | | | | ____| | __ )  / \  | \ | | |/ /_ _| \ | |/ ___| / ___\ \ / / ___|_   _| ____|  \/  | ||
||| |_| | |   | |\/| | | | |  _|   |  _ \ / _ \ |  \| | ' / | ||  \| | |  _  \___ \\ V /\___ \ | | |  _| | |\/| | ||
|||  _  | |___| |  | | |_| | |___  | |_) / ___ \| |\  | . \ | || |\  | |_| |  ___) || |  ___) || | | |___| |  | | ||
|||_| |_|\____|_|  |_|\___/|_____| |____/_/   \_\_| \_|_|\_\___|_| \_|\____| |____/ |_| |____/ |_| |_____|_|  |_| ||
\==================================================================================================================/
                        ==================== TAI KHOAN NGAN HANG ====================
)";
    cout << "\n";
    int chonLoaiTK;
    bool ketThucChuongTrinh = false;

    while (!ketThucChuongTrinh) {
        cout << "\n================================================================================\n";
        cout << "|                                MENU CHINH                                    |\n";
        cout << "|  0. Tao tai khoan TIET KIEM                                                  |\n";
        cout << "|  1. Tao tai khoan THANH TOAN                                                 |\n";
        cout << "|  2. Thoat chuong trinh                                                       |\n";
        cout << "================================================================================\n";
        cout << "Nhap lua chon: ";
        cin >> chonLoaiTK;
        cin.ignore(); 

        if (chonLoaiTK == 0) {
            TaiKhoanTietKiem tkTietKiem;
            cout << "\n=== Nhap thong tin Tai Khoan Tiet Kiem ===\n";
            cin >> tkTietKiem;

            int luaChon;
            bool thoatTaiKhoan = false;
            while (!thoatTaiKhoan) {
                cout << "\n================ MENU TAI KHOAN TIET KIEM ================\n";
                cout << "| 0. Rut tien                                            |\n";
                cout << "| 1. Hien thi thong tin                                  |\n";
                cout << "| 2. Quay lai menu chinh                                 |\n";
                cout << "==========================================================\n";
                cout << "Nhap lua chon: ";
                cin >> luaChon;

                switch (luaChon) {
                case 0: {
                    double soTien;
                    cout << "\n================================================================================\n";
                    cout << "|                           NHAP SO TIEN MUON RUT                              |\n";
                    cout << "================================================================================\n";
                    cout << "| So tien: ";
                    cin >> soTien;
                    cout << "================================================================================\n";

                    tkTietKiem.rutTien(soTien);
                    break;
                }
                case 1:
                    tkTietKiem.hienThiThongTin();
                    break;
                case 2:
                    thoatTaiKhoan = true;
                    tkTietKiem.ghiFile();
                    break;
                default:
                    cout << "Lua chon khong hop le!\n";
                }
            }

        }
        else if (chonLoaiTK == 1) {
            TaiKhoanThanhToan tkThanhToan;
            cout << "\n=== Nhap thong tin Tai Khoan Thanh Toan ===\n";
            cin >> tkThanhToan;

            int luaChon;
            bool thoatTaiKhoan = false;
            while (!thoatTaiKhoan) {
                cout << "\n=============== MENU TAI KHOAN THANH TOAN ===============\n";
                cout << "| 0. Rut tien                                            |\n";
                cout << "| 1. Hien thi thong tin                                  |\n";
                cout << "| 2. Quay lai menu chinh                                 |\n";
                cout << "==========================================================\n";
                cout << "Nhap lua chon: ";
                cin >> luaChon;

                switch (luaChon) {
                case 0: {
                    double soTien;
                    cout << "\n================================================================================\n";
                    cout << "|                           NHAP SO TIEN MUON RUT                               |\n";
                    cout << "================================================================================\n";
                    cout << "| So tien: ";
                    cin >> soTien;
                    cout << "================================================================================\n";

                    tkThanhToan.rutTien(soTien);
                    break;
                }
                case 1:
                    tkThanhToan.hienThiThongTin();
                    break;
                case 2:
                    thoatTaiKhoan = true;
                    tkThanhToan.ghiFile();
                    break;
                default:
                    cout << "Lua chon khong hop le!\n";
                }
            }

        }
        else if (chonLoaiTK == 2) {
            cout << "\n==================== KET THUC CHUONG TRINH ====================\n";
            ketThucChuongTrinh = true;
        }
        else {
            cout << "Lua chon khong hop le! Vui long chon lai.\n";
        }
    }

    return 0;
}
