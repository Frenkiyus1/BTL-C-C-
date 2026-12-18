#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <random>

using namespace std;

random_device rd;//ham random
mt19937 gen(rd());//khai bao 1 lan

string user[50], pass[50], stk[50], mail[50], sdt[50], tempTien;
long long tien[50];
int soLuong = 0, id = -1, soMayMan = -1, chon =-1,chon1=-1;

string dep(long long n) {
    string s = to_string(n);
    string res = "";
    int dem = 0;

    for (int i = s.size() - 1; i >= 0; i--) {
        res = s[i] + res;
        dem++;
        if (dem % 3 == 0 && i > 0) {
            res = "," + res;
        }
    }
    return res;
}

void docdulieu()
{
    soLuong = 0;
    ifstream fileDoc("data.csv");
    if (!fileDoc) {
        ofstream fInit("data.csv");
        fInit << "admin,123456,19030001,50000000,admin@vbank.vn,0901234501\n";
        fInit << "user1,123456,19030002,10000000,user1@gmail.com,0901234502\n";
        fInit << "user2,123456,19030003,20000000,user2@gmail.com,0901234503\n";
        fInit << "user3,123456,19030004,5000000,user3@gmail.com,0901234504\n";
        fInit << "user4,123456,19030005,15000000,user4@gmail.com,0901234505\n";
        fInit << "user5,123456,19030006,8000000,user5@gmail.com,0901234506\n";
        fInit << "user6,123456,19030007,12000000,user6@gmail.com,0901234507\n";
        fInit << "user7,123456,19030008,30000000,user7@gmail.com,0901234508\n";
        fInit << "user8,123456,19030009,7500000,user8@gmail.com,0901234509\n";
        fInit << "user9,123456,19030010,25000000,user9@gmail.com,0901234510\n";
        fInit.close();
        fileDoc.open("data.csv");
    }
    while (getline(fileDoc, user[soLuong], ',') && getline(fileDoc, pass[soLuong], ',') &&
           getline(fileDoc, stk[soLuong], ',')  && getline(fileDoc, tempTien, ',') &&
           getline(fileDoc, mail[soLuong], ',') && getline(fileDoc, sdt[soLuong])) {
        if (!tempTien.empty()) {
            tien[soLuong] = stoll(tempTien);
            soLuong++;
        }
    }
    fileDoc.close();
}

string random(int a, int b, bool k)
{
    if (k == 0)
    {
        uniform_int_distribution<int> dis(a, b);
        return to_string(dis(gen));
    }
    else
    {
        long long mn = (a + 999) / 1000;
        long long mx = b / 1000;
        if (mn > mx) return to_string(a);
        uniform_int_distribution<long long> dis(mn, mx);
        return to_string(dis(gen) * 1000);
    }
}

void dangnhap()
{
    cout << "\n====================================================================\n";
    cout << "               V - B A N K   D I G I T A L   S Y S T E M            \n";
    cout << "====================================================================\n";
    cout << "|  [1] Dang nhap he thong                                          |\n";
    cout << "|  [2] Tao tai khoan moi                                           |\n";
    cout << "|  [3] Quen mat khau                                               |\n";
    cout << "|  [0] Thoat chuong trinh                                          |\n";
    cout << "====================================================================\n";
    cout << "Nhap lua chon: ";
    cin >> chon;
}

void ghide()
{
    ofstream fileGhi("data.csv");
    for (int i = 0; i < soLuong; i++) {
        fileGhi << user[i] << "," << pass[i] << "," << stk[i] << "," << tien[i] << "," << mail[i] << "," << sdt[i] << "\n";
    }
    fileGhi.close();
}

void tk1()
{
    string u, p;
    id = -1;
    cout << "Ten dang nhap : "; cin >> u;
    cout << "Mat khau      : "; cin >> p;
    for (int i = 0; i < soLuong; i++) {
        if (user[i] == u && pass[i] == p) id = i;
    }
    if (id == -1) {
        cout << ">> [!] Sai ten dang nhap hoac mat khau!\n";
    }
}

void tk2()
{
    cout << "Nhap ten dang nhap : "; cin >> user[soLuong];
    cout << "Nhap mat khau      : "; cin >> pass[soLuong];
    cout << "Nhap email         : "; cin >> mail[soLuong];
    cout << "Nhap so dien thoai : "; cin >> sdt[soLuong];
    stk[soLuong] = (soLuong + 1 < 10) ? ("1903000" + to_string(soLuong + 1)) : ("190300" + to_string(soLuong + 1));
    tien[soLuong] = 500000;
    id = soLuong;
    cout << ">> [OK] Tao thanh cong! STK cua ban la: " << stk[soLuong] << "\n";
    soLuong++;
}

void tk3()
{
    string u, emailNhap, sdtNhap;
    cout << "Nhap ten dang nhap : "; cin >> u;
    cout << "Nhap email dang ky : "; cin >> emailNhap;
    cout << "Nhap so dien thoai : "; cin >> sdtNhap;

    int viTri = -1;
    for (int i = 0; i < soLuong; i++) {
        if (user[i] == u && mail[i] == emailNhap && sdt[i] == sdtNhap) viTri = i;
    }

    if (viTri != -1) {
        id = viTri;
        cout << ">> Xac minh thanh cong! Nhap mat khau moi: ";
        cin >> pass[viTri];
        cout << ">> [OK] Doi mat khau thanh cong!\n";
    } else {
        id = -1;
        cout << ">> [!] Thong tin xac nhan khong chinh xac!\n";
    }
}

void dkhien()
{
    cout << "\n====================================================================\n";
    cout << "  Tai khoan: " << user[id] << "  |  STK: " << stk[id] << "  |  So du: " << dep(tien[id]) << " VND\n";
    cout << "====================================================================\n";
    cout << "|  [1] Thong tin tai khoan        |  [5] Mua ve may bay            |\n";
    cout << "|  [2] Nap tien                   |  [6] Con so may man (Xo so)    |\n";
    cout << "|  [3] Rut tien                   |  [7] Cong cu tinh lai kep      |\n";
    cout << "|  [4] Chuyen tien                |  [0] Dang xuat                 |\n";
    cout << "====================================================================\n";
    cout << "Nhap lua chon: ";
    cin >> chon1;
}

void giaodien()
{
    cout << "\n+------------------------------------------+\n";
    cout << "|           THONG TIN TAI KHOAN            |\n";
    cout << "+------------------------------------------+\n";
    cout << "  Ten dang nhap : " << user[id] << "\n";
    cout << "  Mat khau      : " << pass[id] << "\n";
    cout << "  So tai khoan  : " << stk[id] << "\n";
    cout << "  So du         : " << dep(tien[id]) << " VND\n";
    cout << "  Email         : " << mail[id] << "\n";
    cout << "  So dien thoai : " << sdt[id] << "\n";
    cout << "+------------------------------------------+\n";
}

void doimk()
{
    int doi;
    cout << "Ban muon doi mat khau khong? (1: Co / 0: Khong): ";
    cin >> doi;
    if (doi == 1) {
        cout << "Nhap mat khau moi: ";
        cin >> pass[id];
        cout << ">> [OK] Doi mat khau thanh cong!\n";
    }
}

void naptien()
{
    long long soTien;
    cout << "Nhap so tien muon nap (VND): ";
    cin >> soTien;
    if (soTien > 0) {
        tien[id] += soTien;
        cout << ">> [OK] Nap thanh cong " << dep(soTien) << " VND!\n";
    }
}

bool kt(string mk)
{
    if (mk != pass[id]) return 0;
    return 1;
}

void ruttien()
{
    long long soTien;
    cout << "Nhap so tien muon rut: ";
    cin >> soTien;
    if (soTien > 0 && soTien <= tien[id]) {
        tien[id] -= soTien;
        cout << ">> [OK] Rut thanh cong " << dep(soTien) << " VND!\n";
    } else {
        cout << ">> [!] So du khong du!\n";
    }
}

void cktien()
{
    string stkNhan;
    long long soTien;
    cout << "Nhap STK nguoi nhan: "; cin >> stkNhan;
    cout << "Nhap so tien chuyen: "; cin >> soTien;

    bool timThay = false;
    for (int i = 0; i < soLuong; i++) {
        if (stk[i] == stkNhan && i != id) {
            timThay = true;
            if (soTien > 0 && soTien <= tien[id]) {
                tien[id] -= soTien;
                tien[i] += soTien;
                cout << ">> [OK] Chuyen thanh cong cho " << user[i] << "!\n";
            } else {
                cout << ">> [!] So du khong du!\n";
            }
            break;
        }
    }
    if (!timThay) {
        cout << ">> [!] Khong tim thay STK nguoi nhan!\n";
    }
}

void muave()
{
    long long gia1 = stoll(random(1600000, 2000000, 1));
    long long gia2 = stoll(random(1000000, 1500000, 1));
    long long gia3 = stoll(random(3000000, 4000000, 1));

    cout << "\n+-----+------------------------+--------------------+\n";
    cout << "| [1] | Ha Noi - TP.HCM        | " << dep(gia1) << " VND |\n";
    cout << "| [2] | Ha Noi - Da Nang       | " << dep(gia2) << " VND |\n";
    cout << "| [3] | Ha Noi - Singapore     | " << dep(gia3) << " VND |\n";
    cout << "+-----+------------------------+--------------------+\n";
    int tuyen, soVe;
    cout << "Chon tuyen bay (1-3): "; cin >> tuyen;
    cout << "Nhap so luong ve    : "; cin >> soVe;

    long long gia = 0;
    if (tuyen == 1) gia = gia1;
    else if (tuyen == 2) gia = gia2;
    else if (tuyen == 3) gia = gia3;

    if (gia > 0 && soVe > 0 && tien[id] >= gia * soVe) {
        tien[id] -= gia * soVe;
        cout << ">> [OK] Dat ve thanh cong! Ve da gui ve: " << mail[id] << "\n";
    } else {
        cout << ">> [!] So du khong du hoac chon sai!\n";
    }
}

void mayman()
{
    if (tien[id] >= 50000) {
        int soChon;
        cout << "Gia ve 50,000 VND. Chon 1 so (0 - 99): ";
        cin >> soChon;
        tien[id] -= 50000;
        soMayMan = stoi(random(0, 99, 0));
        cout << ">> Ket qua quay so: [ " << soMayMan << " ]\n";
        if (soChon == soMayMan) {
            tien[id] += 3000000;
            cout << ">> CHUC MUNG! Ban trung 3,000,000 VND!\n";
        } else {
            cout << ">> Chuc ban may man lan sau!\n";
        }
    } else {
        cout << ">> [!] Khong du 50,000 VND!\n";
    }
}

void laikep()
{
    double goc, lai;
    int nam;
    cout << "Nhap so tien goc (VND): ";
    while (!(cin >> goc)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << ">> [!] So tien khong hop le! Nhap lai: ";
    }

    cout << "Nhap lai suat (%/nam) : ";
    while (1) {
        if (cin >> lai) {
            while (cin.peek() == ' ' || cin.peek() == '\t' || cin.peek() == '%') cin.ignore();
            if (cin.peek() == '\n' || cin.peek() == EOF) break;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << ">> [!] Lai suat khong hop le! Nhap lai (%/nam): ";
    }

    cout << "Nhap so nam gui       : ";
    while (!(cin >> nam)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << ">> [!] So nam khong hop le! Nhap lai: ";
    }

    cout << "\n+-------+------------------------+\n";
    cout << "|  Nam  |     Tong Tai San       |\n";
    cout << "+-------+------------------------+\n";
    for (int t = 1; t <= nam; t++) {
        long long tong = goc * pow(1 + lai / 100, t);
        cout << "| Nam " << t << "\t| " << dep(tong) << " VND\n";
    }
    cout << "+-------+------------------------+\n";
}

int main() {
    //g++ main.cpp -o VBank.exe - chay trong terminal de update exe 

    while (1)
    {
        docdulieu();
        id = -1;

        dangnhap();
        if (chon == 0) return 0;

        if (chon == 1) {
            tk1();
            if (id == -1) continue;
        }
        else if (chon == 2) {
            tk2();
            ghide();
        }
        else if (chon == 3) {
            tk3();
            ghide();
            continue;
        }
        else {
            continue;
        }

        while (1)
        {
            chon1 = -1;
            dkhien();

            if (chon1 == 0) {
                break;
            }
            else if (chon1 == 1) {
                giaodien();
                doimk();
            }
            else if (chon1 == 2) {
                naptien();
            }
            else if (chon1 >= 3 && chon1 <= 7) {
                string mk;
                cout << "Nhap mat khau de xac nhan: ";
                cin >> mk;
                if (kt(mk) == 0)
                {
                    cout << ">> [!] Sai mat khau! Huy giao dich.\n";
                    continue;
                }

                if (chon1 == 3) {
                    ruttien();
                }
                else if (chon1 == 4) {
                    cktien();
                }
                else if (chon1 == 5) {
                    muave();
                }
                else if (chon1 == 6) {
                    mayman();
                }
                else if (chon1 == 7) {
                    laikep();
                }
            }
            else {
                cout << ">> [!] Lua chon khong hop le!\n";
                continue;
            }

            ghide();
        }
    }
    return 0;
}