#ifndef BSTBUKU_H
#define BSTBUKU_H

#include <string>
#include <iostream>
#include <iomanip>
#include <fstream>
#include "Huffman.h"
using namespace std;

// Node BST untuk Buku
struct NodeBuku {
    string kode;
    string nama;
    double harga;
    int stok;
    string kategori;
    string deskripsi;          // Deskripsi asli
    string deskripsiKompresi;  // Deskripsi terkompresi (Huffman)
    NodeBuku* left;
    NodeBuku* right;
    
    NodeBuku(string k, string n, double h, int s, string kat = "NONE", string desk = "") {
        kode = k;
        nama = n;
        harga = h;
        stok = s;
        kategori = kat;
        deskripsi = desk;
        deskripsiKompresi = "";
        left = right = NULL;
    }
};

// BST untuk penyimpanan dan pencarian buku
class BSTBuku {
private:
    NodeBuku* root;
    HuffmanCoding huffman;
    
    // Insert node ke BST berdasarkan kode buku
    NodeBuku* insertNode(NodeBuku* node, string k, string n, double h, int s, string kat, string desk) {
        if(node == NULL) {
            NodeBuku* baru = new NodeBuku(k, n, h, s, kat, desk);
            // Kompresi deskripsi menggunakan Huffman
            if(!desk.empty()) {
                baru->deskripsiKompresi = huffman.kompresi(desk);
            }
            return baru;
        }
        
        if(k < node->kode) {
            node->left = insertNode(node->left, k, n, h, s, kat, desk);
        } else if(k > node->kode) {
            node->right = insertNode(node->right, k, n, h, s, kat, desk);
        }
        
        return node;
    }
    
    // Cari node berdasarkan kode
    NodeBuku* searchNode(NodeBuku* node, string kode) {
        if(node == NULL || node->kode == kode) {
            return node;
        }
        
        if(kode < node->kode) {
            return searchNode(node->left, kode);
        }
        
        return searchNode(node->right, kode);
    }
    
    // Inorder traversal untuk tampilkan semua buku
    void inorderTraversal(NodeBuku* node) {
        if(node != NULL) {
            inorderTraversal(node->left);
            cout << left << setw(10) << node->kode << setw(30) << node->nama 
                 << "Rp " << setw(9) << node->harga << setw(8) << node->stok << endl;
            inorderTraversal(node->right);
        }
    }
    
    // Cari node dengan nilai minimum (untuk delete)
    NodeBuku* findMin(NodeBuku* node) {
        while(node->left != NULL) {
            node = node->left;
        }
        return node;
    }
    
    // Hapus node dari BST
    NodeBuku* deleteNode(NodeBuku* node, string kode) {
        if(node == NULL) return node;
        
        if(kode < node->kode) {
            node->left = deleteNode(node->left, kode);
        } else if(kode > node->kode) {
            node->right = deleteNode(node->right, kode);
        } else {
            // Node ditemukan
            if(node->left == NULL) {
                NodeBuku* temp = node->right;
                delete node;
                return temp;
            } else if(node->right == NULL) {
                NodeBuku* temp = node->left;
                delete node;
                return temp;
            }
            
            // Node dengan 2 anak
            NodeBuku* temp = findMin(node->right);
            node->kode = temp->kode;
            node->nama = temp->nama;
            node->harga = temp->harga;
            node->stok = temp->stok;
            node->kategori = temp->kategori;
            node->deskripsi = temp->deskripsi;
            node->deskripsiKompresi = temp->deskripsiKompresi;
            node->right = deleteNode(node->right, temp->kode);
        }
        
        return node;
    }
    
    // Simpan BST ke file (preorder)
    void simpanPreorder(NodeBuku* node, ofstream& file) {
        if(node != NULL) {
            file << node->kode << "|" << node->nama << "|" << node->harga << "|" 
                 << node->stok << "|" << node->kategori << "|" << node->deskripsi << endl;
            simpanPreorder(node->left, file);
            simpanPreorder(node->right, file);
        }
    }
    
    // Tampilkan buku dengan stok rendah
    void stokRendahHelper(NodeBuku* node, int batas) {
        if(node != NULL) {
            stokRendahHelper(node->left, batas);
            if(node->stok <= batas) {
                cout << left << setw(10) << node->kode << setw(30) << node->nama 
                     << setw(8) << node->stok << endl;
            }
            stokRendahHelper(node->right, batas);
        }
    }
    
public:
    BSTBuku() {
        root = NULL;
    }
    
    void tambahBuku(string k, string n, double h, int s, string kat = "NONE", string desk = "") {
        root = insertNode(root, k, n, h, s, kat, desk);
    }
    
    NodeBuku* cariBuku(string kode) {
        return searchNode(root, kode);
    }
    
    void tampilkanBuku() {
        if(root == NULL) {
            cout << "Belum ada buku.\n";
            return;
        }
        
        cout << left << setw(10) << "Kode" << setw(30) << "Nama" 
             << setw(12) << "Harga" << setw(8) << "Stok" << endl;
        cout << string(60, '-') << endl;
        inorderTraversal(root);
    }
    
    bool updateStok(string kode, int stokBaru) {
        NodeBuku* buku = cariBuku(kode);
        if(buku != NULL) {
            buku->stok = stokBaru;
            return true;
        }
        return false;
    }
    
    bool kurangiStok(string kode, int jumlah) {
        NodeBuku* buku = cariBuku(kode);
        if(buku != NULL && buku->stok >= jumlah) {
            buku->stok -= jumlah;
            return true;
        }
        return false;
    }
    
    bool tambahStok(string kode, int jumlah) {
        NodeBuku* buku = cariBuku(kode);
        if(buku != NULL) {
            buku->stok += jumlah;
            return true;
        }
        return false;
    }
    
    bool hapusBuku(string kode) {
        NodeBuku* buku = cariBuku(kode);
        if(buku == NULL) return false;
        
        root = deleteNode(root, kode);
        return true;
    }
    
    void stokRendah(int batas = 10) {
        if(root == NULL) {
            cout << "Belum ada buku.\n";
            return;
        }
        
        cout << left << setw(10) << "Kode" << setw(30) << "Nama" << setw(8) << "Stok" << endl;
        cout << string(48, '-') << endl;
        stokRendahHelper(root, batas);
    }
    
    bool isEmpty() {
        return root == NULL;
    }
    
    void simpanFile() {
        ofstream file("buku_bst.txt");
        simpanPreorder(root, file);
        file.close();
    }
    
    void muatFile() {
        ifstream file("buku_bst.txt");
        if(file.is_open()) {
            string kode, nama, kategori, deskripsi;
            double harga;
            int stok;
            
            while(getline(file, kode, '|')) {
                getline(file, nama, '|');
                file >> harga;
                file.ignore();
                file >> stok;
                file.ignore();
                getline(file, kategori, '|');
                getline(file, deskripsi);
                
                tambahBuku(kode, nama, harga, stok, kategori, deskripsi);
            }
            file.close();
        }
    }
    
    void tampilkanDenganDeskripsi(string kode) {
        NodeBuku* buku = cariBuku(kode);
        if(buku != NULL) {
            cout << "\n=== DETAIL BUKU ===\n";
            cout << "Kode     : " << buku->kode << endl;
            cout << "Nama     : " << buku->nama << endl;
            cout << "Harga    : Rp " << buku->harga << endl;
            cout << "Stok     : " << buku->stok << endl;
            cout << "Kategori : " << buku->kategori << endl;
            cout << "Deskripsi: " << buku->deskripsi << endl;
            
            if(!buku->deskripsiKompresi.empty()) {
                cout << "\n[Huffman] Ukuran Original: " << (buku->deskripsi.length() * 8) << " bits\n";
                cout << "[Huffman] Ukuran Kompresi: " << buku->deskripsiKompresi.length() << " bits\n";
                cout << "[Huffman] Penghematan: " 
                     << (100 - huffman.hitungRasioKompresi(buku->deskripsi, buku->deskripsiKompresi)) 
                     << "%\n";
            }
        } else {
            cout << "Buku tidak ditemukan!\n";
        }
    }
};

#endif