#ifndef REFUNDSTACK_H
#define REFUNDSTACK_H

#include <string>
#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;

// Data permintaan refund
struct PermintaanRefund {
    string nomorRefund;
    string username;
    string kodeBarang;
    string namaBarang;
    int jumlah;
    double totalRefund;
    string alasan;
    string tanggal;
    string status; // "pending", "approved", "rejected"
};

// Stack untuk mengelola permintaan refund
// PRINSIP LIFO: Refund request terbaru diproses duluan
class RefundStack {
private:
    int top;
    int maxSize;
    PermintaanRefund* data;
    int nomorUrut;
    
public:
    RefundStack(int size = 50) {
        maxSize = size;
        data = new PermintaanRefund[maxSize];
        top = -1;
        nomorUrut = 1;
    }
    
    ~RefundStack() {
        delete[] data;
    }
    
    bool isEmpty() {
        return (top == -1);
    }
    
    bool isFull() {
        return (top == maxSize - 1);
    }
    
    // Push: Tambah permintaan refund baru (masuk ke top stack)
    bool push(string user, string kodeBrg, string namaBrg, int jml, double total, string alasan) {
        if(isFull()) {
            cout << "Stack penuh! Tidak dapat menambah refund.\n";
            return false;
        }
        
        top++;
        
        // Generate nomor refund
        data[top].nomorRefund = "REF" + to_string(nomorUrut);
        nomorUrut++;
        
        data[top].username = user;
        data[top].kodeBarang = kodeBrg;
        data[top].namaBarang = namaBrg;
        data[top].jumlah = jml;
        data[top].totalRefund = total;
        data[top].alasan = alasan;
        data[top].status = "pending";
        
        // Set tanggal
        time_t now = time(0);
        char buffer[80];
        struct tm* timeinfo = localtime(&now);
        strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", timeinfo);
        data[top].tanggal = string(buffer);
        
        return true;
    }
    
    // Pop: Ambil dan hapus refund teratas (LIFO - yang terbaru)
    PermintaanRefund pop() {
        if(isEmpty()) {
            PermintaanRefund empty;
            empty.nomorRefund = "";
            return empty;
        }
        
        PermintaanRefund item = data[top];
        top--;
        return item;
    }
    
    // Peek: Lihat refund teratas tanpa menghapus
    PermintaanRefund peek() {
        if(isEmpty()) {
            PermintaanRefund empty;
            empty.nomorRefund = "";
            return empty;
        }
        return data[top];
    }
    
    // Tampilkan semua permintaan refund
    void tampilkanRefund() {
        if(isEmpty()) {
            cout << "Tidak ada permintaan refund.\n";
            return;
        }
        
        cout << "\n=== DAFTAR PERMINTAAN REFUND (LIFO - Terbaru di Atas) ===\n";
        cout << string(90, '=') << endl;
        
        for(int i = top; i >= 0; i--) {
            cout << "\n[" << (top - i + 1) << "] Nomor: " << data[i].nomorRefund 
                 << " | User: " << data[i].username << endl;
            cout << "    Barang: " << data[i].namaBarang << " (x" << data[i].jumlah << ")" << endl;
            cout << "    Total Refund: Rp " << data[i].totalRefund << endl;
            cout << "    Alasan: " << data[i].alasan << endl;
            cout << "    Tanggal: " << data[i].tanggal << endl;
            cout << "    Status: " << data[i].status << endl;
            cout << string(90, '-') << endl;
        }
        
        cout << "\nTotal permintaan: " << (top + 1) << endl;
    }
    
    // Proses refund teratas (Admin)
    bool prosesRefundTeratas(bool approve, BSTBuku& bukuBST) {
        if(isEmpty()) {
            cout << "Tidak ada permintaan refund.\n";
            return false;
        }
        
        PermintaanRefund refund = pop();
        
        cout << "\n=== PROSES REFUND ===\n";
        cout << "Nomor Refund: " << refund.nomorRefund << endl;
        cout << "User: " << refund.username << endl;
        cout << "Barang: " << refund.namaBarang << " (x" << refund.jumlah << ")" << endl;
        cout << "Total: Rp " << refund.totalRefund << endl;
        cout << "Alasan: " << refund.alasan << endl;
        
        if(approve) {
            // Kembalikan stok
            bukuBST.tambahStok(refund.kodeBarang, refund.jumlah);
            cout << "\n>> REFUND DISETUJUI <<\n";
            cout << "Stok telah dikembalikan.\n";
            return true;
        } else {
            cout << "\n>> REFUND DITOLAK <<\n";
            return false;
        }
    }
    
    int getJumlahRefund() {
        return top + 1;
    }
    
    void simpanFile() {
        ofstream file("refund.txt");
        for(int i = 0; i <= top; i++) {
            file << data[i].nomorRefund << "|" << data[i].username << "|"
                 << data[i].kodeBarang << "|" << data[i].namaBarang << "|"
                 << data[i].jumlah << "|" << data[i].totalRefund << "|"
                 << data[i].alasan << "|" << data[i].tanggal << "|"
                 << data[i].status << endl;
        }
        file.close();
    }
    
    void muatFile() {
        ifstream file("refund.txt");
        if(file.is_open()) {
            string nomor, user, kodeBrg, namaBrg, alasan, tgl, status;
            int jml;
            double total;
            
            while(getline(file, nomor, '|')) {
                getline(file, user, '|');
                getline(file, kodeBrg, '|');
                getline(file, namaBrg, '|');
                file >> jml;
                file.ignore();
                file >> total;
                file.ignore();
                getline(file, alasan, '|');
                getline(file, tgl, '|');
                getline(file, status);
                
                if(top < maxSize - 1) {
                    top++;
                    data[top].nomorRefund = nomor;
                    data[top].username = user;
                    data[top].kodeBarang = kodeBrg;
                    data[top].namaBarang = namaBrg;
                    data[top].jumlah = jml;
                    data[top].totalRefund = total;
                    data[top].alasan = alasan;
                    data[top].tanggal = tgl;
                    data[top].status = status;
                }
            }
            file.close();
        }
    }
};

#endif