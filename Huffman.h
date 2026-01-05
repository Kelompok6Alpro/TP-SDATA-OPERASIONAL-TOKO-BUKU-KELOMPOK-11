#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <string>
#include <iostream>
using namespace std;

// Node untuk Huffman Tree
struct HuffmanNode {
    char karakter;
    int frekuensi;
    HuffmanNode* left;
    HuffmanNode* right;
    
    HuffmanNode(char k, int f) {
        karakter = k;
        frekuensi = f;
        left = right = NULL;
    }
};

// Class untuk implementasi Huffman Coding
// TUJUAN: Mengkompresi string deskripsi buku untuk menghemat memori/file
class HuffmanCoding {
private:
    HuffmanNode* root;
    string kodeHuffman[256]; // Array untuk menyimpan kode tiap karakter
    
    // Hitung frekuensi kemunculan tiap karakter
    void hitungFrekuensi(string teks, int freq[]) {
        for(int i = 0; i < 256; i++) freq[i] = 0;
        for(int i = 0; i < teks.length(); i++) {
            freq[(unsigned char)teks[i]]++;
        }
    }
    
    // Cari node dengan frekuensi minimum dari array
    HuffmanNode* cariMin(HuffmanNode* arr[], int size, int exclude1, int exclude2) {
        int minIdx = -1;
        for(int i = 0; i < size; i++) {
            if(i == exclude1 || i == exclude2) continue;
            if(arr[i] != NULL) {
                if(minIdx == -1 || arr[i]->frekuensi < arr[minIdx]->frekuensi) {
                    minIdx = i;
                }
            }
        }
        return (minIdx == -1) ? NULL : arr[minIdx];
    }
    
    // Build Huffman Tree dari frekuensi karakter
    // PRINSIP: Karakter dengan frekuensi tinggi dapat kode pendek
    void buildTree(string teks) {
        int freq[256];
        hitungFrekuensi(teks, freq);
        
        // Buat array node untuk karakter yang ada
        HuffmanNode* nodes[256];
        int nodeCount = 0;
        
        for(int i = 0; i < 256; i++) {
            if(freq[i] > 0) {
                nodes[nodeCount++] = new HuffmanNode((char)i, freq[i]);
            }
        }
        
        // Jika hanya 1 karakter unik, buat tree sederhana
        if(nodeCount == 1) {
            root = new HuffmanNode('\0', 0);
            root->left = nodes[0];
            return;
        }
        
        // Build tree dengan menggabungkan 2 node terkecil berulang kali
        while(nodeCount > 1) {
            // Cari 2 node dengan frekuensi terkecil
            int min1 = -1, min2 = -1;
            for(int i = 0; i < nodeCount; i++) {
                if(nodes[i] != NULL) {
                    if(min1 == -1 || nodes[i]->frekuensi < nodes[min1]->frekuensi) {
                        min2 = min1;
                        min1 = i;
                    } else if(min2 == -1 || nodes[i]->frekuensi < nodes[min2]->frekuensi) {
                        min2 = i;
                    }
                }
            }
            
            // Gabungkan kedua node
            HuffmanNode* parent = new HuffmanNode('\0', 
                nodes[min1]->frekuensi + nodes[min2]->frekuensi);
            parent->left = nodes[min1];
            parent->right = nodes[min2];
            
            // Ganti salah satu dengan parent, hapus yang lain
            nodes[min1] = parent;
            nodes[min2] = NULL;
            
            // Kompakkan array
            for(int i = min2; i < nodeCount - 1; i++) {
                nodes[i] = nodes[i + 1];
            }
            nodeCount--;
        }
        
        root = nodes[0];
    }
    
    // Generate kode untuk setiap karakter (rekursif)
    void generateKode(HuffmanNode* node, string kode) {
        if(node == NULL) return;
        
        // Jika leaf node, simpan kodenya
        if(node->left == NULL && node->right == NULL) {
            kodeHuffman[(unsigned char)node->karakter] = kode;
            return;
        }
        
        generateKode(node->left, kode + "0");
        generateKode(node->right, kode + "1");
    }
    
public:
    HuffmanCoding() {
        root = NULL;
        for(int i = 0; i < 256; i++) {
            kodeHuffman[i] = "";
        }
    }
    
    // Kompresi string menjadi bit string
    // OPTIMASI: String asli (8 bit/char) -> bit string (rata2 3-5 bit/char)
    string kompresi(string teks) {
        if(teks.empty()) return "";
        
        buildTree(teks);
        generateKode(root, "");
        
        string hasil = "";
        for(int i = 0; i < teks.length(); i++) {
            hasil += kodeHuffman[(unsigned char)teks[i]];
        }
        
        return hasil;
    }
    
    // Dekompresi bit string kembali ke string asli
    string dekompresi(string bitString) {
        if(bitString.empty() || root == NULL) return "";
        
        string hasil = "";
        HuffmanNode* current = root;
        
        for(int i = 0; i < bitString.length(); i++) {
            if(bitString[i] == '0') {
                current = current->left;
            } else {
                current = current->right;
            }
            
            // Jika sampai leaf, tambahkan karakter ke hasil
            if(current->left == NULL && current->right == NULL) {
                hasil += current->karakter;
                current = root;
            }
        }
        
        return hasil;
    }
    
    // Hitung rasio kompresi
    double hitungRasioKompresi(string original, string compressed) {
        if(original.empty()) return 0;
        int originalBits = original.length() * 8;
        int compressedBits = compressed.length();
        return ((double)compressedBits / originalBits) * 100.0;
    }
    
    void tampilkanStatistik(string original) {
        string compressed = kompresi(original);
        cout << "=== STATISTIK HUFFMAN CODING ===\n";
        cout << "Ukuran Original : " << (original.length() * 8) << " bits\n";
        cout << "Ukuran Compressed : " << compressed.length() << " bits\n";
        cout << "Rasio Kompresi : " << hitungRasioKompresi(original, compressed) << "%\n";
        cout << "Penghematan : " << (100 - hitungRasioKompresi(original, compressed)) << "%\n";
    }
};

#endif