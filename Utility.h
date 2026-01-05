#ifndef UTILITY_H
#define UTILITY_H

#include <iostream>
#include <cstdlib>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

// Clear screen
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Kategori Tree (dari kode lama, dipertahankan)
struct NodeKategori {
    string namaKategori;
    string kodeKategori;
    NodeKategori* left;
    NodeKategori* right;
    
    NodeKategori(string nama, string kode) {
        namaKategori = nama;
        kodeKategori = kode;
        left = NULL;
        right = NULL;
    }
};

class KategoriTree {
private:
    NodeKategori* root;
    
    NodeKategori* insertNode(NodeKategori* node, string nama, string kode) {
        if(node == NULL) {
            return new NodeKategori(nama, kode);
        }
        
        if(kode < node->kodeKategori) {
            node->left = insertNode(node->left, nama, kode);
        } else if(kode > node->kodeKategori) {
            node->right = insertNode(node->right, nama, kode);
        }
        
        return node;
    }
    
    void inorderTraversal(NodeKategori* node) {
        if(node != NULL) {
            inorderTraversal(node->left);
            cout << left << setw(15) << node->kodeKategori 
                 << setw(30) << node->namaKategori << endl;
            inorderTraversal(node->right);
        }
    }
    
    NodeKategori* cariNode(NodeKategori* node, string kode) {
        if(node == NULL || node->kodeKategori == kode) {
            return node;
        }
        
        if(kode < node->kodeKategori) {
            return cariNode(node->left, kode);
        }
        
        return cariNode(node->right, kode);
    }
    
    void tampilkanTreeHelper(NodeKategori* node, string prefix, bool isLeft) {
        if(node != NULL) {
            cout << prefix;
            cout << (isLeft ? "|-- " : "\\-- ");
            cout << node->namaKategori << " (" << node->kodeKategori << ")" << endl;
            
            if(node->left != NULL || node->right != NULL) {
                if(node->left != NULL) {
                    tampilkanTreeHelper(node->left, prefix + (isLeft ? "|   " : "    "), true);
                }
                if(node->right != NULL) {
                    tampilkanTreeHelper(node->right, prefix + (isLeft ? "|   " : "    "), false);
                }
            }
        }
    }
    
    void simpanInorder(NodeKategori* node, ofstream& file) {
        if(node != NULL) {
            file << node->kodeKategori << "|" << node->namaKategori << endl;
            simpanInorder(node->left, file);
            simpanInorder(node->right, file);
        }
    }
    
public:
    KategoriTree() {
        root = NULL;
    }
    
    void tambahKategori(string nama, string kode) {
        root = insertNode(root, nama, kode);
    }
    
    void tampilkanKategori() {
        if(root == NULL) {
            cout << "Belum ada kategori.\n";
            return;
        }
        
        cout << left << setw(15) << "Kode" << setw(30) << "Nama Kategori" << endl;
        cout << string(45, '-') << endl;
        inorderTraversal(root);
    }
    
    NodeKategori* cariKategori(string kode) {
        return cariNode(root, kode);
    }
    
    void tampilkanTreeStructure() {
        if(root == NULL) {
            cout << "Tree kosong.\n";
            return;
        }
        
        cout << "\n=== STRUKTUR POHON KATEGORI ===\n";
        cout << "ROOT: " << root->namaKategori << " (" << root->kodeKategori << ")\n";
        
        if(root->left != NULL) {
            tampilkanTreeHelper(root->left, "", true);
        }
        if(root->right != NULL) {
            tampilkanTreeHelper(root->right, "", false);
        }
    }
    
    bool isEmpty() {
        return root == NULL;
    }
    
    void simpanFile() {
        ofstream file("kategori.txt");
        simpanInorder(root, file);
        file.close();
    }
    
    void muatFile() {
        ifstream file("kategori.txt");
        if(file.is_open()) {
            string kode, nama;
            while(getline(file, kode, '|')) {
                getline(file, nama);
                tambahKategori(nama, kode);
            }
            file.close();
        }
    }
};

// Review System (dari kode lama, dipertahankan)
struct NodeReview {
    string username;
    string kodeBarang;
    int rating;
    string komentar;
    string tanggal;
    NodeReview* next;
};

class ReviewList {
private:
    NodeReview* head;
    
public:
    ReviewList() : head(NULL) {}
    
    bool tambahReview(string user, string kode, int rating, string komentar) {
        NodeReview* temp = head;
        while(temp != NULL) {
            if(temp->username == user && temp->kodeBarang == kode) {
                temp->rating = rating;
                temp->komentar = komentar;
                time_t now = time(0);
                temp->tanggal = ctime(&now);
                return true;
            }
            temp = temp->next;
        }
        
        NodeReview* baru = new NodeReview();
        baru->username = user;
        baru->kodeBarang = kode;
        baru->rating = rating;
        baru->komentar = komentar;
        time_t now = time(0);
        baru->tanggal = ctime(&now);
        baru->next = head;
        head = baru;
        return true;
    }
    
    bool sudahReview(string user, string kode) {
        NodeReview* temp = head;
        while(temp != NULL) {
            if(temp->username == user && temp->kodeBarang == kode) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }
    
    double rataRating(string kode) {
        NodeReview* temp = head;
        double total = 0;
        int count = 0;
        while(temp != NULL) {
            if(temp->kodeBarang == kode) {
                total += temp->rating;
                count++;
            }
            temp = temp->next;
        }
        return (count > 0) ? (total / count) : 0;
    }
    
    void tampilkanReview(string kode) {
        NodeReview* temp = head;
        bool ada = false;
        
        cout << "\n=== REVIEW BARANG " << kode << " ===\n";
        cout << "Rating Rata-rata: " << fixed << setprecision(1) 
             << rataRating(kode) << "/5.0\n\n";
        
        while(temp != NULL) {
            if(temp->kodeBarang == kode) {
                ada = true;
                cout << string(60, '-') << endl;
                cout << "User: " << temp->username << " | Rating: " << temp->rating << "/5" << endl;
                cout << "Tanggal: " << temp->tanggal;
                cout << "Komentar: " << temp->komentar << endl;
            }
            temp = temp->next;
        }
        
        if(!ada) {
            cout << "Belum ada review untuk barang ini.\n";
        }
    }
    
    bool hapusReview(string user, string kode) {
        if(head == NULL) return false;
        
        if(head->username == user && head->kodeBarang == kode) {
            NodeReview* temp = head;
            head = head->next;
            delete temp;
            return true;
        }
        
        NodeReview* temp = head;
        while(temp->next != NULL) {
            if(temp->next->username == user && temp->next->kodeBarang == kode) {
                NodeReview* hapus = temp->next;
                temp->next = temp->next->next;
                delete hapus;
                return true;
            }
            temp = temp->next;
        }
        return false;
    }
    
    int jumlahReview(string kode) {
        int count = 0;
        NodeReview* temp = head;
        while(temp != NULL) {
            if(temp->kodeBarang == kode) count++;
            temp = temp->next;
        }
        return count;
    }
    
    void simpanFile() {
        ofstream file("reviews.txt");
        NodeReview* temp = head;
        while(temp != NULL) {
            file << temp->username << "|" << temp->kodeBarang << "|" 
                 << temp->rating << "|" << temp->komentar << "|" 
                 << temp->tanggal << endl;
            temp = temp->next;
        }
        file.close();
    }
    
    void muatFile() {
        ifstream file("reviews.txt");
        if(file.is_open()) {
            string user, kode, komentar, tanggal;
            int rating;
            
            while(getline(file, user, '|')) {
                getline(file, kode, '|');
                file >> rating;
                file.ignore();
                getline(file, komentar, '|');
                getline(file, tanggal);
                
                NodeReview* baru = new NodeReview();
                baru->username = user;
                baru->kodeBarang = kode;
                baru->rating = rating;
                baru->komentar = komentar;
                baru->tanggal = tanggal;
                baru->next = head;
                head = baru;
            }
            file.close();
        }
    }
};

// Stack Riwayat Transaksi (dari kode lama, dipertahankan)
struct RiwayatTransaksi {
    int jumlahItem;
    double totalBayar;
    double uangDiterima;
    double kembalian;
    string tanggal;
};

class StackRiwayat {
private:
    int top;
    int maxSize;
    RiwayatTransaksi* data;
    
public:
    StackRiwayat(int size = 10) {
        maxSize = size;
        data = new RiwayatTransaksi[maxSize];
        top = -1;
    }
    
    ~StackRiwayat() {
        delete[] data;
    }
    
    bool isEmpty() {
        return (top == -1);
    }
    
    bool isFull() {
        return (top == maxSize - 1);
    }
    
    bool push(int jmlItem, double total, double bayar, double kembali) {
        if(isFull()) {
            for(int i = 0; i < maxSize - 1; i++) {
                data[i] = data[i + 1];
            }
            top--;
        }
        
        top++;
        data[top].jumlahItem = jmlItem;
        data[top].totalBayar = total;
        data[top].uangDiterima = bayar;
        data[top].kembalian = kembali;
        
        time_t now = time(0);
        char buffer[80];
        struct tm* timeinfo = localtime(&now);
        strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", timeinfo);
        data[top].tanggal = string(buffer);
        
        return true;
    }
    
    void tampilkanRiwayat() {
        if(isEmpty()) {
            cout << "Belum ada riwayat transaksi di sesi ini.\n";
            return;
        }
        
        cout << "\n=== RIWAYAT TRANSAKSI SESI INI ===\n";
        cout << string(70, '=') << endl;
        
        for(int i = top; i >= 0; i--) {
            cout << "\nTransaksi #" << (top - i + 1) << endl;
            cout << string(70, '-') << endl;
            cout << "Tanggal       : " << data[i].tanggal << endl;
            cout << "Jumlah Item   : " << data[i].jumlahItem << " item" << endl;
            cout << "Total Belanja : Rp " << fixed << setprecision(0) << data[i].totalBayar << endl;
            cout << "Uang Diterima : Rp " << data[i].uangDiterima << endl;
            cout << "Kembalian     : Rp " << data[i].kembalian << endl;
        }
        cout << string(70, '=') << endl;
        cout << "\nTotal Riwayat: " << (top + 1) << " transaksi\n";
    }
    
    void clearRiwayat() {
        top = -1;
        cout << "Riwayat transaksi telah dihapus!\n";
    }
    
    int getJumlahRiwayat() {
        return top + 1;
    }
};

#endif