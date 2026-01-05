#ifndef USER_H
#define USER_H

#include <string>
#include <fstream>
#include "KTP.h"
using namespace std;

// Base Class User (Admin, Kasir, Customer)
class User {
public:
    string username;
    string password;
    string role; // "admin", "kasir", "customer"
    
    User(string u = "", string p = "", string r = "") {
        username = u;
        password = p;
        role = r;
    }
    
    virtual void tampilkanInfo() {
        cout << "Username: " << username << " | Role: " << role << endl;
    }
};

// Customer dengan data KTP
class Customer : public User {
public:
    KTP dataKTP;
    bool isVIP;
    
    Customer(string u = "", string p = "") : User(u, p, "customer") {
        isVIP = false;
    }
    
    void setKTP(KTP ktp) {
        dataKTP = ktp;
    }
    
    void tampilkanInfo() {
        cout << "=== DATA CUSTOMER ===\n";
        cout << "Username: " << username << endl;
        cout << "Status: " << (isVIP ? "VIP" : "Regular") << endl;
        cout << "\n=== DATA KTP ===\n";
        dataKTP.tampilkan();
    }
};

// Node untuk Single Linked List User
struct NodeUser {
    string username;
    string password;
    string role;
    KTP dataKTP;
    bool isVIP;
    NodeUser* next;
};

// Linked List untuk manajemen user
class UserList {
private:
    NodeUser* head;
    
public:
    UserList() : head(NULL) {}
    
    void tambahUser(string user, string pass, string role) {
        NodeUser* baru = new NodeUser();
        baru->username = user;
        baru->password = pass;
        baru->role = role;
        baru->isVIP = false;
        baru->next = head;
        head = baru;
    }
    
    void tambahUserDenganKTP(string user, string pass, KTP ktp, bool vip = false) {
        NodeUser* baru = new NodeUser();
        baru->username = user;
        baru->password = pass;
        baru->role = "customer";
        baru->dataKTP = ktp;
        baru->isVIP = vip;
        baru->next = head;
        head = baru;
    }
    
    NodeUser* cariUser(string user, string pass) {
        NodeUser* temp = head;
        while(temp != NULL) {
            if(temp->username == user && temp->password == pass) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }
    
    NodeUser* getUser(string user) {
        NodeUser* temp = head;
        while(temp != NULL) {
            if(temp->username == user) return temp;
            temp = temp->next;
        }
        return NULL;
    }
    
    bool cekUsername(string user) {
        NodeUser* temp = head;
        while(temp != NULL) {
            if(temp->username == user) return true;
            temp = temp->next;
        }
        return false;
    }
    
    void tampilkanUser() {
        NodeUser* temp = head;
        cout << left << setw(20) << "Username" << setw(15) << "Role" << setw(10) << "VIP" << endl;
        cout << string(45, '-') << endl;
        while(temp != NULL) {
            cout << left << setw(20) << temp->username << setw(15) << temp->role 
                 << setw(10) << (temp->isVIP ? "Yes" : "No") << endl;
            temp = temp->next;
        }
    }
    
    bool hapusUser(string user) {
        if(head == NULL) return false;
        if(head->username == user) {
            NodeUser* temp = head;
            head = head->next;
            delete temp;
            return true;
        }
        NodeUser* temp = head;
        while(temp->next != NULL) {
            if(temp->next->username == user) {
                NodeUser* hapus = temp->next;
                temp->next = temp->next->next;
                delete hapus;
                return true;
            }
            temp = temp->next;
        }
        return false;
    }
    
    void simpanFile() {
        ofstream file("users.txt");
        NodeUser* temp = head;
        while(temp != NULL) {
            file << temp->username << "|" << temp->password << "|" << temp->role << "|"
                 << temp->dataKTP.nik << "|" << temp->dataKTP.namaLengkap << "|"
                 << temp->dataKTP.alamat << "|" << temp->dataKTP.tempatLahir << "|"
                 << temp->dataKTP.tanggalLahir << "|" << temp->isVIP << endl;
            temp = temp->next;
        }
        file.close();
    }
    
    void muatFile() {
        ifstream file("users.txt");
        if(file.is_open()) {
            string user, pass, role, nik, nama, alamat, tmpLahir, tglLahir;
            bool vip;
            
            while(getline(file, user, '|')) {
                getline(file, pass, '|');
                getline(file, role, '|');
                getline(file, nik, '|');
                getline(file, nama, '|');
                getline(file, alamat, '|');
                getline(file, tmpLahir, '|');
                getline(file, tglLahir, '|');
                file >> vip;
                file.ignore();
                
                NodeUser* baru = new NodeUser();
                baru->username = user;
                baru->password = pass;
                baru->role = role;
                baru->dataKTP = KTP(nik, nama, alamat, tmpLahir, tglLahir);
                baru->isVIP = vip;
                baru->next = head;
                head = baru;
            }
            file.close();
        }
    }
};

#endif