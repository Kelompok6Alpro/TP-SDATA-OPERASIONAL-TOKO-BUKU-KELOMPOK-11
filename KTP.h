#ifndef KTP_H
#define KTP_H

#include <string>
using namespace std;

// Class KTP untuk menyimpan data identitas customer
class KTP {
public:
    string nik;           // 16 digit NIK
    string namaLengkap;
    string alamat;
    string tempatLahir;
    string tanggalLahir;
    
    KTP() {
        nik = "";
        namaLengkap = "";
        alamat = "";
        tempatLahir = "";
        tanggalLahir = "";
    }
    
    KTP(string n, string nama, string almt, string tmpLahir, string tglLahir) {
        nik = n;
        namaLengkap = nama;
        alamat = almt;
        tempatLahir = tmpLahir;
        tanggalLahir = tglLahir;
    }
    
    // Validasi NIK harus 16 digit
    bool validasiNIK() {
        if(nik.length() != 16) return false;
        for(int i = 0; i < nik.length(); i++) {
            if(nik[i] < '0' || nik[i] > '9') return false;
        }
        return true;
    }
    
    void tampilkan() {
        cout << "NIK           : " << nik << endl;
        cout << "Nama Lengkap  : " << namaLengkap << endl;
        cout << "Tempat Lahir  : " << tempatLahir << endl;
        cout << "Tanggal Lahir : " << tanggalLahir << endl;
        cout << "Alamat        : " << alamat << endl;
    }
};

#endif