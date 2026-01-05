#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <string>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>
using namespace std;

// Item dalam pesanan
struct ItemPesanan {
    string kodeBarang;
    string namaBarang;
    int jumlah;
    double harga;
    double subtotal;
};

// Node untuk Priority Queue
struct NodePesanan {
    string nomorAntrian;
    string username;
    bool isVIP;              // Priority: VIP = true (diproses duluan)
    int prioritas;           // 1 = highest (VIP), 2 = normal
    ItemPesanan items[20];
    int jumlahItem;
    double totalHarga;
    string status;
    string tanggal;
    NodePesanan* next;
};

// Priority Queue: VIP customer dan urgent request diproses duluan
class PriorityQueue {
private:
    NodePesanan* front;
    int jumlahAntrian;
    int nomorUrut;
    
public:
    PriorityQueue() {
        front = NULL;
        jumlahAntrian = 0;
        nomorUrut = 1;
    }
    
    bool isEmpty() {
        return front == NULL;
    }
    
    string generateNomorAntrian() {
        stringstream ss;
        ss << "ANT" << setfill('0') << setw(4) << nomorUrut;
        nomorUrut++;
        return ss.str();
    }
    
    // Enqueue dengan prioritas (VIP masuk duluan)
    void enqueue(string user, bool vip, ItemPesanan item[], int jmlItem, double total) {
        NodePesanan* baru = new NodePesanan();
        baru->nomorAntrian = generateNomorAntrian();
        baru->username = user;
        baru->isVIP = vip;
        baru->prioritas = vip ? 1 : 2; // 1 = VIP (highest), 2 = Regular
        baru->jumlahItem = jmlItem;
        baru->totalHarga = total;
        baru->status = "waiting";
        
        for(int i = 0; i < jmlItem; i++) {
            baru->items[i] = item[i];
        }
        
        time_t now = time(0);
        char buffer[80];
        struct tm* timeinfo = localtime(&now);
        strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", timeinfo);
        baru->tanggal = string(buffer);
        
        baru->next = NULL;
        
        // Insert berdasarkan prioritas
        if(isEmpty() || front->prioritas > baru->prioritas) {
            // Insert di depan
            baru->next = front;
            front = baru;
        } else {
            // Cari posisi insert (setelah semua VIP jika baru adalah regular)
            NodePesanan* temp = front;
            while(temp->next != NULL && temp->next->prioritas <= baru->prioritas) {
                temp = temp->next;
            }
            baru->next = temp->next;
            temp->next = baru;
        }
        
        jumlahAntrian++;
    }
    
    // Dequeue: ambil pesanan dengan prioritas tertinggi (VIP duluan)
    NodePesanan* dequeue() {
        if(isEmpty()) return NULL;
        
        NodePesanan* temp = front;
        front = front->next;
        jumlahAntrian--;
        
        return temp;
    }
    
    void tampilkanAntrian() {
        if(isEmpty()) {
            cout << "Antrian kosong.\n";
            return;
        }
        
        cout << "\n=== DAFTAR ANTRIAN PESANAN (Priority Queue) ===\n";
        cout << string(90, '=') << endl;
        
        NodePesanan* temp = front;
        int urutan = 1;
        
        while(temp != NULL) {
            cout << "\n[" << urutan << "] No. Antrian: " << temp->nomorAntrian 
                 << " | Customer: " << temp->username;
            
            if(temp->isVIP) {
                cout << " [VIP - PRIORITAS TINGGI]";
            }
            
            cout << endl;
            cout << "    Status: " << temp->status << " | Tanggal: " << temp->tanggal << endl;
            cout << "    Items:\n";
            
            for(int i = 0; i < temp->jumlahItem; i++) {
                cout << "    - " << temp->items[i].namaBarang 
                     << " (x" << temp->items[i].jumlah << ") = Rp " 
                     << temp->items[i].subtotal << endl;
            }
            
            cout << "    Total: Rp " << temp->totalHarga << endl;
            cout << string(90, '-') << endl;
            
            temp = temp->next;
            urutan++;
        }
        
        cout << "\nTotal antrian: " << jumlahAntrian << " pesanan\n";
    }
    
    NodePesanan* lihatDepan() {
        return front;
    }
    
    int getJumlahAntrian() {
        return jumlahAntrian;
    }
    
    void updateStatus(string nomor, string statusBaru) {
        NodePesanan* temp = front;
        while(temp != NULL) {
            if(temp->nomorAntrian == nomor) {
                temp->status = statusBaru;
                return;
            }
            temp = temp->next;
        }
    }
    
    void simpanFile() {
        ofstream file("antrian_priority.txt");
        NodePesanan* temp = front;
        
        while(temp != NULL) {
            file << temp->nomorAntrian << "|" << temp->username << "|"
                 << temp->isVIP << "|" << temp->prioritas << "|"
                 << temp->jumlahItem << "|" << temp->totalHarga << "|"
                 << temp->status << "|" << temp->tanggal << endl;
            
            for(int i = 0; i < temp->jumlahItem; i++) {
                file << temp->items[i].kodeBarang << ","
                     << temp->items[i].namaBarang << ","
                     << temp->items[i].jumlah << ","
                     << temp->items[i].harga << ","
                     << temp->items[i].subtotal << endl;
            }
            
            temp = temp->next;
        }
        file.close();
    }
    
    void muatFile() {
        ifstream file("antrian_priority.txt");
        if(file.is_open()) {
            string nomor, user, status, tanggal;
            bool vip;
            int prior, jmlItem;
            double total;
            
            while(getline(file, nomor, '|')) {
                getline(file, user, '|');
                file >> vip;
                file.ignore();
                file >> prior;
                file.ignore();
                file >> jmlItem;
                file.ignore();
                file >> total;
                file.ignore();
                getline(file, status, '|');
                getline(file, tanggal);
                
                ItemPesanan items[20];
                for(int i = 0; i < jmlItem; i++) {
                    getline(file, items[i].kodeBarang, ',');
                    getline(file, items[i].namaBarang, ',');
                    file >> items[i].jumlah;
                    file.ignore();
                    file >> items[i].harga;
                    file.ignore();
                    file >> items[i].subtotal;
                    file.ignore();
                }
                
                enqueue(user, vip, items, jmlItem, total);
            }
            file.close();
        }
    }
};

#endif