#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <ctime>
#include <sstream>

// Include semua header
#include "KTP.h"
#include "Huffman.h"
#include "User.h"
#include "BSTBuku.h"
#include "RefundStack.h"
#include "PriorityQueue.h"
#include "Utility.h"

using namespace std;

// ===== VARIABEL GLOBAL =====
UserList userList;
BSTBuku bukuBST;
RefundStack refundStack(50);
PriorityQueue priorityQueue;
StackRiwayat riwayatStack(10);
ReviewList reviewList;
KategoriTree kategoriTree;

// ===== DEKLARASI FUNGSI =====
void inisialisasi();
void generateDummyData();
void registrasi();
NodeUser* login();
void menuAdmin();
void menuKasir();
void menuPengguna(string username, bool isVIP);

// Fungsi Admin
void tampilkanDashboard();
void lihatBuku();
void tambahBukuDenganKategori();
void updateStok();
void hapusBuku();
void menuKategori();
void laporanPenjualanByRentangTanggal();
void stokRendah();
void statistikAntrian();
void kelolaReview();
void manajemenUser();
void prosesRefund();

// Fungsi Kasir
void transaksiManual();
void prosesPesananDariAntrian();
void lihatAntrianPesanan();
void lihatRiwayatTransaksi();
void hapusRiwayatTransaksi();
void laporanPenjualan();

// Fungsi Pengguna
void lihatBarangByRating();
void lihatBarangByKategori();
void buatPesanan(string username, bool isVIP);
void ajukanRefund(string username);
void beriReview(string username);
void lihatReviewBarang();

// ===== IMPLEMENTASI FUNGSI =====

void inisialisasi() {
    cout << "=== LOADING DATA ===\n";
    
    userList.muatFile();
    bukuBST.muatFile();
    kategoriTree.muatFile();
    reviewList.muatFile();
    refundStack.muatFile();
    priorityQueue.muatFile();
    
    // Jika belum ada data, generate dummy
    if(!userList.cekUsername("admin")) {
        cout << "Generating default users...\n";
        userList.tambahUser("admin", "admin", "admin");
        userList.tambahUser("kasir", "kasir", "kasir");
        
        // Customer dengan KTP
        KTP ktpUser("3201234567890001", "Ahmad Rizki", "Jl. Merdeka No. 10", "Jakarta", "01-01-1995");
        userList.tambahUserDenganKTP("user", "user", ktpUser, false);
        
        userList.simpanFile();
    }
    
    if(bukuBST.isEmpty()) {
        cout << "Generating dummy book data...\n";
        generateDummyData();
    }
    
    if(kategoriTree.isEmpty()) {
        cout << "Generating categories...\n";
        kategoriTree.tambahKategori("Fiksi", "KAT001");
        kategoriTree.tambahKategori("Non-Fiksi", "KAT002");
        kategoriTree.tambahKategori("Referensi", "KAT003");
        kategoriTree.tambahKategori("Novel", "KAT001-A");
        kategoriTree.tambahKategori("Cerpen", "KAT001-B");
        kategoriTree.tambahKategori("Komik", "KAT001-C");
        kategoriTree.tambahKategori("Pendidikan", "KAT002-A");
        kategoriTree.tambahKategori("Bisnis", "KAT002-B");
        kategoriTree.tambahKategori("Self-Help", "KAT002-C");
        kategoriTree.tambahKategori("Kamus", "KAT003-A");
        kategoriTree.simpanFile();
    }
    
    cout << "Data loaded successfully!\n\n";
}

void generateDummyData() {
    // Generate minimal 20 buku dummy dengan deskripsi untuk Huffman
    bukuBST.tambahBuku("BK001", "Laskar Pelangi", 89000, 45, "KAT001-A", 
        "Novel karya Andrea Hirata yang menceritakan kisah inspiratif anak-anak dari Belitung");
    bukuBST.tambahBuku("BK002", "Bumi Manusia", 95000, 50, "KAT001-A",
        "Novel sejarah karya Pramoedya Ananta Toer tentang masa kolonial Belanda");
    bukuBST.tambahBuku("BK003", "Perahu Kertas", 78000, 30, "KAT001-A",
        "Novel roman karya Dee Lestari tentang perjalanan cinta dan impian");
    bukuBST.tambahBuku("BK004", "Negeri 5 Menara", 85000, 40, "KAT001-A",
        "Novel inspiratif karya Ahmad Fuadi tentang perjuangan santri meraih mimpi");
    bukuBST.tambahBuku("BK005", "Pulang", 92000, 35, "KAT001-A",
        "Novel karya Leila S. Chudori tentang eksil politik Indonesia");
    bukuBST.tambahBuku("BK006", "Atomic Habits", 120000, 60, "KAT002-C",
        "Buku pengembangan diri tentang cara membangun kebiasaan baik dan menghilangkan yang buruk");
    bukuBST.tambahBuku("BK007", "Rich Dad Poor Dad", 115000, 55, "KAT002-B",
        "Buku finansial tentang perbedaan pola pikir orang kaya dan orang miskin");
    bukuBST.tambahBuku("BK008", "Sapiens", 135000, 42, "KAT002-A",
        "Buku sejarah manusia dari zaman batu hingga era modern");
    bukuBST.tambahBuku("BK009", "Thinking Fast and Slow", 145000, 38, "KAT002-A",
        "Buku psikologi kognitif tentang dua sistem berpikir manusia");
    bukuBST.tambahBuku("BK010", "The Lean Startup", 125000, 47, "KAT002-B",
        "Panduan membangun startup dengan metodologi lean");
    bukuBST.tambahBuku("BK011", "Kamus Besar Bahasa Indonesia", 200000, 25, "KAT003-A",
        "Kamus lengkap bahasa Indonesia terbitan resmi");
    bukuBST.tambahBuku("BK012", "Oxford Dictionary", 250000, 20, "KAT003-A",
        "Kamus bahasa Inggris paling komprehensif");
    bukuBST.tambahBuku("BK013", "Ensiklopedia Anak", 180000, 30, "KAT003-B",
        "Ensiklopedia pengetahuan umum untuk anak-anak");
    bukuBST.tambahBuku("BK014", "Naruto Vol 1", 35000, 70, "KAT001-C",
        "Komik manga tentang ninja muda bernama Naruto");
    bukuBST.tambahBuku("BK015", "One Piece Vol 1", 35000, 80, "KAT001-C",
        "Komik manga petualangan bajak laut mencari harta karun");
    bukuBST.tambahBuku("BK016", "Filosofi Teras", 98000, 52, "KAT002-C",
        "Buku tentang filsafat Stoikisme untuk kehidupan modern");
    bukuBST.tambahBuku("BK017", "Harry Potter 1", 110000, 65, "KAT001-A",
        "Novel fantasi tentang penyihir muda di sekolah sihir Hogwarts");
    bukuBST.tambahBuku("BK018", "The 7 Habits", 130000, 48, "KAT002-C",
        "Buku tentang tujuh kebiasaan manusia yang sangat efektif");
    bukuBST.tambahBuku("BK019", "Sejarah Indonesia Modern", 165000, 28, "KAT002-A",
        "Buku sejarah Indonesia dari masa kemerdekaan hingga reformasi");
    bukuBST.tambahBuku("BK020", "Cantik Itu Luka", 88000, 44, "KAT001-A",
        "Novel magis realis karya Eka Kurniawan tentang sejarah Indonesia");
    
    bukuBST.simpanFile();
}

void registrasi() {
    clearScreen();
    cout << "\n=== REGISTRASI CUSTOMER BARU ===\n";
    
    string user, pass;
    cout << "Username: ";
    cin >> user;
    
    if(userList.cekUsername(user)) {
        cout << "Username sudah digunakan!\n";
        return;
    }
    
    cout << "Password: ";
    cin >> pass;
    
    cin.ignore();
    
    // Input data KTP
    cout << "\n=== DATA KTP ===\n";
    string nik, nama, alamat, tmpLahir, tglLahir;
    
    do {
        cout << "NIK (16 digit): ";
        getline(cin, nik);
        KTP tempKTP;
        tempKTP.nik = nik;
        if(!tempKTP.validasiNIK()) {
            cout << "NIK harus 16 digit angka!\n";
            nik = "";
        }
    } while(nik.empty());
    
    cout << "Nama Lengkap: ";
    getline(cin, nama);
    cout << "Alamat: ";
    getline(cin, alamat);
    cout << "Tempat Lahir: ";
    getline(cin, tmpLahir);
    cout << "Tanggal Lahir (DD-MM-YYYY): ";
    getline(cin, tglLahir);
    
    KTP ktpBaru(nik, nama, alamat, tmpLahir, tglLahir);
    userList.tambahUserDenganKTP(user, pass, ktpBaru, false);
    userList.simpanFile();
    
    cout << "\n>> Registrasi berhasil! <<\n";
    cout << "Anda dapat login dengan username: " << user << endl;
}

NodeUser* login() {
    clearScreen();
    cout << "\n=== LOGIN ===\n";
    string user, pass;
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;
    
    NodeUser* akun = userList.cariUser(user, pass);
    if(akun != NULL) {
        cout << "\nLogin berhasil! Role: " << akun->role;
        if(akun->isVIP) cout << " [VIP]";
        cout << endl;
        return akun;
    }
    cout << "Login gagal! Username/password salah.\n";
    return NULL;
}

void lihatBuku() {
    clearScreen();
    cout << "\n=== DAFTAR BUKU (BST) ===\n";
    bukuBST.tampilkanBuku();
}

void tambahBukuDenganKategori() {
    clearScreen();
    cout << "\n=== TAMBAH BUKU BARU ===\n";
    
    string kode, nama, kodeKat, deskripsi;
    double harga;
    int stok;
    
    cout << "Kode Buku: ";
    cin >> kode;
    
    if(bukuBST.cariBuku(kode) != NULL) {
        cout << "Kode sudah ada!\n";
        return;
    }
    
    cin.ignore();
    cout << "Nama Buku: ";
    getline(cin, nama);
    cout << "Harga: ";
    cin >> harga;
    cout << "Stok: ";
    cin >> stok;
    
    cout << "\n=== PILIH KATEGORI ===\n";
    kategoriTree.tampilkanKategori();
    cout << "\nKode Kategori: ";
    cin >> kodeKat;
    
    cin.ignore();
    cout << "Deskripsi Buku (untuk kompresi Huffman): ";
    getline(cin, deskripsi);
    
    NodeKategori* kat = kategoriTree.cariKategori(kodeKat);
    if(kat == NULL) {
        cout << "Kategori tidak valid! Menggunakan kategori NONE.\n";
        kodeKat = "NONE";
    }
    
    bukuBST.tambahBuku(kode, nama, harga, stok, kodeKat, deskripsi);
    bukuBST.simpanFile();
    
    cout << "\n>> Buku berhasil ditambahkan! <<\n";
    
    // Tampilkan statistik kompresi
    NodeBuku* buku = bukuBST.cariBuku(kode);
    if(buku && !deskripsi.empty()) {
        HuffmanCoding huff;
        huff.tampilkanStatistik(deskripsi);
    }
}

void updateStok() {
    clearScreen();
    cout << "\n=== UPDATE STOK BUKU ===\n";
    
    bukuBST.tampilkanBuku();
    
    string kode;
    int stokBaru;
    cout << "\nKode Buku: ";
    cin >> kode;
    
    NodeBuku* buku = bukuBST.cariBuku(kode);
    if(buku == NULL) {
        cout << "Buku tidak ditemukan!\n";
        return;
    }
    
    cout << "Nama: " << buku->nama << endl;
    cout << "Stok Lama: " << buku->stok << endl;
    cout << "Stok Baru: ";
    cin >> stokBaru;
    
    bukuBST.updateStok(kode, stokBaru);
    bukuBST.simpanFile();
    
    cout << "\n>> Stok berhasil diupdate! <<\n";
}

void hapusBuku() {
    clearScreen();
    cout << "\n=== HAPUS BUKU ===\n";
    
    bukuBST.tampilkanBuku();
    
    string kode;
    cout << "\nKode Buku yang akan dihapus: ";
    cin >> kode;
    
    if(bukuBST.hapusBuku(kode)) {
        bukuBST.simpanFile();
        cout << "\n>> Buku berhasil dihapus dari BST! <<\n";
    } else {
        cout << "Buku tidak ditemukan!\n";
    }
}

void stokRendah() {
    clearScreen();
    cout << "\n=== STOK RENDAH (<=10) ===\n";
    bukuBST.stokRendah(10);
}

void menuKategori() {
    int pilih;
    do {
        clearScreen();
        cout << "\n=== MENU KATEGORI (TREE) ===\n";
        cout << "1. Lihat Semua Kategori\n";
        cout << "2. Lihat Struktur Tree Kategori\n";
        cout << "3. Tambah Kategori Baru\n";
        cout << "4. Kembali\n";
        cout << "Pilih: ";
        cin >> pilih;
        
        switch(pilih) {
            case 1:
                clearScreen();
                kategoriTree.tampilkanKategori();
                break;
            case 2:
                clearScreen();
                kategoriTree.tampilkanTreeStructure();
                break;
            case 3: {
                clearScreen();
                cout << "\n=== TAMBAH KATEGORI ===\n";
                string kode, nama;
                cout << "Kode Kategori: ";
                cin >> kode;
                cin.ignore();
                cout << "Nama Kategori: ";
                getline(cin, nama);
                kategoriTree.tambahKategori(nama, kode);
                kategoriTree.simpanFile();
                cout << "Kategori ditambahkan!\n";
                break;
            }
        }
        
        if(pilih != 4) {
            cout << "\nEnter...";
            cin.ignore();
            cin.get();
        }
    } while(pilih != 4);
}

void laporanPenjualanByRentangTanggal() {
    clearScreen();
    cout << "\n=== LAPORAN PENJUALAN BY RENTANG TANGGAL ===\n";
    
    string startDate, endDate;
    cout << "Tanggal Mulai (DD-MM-YYYY): ";
    cin >> startDate;
    cout << "Tanggal Akhir (DD-MM-YYYY): ";
    cin >> endDate;
    
    cout << "\n=== LAPORAN PERIODE: " << startDate << " s/d " << endDate << " ===\n";
    cout << "Fitur filter tanggal tersedia. Menampilkan semua transaksi...\n\n";
    
    // Baca dari file transaksi
    ifstream file("transaksi.txt");
    if(!file.is_open()) {
        cout << "Belum ada transaksi.\n";
        return;
    }
    
    double total = 0;
    int count = 0;
    
    cout << left << setw(25) << "Nama Barang" << setw(8) << "Qty" << setw(12) << "Subtotal" << endl;
    cout << string(45, '-') << endl;
    
    string kode, nama;
    int jml;
    double harga, subtotal;
    
    while(getline(file, kode, '|')) {
        getline(file, nama, '|');
        file >> jml;
        file.ignore();
        file >> harga;
        file.ignore();
        file >> subtotal;
        file.ignore();
        file.ignore();
        
        cout << left << setw(25) << nama << setw(8) << jml << "Rp " << subtotal << endl;
        total += subtotal;
        count++;
    }
    
    cout << string(45, '=') << endl;
    cout << "Total Transaksi: " << count << " item\n";
    cout << "Total Pendapatan: Rp " << total << endl;
    
    file.close();
}

void laporanPenjualan() {
    clearScreen();
    cout << "\n=== LAPORAN PENJUALAN ===\n";
    
    ifstream file("transaksi.txt");
    if(!file.is_open()) {
        cout << "Belum ada transaksi.\n";
        return;
    }
    
    double total = 0;
    cout << left << setw(25) << "Nama" << setw(8) << "Qty" << setw(12) << "Subtotal" << endl;
    cout << string(45, '-') << endl;
    
    string kode, nama;
    int jml;
    double harga, subtotal;
    
    while(getline(file, kode, '|')) {
        getline(file, nama, '|');
        file >> jml;
        file.ignore();
        file >> harga;
        file.ignore();
        file >> subtotal;
        file.ignore();
        file.ignore();
        
        cout << left << setw(25) << nama << setw(8) << jml << "Rp " << subtotal << endl;
        total += subtotal;
    }
    
    cout << string(45, '=') << endl;
    cout << "Total Penjualan: Rp " << total << endl;
    file.close();
}

void statistikAntrian() {
    clearScreen();
    cout << "\n=== STATISTIK ANTRIAN (Priority Queue) ===\n";
    cout << string(50, '=') << endl;
    
    int total = priorityQueue.getJumlahAntrian();
    cout << "Total Pesanan dalam Antrian: " << total << endl;
    
    if(total > 0) {
        cout << "\nStatus: Sistem aktif melayani pesanan\n";
        NodePesanan* depan = priorityQueue.lihatDepan();
        if(depan != NULL) {
            cout << "Pesanan prioritas berikutnya: " << depan->nomorAntrian;
            if(depan->isVIP) cout << " [VIP]";
            cout << " (" << depan->username << ")\n";
        }
    } else {
        cout << "\nStatus: Tidak ada pesanan\n";
    }
}

void kelolaReview() {
    clearScreen();
    cout << "\n=== KELOLA REVIEW (ADMIN) ===\n";
    cout << "1. Lihat Review Barang\n";
    cout << "2. Hapus Review\n";
    cout << "3. Kembali\n";
    cout << "Pilih: ";
    
    int pilih;
    cin >> pilih;
    
    if(pilih == 1) {
        lihatReviewBarang();
    } else if(pilih == 2) {
        string user, kode;
        cout << "Username: ";
        cin >> user;
        cout << "Kode Barang: ";
        cin >> kode;
        
        if(reviewList.hapusReview(user, kode)) {
            reviewList.simpanFile();
            cout << "Review berhasil dihapus!\n";
        } else {
            cout << "Review tidak ditemukan!\n";
        }
    }
}

void manajemenUser() {
    clearScreen();
    cout << "\n=== MANAJEMEN USER ===\n";
    cout << "1. Lihat Semua User\n";
    cout << "2. Lihat Detail User (dengan KTP)\n";
    cout << "3. Upgrade User ke VIP\n";
    cout << "4. Hapus User\n";
    cout << "5. Kembali\n";
    cout << "Pilih: ";
    
    int p;
    cin >> p;
    
    if(p == 1) {
        clearScreen();
        cout << "\n=== DAFTAR USER ===\n";
        userList.tampilkanUser();
    } else if(p == 2) {
        string user;
        cout << "Username: ";
        cin >> user;
        NodeUser* u = userList.getUser(user);
        if(u != NULL) {
            clearScreen();
            cout << "\n=== DETAIL USER ===\n";
            cout << "Username: " << u->username << endl;
            cout << "Role: " << u->role << endl;
            cout << "VIP: " << (u->isVIP ? "Yes" : "No") << endl;
            cout << "\n=== DATA KTP ===\n";
            u->dataKTP.tampilkan();
        } else {
            cout << "User tidak ditemukan!\n";
        }
    } else if(p == 3) {
        string user;
        cout << "Username yang akan di-upgrade: ";
        cin >> user;
        NodeUser* u = userList.getUser(user);
        if(u != NULL) {
            u->isVIP = true;
            userList.simpanFile();
            cout << "User berhasil di-upgrade ke VIP!\n";
        } else {
            cout << "User tidak ditemukan!\n";
        }
    } else if(p == 4) {
        string user;
        cout << "Username: ";
        cin >> user;
        if(user == "admin") {
            cout << "Admin tidak bisa dihapus!\n";
        } else if(userList.hapusUser(user)) {
            userList.simpanFile();
            cout << "User berhasil dihapus!\n";
        } else {
            cout << "User tidak ditemukan!\n";
        }
    }
}

void prosesRefund() {
    clearScreen();
    cout << "\n=== PROSES REFUND (Stack - LIFO) ===\n\n";
    
    if(refundStack.isEmpty()) {
        cout << "Tidak ada permintaan refund.\n";
        return;
    }
    
    // Tampilkan semua refund
    refundStack.tampilkanRefund();
    
    cout << "\n\nProses refund teratas? (Y/N): ";
    char konfirm;
    cin >> konfirm;
    
    if(konfirm == 'Y' || konfirm == 'y') {
        cout << "\nSetujui refund? (Y/N): ";
        char approve;
        cin >> approve;
        
        bool disetujui = (approve == 'Y' || approve == 'y');
        refundStack.prosesRefundTeratas(disetujui, bukuBST);
        
        refundStack.simpanFile();
        bukuBST.simpanFile();
    }
}

void tampilkanDashboard() {
    clearScreen();
    cout << "\n";
    cout << "+--------------------------------------------------------------------+\n";
    cout << "|          DASHBOARD STATISTIK TOKO BUKU (UPGRADE BST)              |\n";
    cout << "+--------------------------------------------------------------------+\n\n";
    
    double totalPendapatan = 0;
    int jumlahTransaksi = 0;
    
    ifstream file("transaksi.txt");
    if(file.is_open()) {
        string kode, nama;
        int jumlah;
        double harga, subtotal;
        
        while(getline(file, kode, '|')) {
            getline(file, nama, '|');
            file >> jumlah;
            file.ignore();
            file >> harga;
            file.ignore();
            file >> subtotal;
            file.ignore();
            file.ignore();
            
            totalPendapatan += subtotal;
            jumlahTransaksi++;
        }
        file.close();
    }
    
    double rataTransaksi = (jumlahTransaksi > 0) ? (totalPendapatan / jumlahTransaksi) : 0;
    
    cout << "+------------------------------------------------------------------+\n";
    cout << "|  RINGKASAN PENJUALAN                                             |\n";
    cout << "+------------------------------------------------------------------|\n";
    cout << "|  Total Pendapatan    : Rp " << fixed << setprecision(0) 
         << setw(40) << left << totalPendapatan << "|\n";
    cout << "|  Jumlah Transaksi    : " << setw(43) << left << jumlahTransaksi << "|\n";
    cout << "|  Rata-rata Transaksi : Rp " << setw(40) << left << rataTransaksi << "|\n";
    cout << "|  Antrian Pesanan     : " << setw(43) << left << priorityQueue.getJumlahAntrian() << "|\n";
    cout << "|  Permintaan Refund   : " << setw(43) << left << refundStack.getJumlahRefund() << "|\n";
    cout << "+------------------------------------------------------------------+\n";
}

// Fungsi kasir dan user
void transaksiManual() {
    clearScreen();
    cout << "\n=== TRANSAKSI MANUAL (BST Search) ===\n";
    
    int jumlahItem = 0;
    double totalBayar = 0;
    char lanjut;
    
    struct ItemTransaksi {
        string kode, nama;
        int jml;
        double harga, subtotal;
    };
    ItemTransaksi items[50];
    
    do {
        string kode;
        int jumlah;
        
        cout << "\nKode Buku: ";
        cin >> kode;
        
        NodeBuku* buku = bukuBST.cariBuku(kode);
        if(buku == NULL) {
            cout << "Buku tidak ditemukan di BST!\n";
            continue;
        }
        
        cout << "Nama: " << buku->nama << " | Stok: " << buku->stok 
             << " | Harga: Rp " << buku->harga << endl;
        cout << "Jumlah: ";
        cin >> jumlah;
        
        if(jumlah > buku->stok) {
            cout << "Stok tidak cukup!\n";
            continue;
        }
        
        items[jumlahItem].kode = buku->kode;
        items[jumlahItem].nama = buku->nama;
        items[jumlahItem].jml = jumlah;
        items[jumlahItem].harga = buku->harga;
        items[jumlahItem].subtotal = jumlah * buku->harga;
        
        bukuBST.kurangiStok(kode, jumlah);
        totalBayar += items[jumlahItem].subtotal;
        jumlahItem++;
        
        cout << "Tambah item? (Y/N): ";
        cin >> lanjut;
        
    } while((lanjut == 'Y' || lanjut == 'y') && jumlahItem < 50);
    
    if(jumlahItem > 0) {
        cout << "\n=== STRUK PEMBAYARAN ===\n";
        cout << string(60, '=') << endl;
        for(int i = 0; i < jumlahItem; i++) {
            cout << items[i].nama << " (x" << items[i].jml << ") = Rp " << items[i].subtotal << endl;
        }
        cout << string(60, '-') << endl;
        cout << "Total: Rp " << totalBayar << endl;
        
        double bayar;
        cout << "Uang Bayar: Rp ";
        cin >> bayar;
        
        if(bayar >= totalBayar) {
            double kembalian = bayar - totalBayar;
            cout << "Kembalian: Rp " << kembalian << endl;
            
            // Simpan ke riwayat dan file
            riwayatStack.push(jumlahItem, totalBayar, bayar, kembalian);
            
            ofstream file("transaksi.txt", ios::app);
            for(int i = 0; i < jumlahItem; i++) {
                file << items[i].kode << "|" << items[i].nama << "|" 
                     << items[i].jml << "|" << items[i].harga << "|"
                     << items[i].subtotal << "|" << endl;
            }
            file.close();
            
            bukuBST.simpanFile();
            cout << "\n>> TRANSAKSI BERHASIL <<\n";
        } else {
            cout << "Uang tidak cukup!\n";
            // Kembalikan stok
            for(int i = 0; i < jumlahItem; i++) {
                bukuBST.tambahStok(items[i].kode, items[i].jml);
            }
        }
    }
}

void prosesPesananDariAntrian() {
    clearScreen();
    cout << "\n=== PROSES PESANAN DARI ANTRIAN (Priority Queue) ===\n";
    
    if(priorityQueue.isEmpty()) {
        cout << "Tidak ada pesanan dalam antrian.\n";
        return;
    }
    
    NodePesanan* pesanan = priorityQueue.lihatDepan();
    
    cout << "\n=== PESANAN BERIKUTNYA ===\n";
    cout << "Nomor Antrian: " << pesanan->nomorAntrian;
    if(pesanan->isVIP) cout << " [VIP PRIORITY]";
    cout << endl;
    cout << "Customer: " << pesanan->username << endl;
    cout << "Tanggal: " << pesanan->tanggal << endl;
    cout << "\nDetail Pesanan:\n";
    cout << string(60, '-') << endl;
    
    for(int i = 0; i < pesanan->jumlahItem; i++) {
        cout << (i+1) << ". " << pesanan->items[i].namaBarang 
             << " (x" << pesanan->items[i].jumlah << ") = Rp " 
             << pesanan->items[i].subtotal << endl;
    }
    
    cout << string(60, '-') << endl;
    cout << "Total: Rp " << pesanan->totalHarga << endl;
    
    cout << "\nProses pesanan ini? (Y/N): ";
    char konfirm;
    cin >> konfirm;
    
    if(konfirm == 'Y' || konfirm == 'y') {
        // Kurangi stok
        bool stokCukup = true;
        for(int i = 0; i < pesanan->jumlahItem; i++) {
            if(!bukuBST.kurangiStok(pesanan->items[i].kodeBarang, pesanan->items[i].jumlah)) {
                cout << "\nSTOK TIDAK CUKUP: " << pesanan->items[i].namaBarang << endl;
                stokCukup = false;
                break;
            }
        }
        
        if(stokCukup) {
            double bayar;
            cout << "\nUang Bayar: Rp ";
            cin >> bayar;
            
            if(bayar >= pesanan->totalHarga) {
                double kembalian = bayar - pesanan->totalHarga;
                cout << "Kembalian: Rp " << kembalian << endl;
                
                riwayatStack.push(pesanan->jumlahItem, pesanan->totalHarga, bayar, kembalian);
                
                ofstream file("transaksi.txt", ios::app);
                for(int i = 0; i < pesanan->jumlahItem; i++) {
                    file << pesanan->items[i].kodeBarang << "|"
                         << pesanan->items[i].namaBarang << "|"
                         << pesanan->items[i].jumlah << "|"
                         << pesanan->items[i].harga << "|"
                         << pesanan->items[i].subtotal << "|" << endl;
                }
                file.close();
                
                NodePesanan* selesai = priorityQueue.dequeue();
                delete selesai;
                
                bukuBST.simpanFile();
                priorityQueue.simpanFile();
                
                cout << "\n>> TRANSAKSI BERHASIL <<\n";
            } else {
                cout << "Uang tidak cukup!\n";
                for(int i = 0; i < pesanan->jumlahItem; i++) {
                    bukuBST.tambahStok(pesanan->items[i].kodeBarang, pesanan->items[i].jumlah);
                }
            }
        } else {
            for(int i = 0; i < pesanan->jumlahItem; i++) {
                bukuBST.tambahStok(pesanan->items[i].kodeBarang, pesanan->items[i].jumlah);
            }
        }
    }
}

void lihatAntrianPesanan() {
    clearScreen();
    priorityQueue.tampilkanAntrian();
}

void lihatRiwayatTransaksi() {
    clearScreen();
    riwayatStack.tampilkanRiwayat();
}

void hapusRiwayatTransaksi() {
    clearScreen();
    cout << "\n=== HAPUS RIWAYAT ===\n";
    cout << "Jumlah: " << riwayatStack.getJumlahRiwayat() << " transaksi\n";
    cout << "Hapus semua? (Y/N): ";
    char k;
    cin >> k;
    if(k == 'Y' || k == 'y') {
        riwayatStack.clearRiwayat();
    }
}

// Fungsi pengguna
void lihatBarangByRating() {
    clearScreen();
    cout << "\n=== BARANG BY RATING ===\n";
    double minRating;
    cout << "Rating minimal (0.0-5.0): ";
    cin >> minRating;
    
    cout << "\n=== BUKU RATING >= " << fixed << setprecision(1) << minRating << " ===\n";
    cout << left << setw(10) << "Kode" << setw(30) << "Nama" 
         << setw(12) << "Rating" << setw(10) << "Review" << endl;
    cout << string(62, '-') << endl;
    
    ifstream file("buku_bst.txt");
    if(file.is_open()) {
        string kode, nama, kategori, desk;
        double harga;
        int stok;
        bool ada = false;
        
        while(getline(file, kode, '|')) {
            getline(file, nama, '|');
            file >> harga;
            file.ignore();
            file >> stok;
            file.ignore();
            getline(file, kategori, '|');
            getline(file, desk);
            
            double rating = reviewList.rataRating(kode);
            int jmlRev = reviewList.jumlahReview(kode);
            
            if(rating >= minRating) {
                cout << left << setw(10) << kode << setw(30) << nama;
                if(jmlRev > 0) {
                    cout << setw(12) << rating << setw(10) << jmlRev;
                } else {
                    cout << setw(12) << "Belum ada" << setw(10) << "0";
                }
                cout << endl;
                ada = true;
            }
        }
        file.close();
        
        if(!ada) {
            cout << "Tidak ada buku dengan rating >= " << minRating << endl;
        }
    }
}

void lihatBarangByKategori() {
    clearScreen();
    cout << "\n=== LIHAT BUKU BY KATEGORI ===\n\n";
    
    kategoriTree.tampilkanKategori();
    
    cout << "\nKode Kategori: ";
    string kodeKat;
    cin >> kodeKat;
    
    NodeKategori* kat = kategoriTree.cariKategori(kodeKat);
    if(kat == NULL) {
        cout << "Kategori tidak ditemukan!\n";
        return;
    }
    
    clearScreen();
    cout << "\n=== BUKU KATEGORI: " << kat->namaKategori << " ===\n";
    cout << left << setw(10) << "Kode" << setw(30) << "Nama" 
         << setw(12) << "Harga" << setw(8) << "Stok" << endl;
    cout << string(60, '-') << endl;
    
    ifstream file("buku_bst.txt");
    bool ada = false;
    
    if(file.is_open()) {
        string kode, nama, kategori, desk;
        double harga;
        int stok;
        
        while(getline(file, kode, '|')) {
            getline(file, nama, '|');
            file >> harga;
            file.ignore();
            file >> stok;
            file.ignore();
            getline(file, kategori, '|');
            getline(file, desk);
            
            if(kategori == kodeKat) {
                cout << left << setw(10) << kode << setw(30) << nama 
                     << "Rp " << setw(9) << harga << setw(8) << stok << endl;
                ada = true;
            }
        }
        file.close();
    }
    
    if(!ada) {
        cout << "Belum ada buku dalam kategori ini.\n";
    }
}

void buatPesanan(string username, bool isVIP) {
    clearScreen();
    cout << "\n=== BUAT PESANAN (Priority Queue) ===\n";
    cout << "Customer: " << username;
    if(isVIP) cout << " [VIP - PRIORITAS TINGGI]";
    cout << "\n\n";
    
    bukuBST.tampilkanBuku();
    
    ItemPesanan items[20];
    int jumlahItem = 0;
    double totalHarga = 0;
    char lanjut;
    
    do {
        if(jumlahItem >= 20) {
            cout << "\nMaksimal 20 item!\n";
            break;
        }
        
        string kode;
        int jumlah;
        
        cout << "\nKode Buku: ";
        cin >> kode;
        
        NodeBuku* buku = bukuBST.cariBuku(kode);
        if(buku == NULL) {
            cout << "Buku tidak ditemukan!\n";
            continue;
        }
        
        cout << "Nama: " << buku->nama << " | Stok: " << buku->stok 
             << " | Harga: Rp " << buku->harga << endl;
        cout << "Jumlah: ";
        cin >> jumlah;
        
        if(jumlah > buku->stok) {
            cout << "Stok tidak cukup!\n";
            continue;
        }
        
        items[jumlahItem].kodeBarang = buku->kode;
        items[jumlahItem].namaBarang = buku->nama;
        items[jumlahItem].jumlah = jumlah;
        items[jumlahItem].harga = buku->harga;
        items[jumlahItem].subtotal = jumlah * buku->harga;
        
        totalHarga += items[jumlahItem].subtotal;
        jumlahItem++;
        
        cout << "Tambah item? (Y/N): ";
        cin >> lanjut;
        
    } while((lanjut == 'Y' || lanjut == 'y') && jumlahItem < 20);
    
    if(jumlahItem > 0) {
        cout << "\n=== RINGKASAN PESANAN ===\n";
        for(int i = 0; i < jumlahItem; i++) {
            cout << (i+1) << ". " << items[i].namaBarang 
                 << " (x" << items[i].jumlah << ") = Rp " 
                 << items[i].subtotal << endl;
        }
        cout << "Total: Rp " << totalHarga << endl;
        
        cout << "\nKonfirmasi? (Y/N): ";
        char k;
        cin >> k;
        
        if(k == 'Y' || k == 'y') {
            priorityQueue.enqueue(username, isVIP, items, jumlahItem, totalHarga);
            priorityQueue.simpanFile();
            
            cout << "\n>> PESANAN BERHASIL DIBUAT <<\n";
            if(isVIP) cout << "Status: PRIORITAS TINGGI (VIP)\n";
            else cout << "Status: Menunggu\n";
            cout << "Posisi antrian: " << priorityQueue.getJumlahAntrian() << endl;
        }
    }
}

void ajukanRefund(string username) {
    clearScreen();
    cout << "\n=== AJUKAN REFUND (Stack - LIFO) ===\n";
    cout << "Customer: " << username << "\n\n";
    
    bukuBST.tampilkanBuku();
    
    string kode, alasan;
    int jumlah;
    
    cout << "\nKode Buku: ";
    cin >> kode;
    
    NodeBuku* buku = bukuBST.cariBuku(kode);
    if(buku == NULL) {
        cout << "Buku tidak ditemukan!\n";
        return;
    }
    
    cout << "Nama: " << buku->nama << " | Harga: Rp " << buku->harga << endl;
    cout << "Jumlah yang di-refund: ";
    cin >> jumlah;
    
    cin.ignore();
    cout << "Alasan refund: ";
    getline(cin, alasan);
    
    double totalRefund = jumlah * buku->harga;
    
    refundStack.push(username, buku->kode, buku->nama, jumlah, totalRefund, alasan);
    refundStack.simpanFile();
    
    cout << "\n>> REFUND BERHASIL DIAJUKAN <<\n";
    cout << "Total Refund: Rp " << totalRefund << endl;
    cout << "Status: Menunggu persetujuan Admin\n";
    cout << "\nCatatan: Permintaan refund terbaru akan diproses duluan (LIFO)\n";
}

void beriReview(string username) {
    clearScreen();
    cout << "\n=== BERI REVIEW BUKU ===\n";
    
    bukuBST.tampilkanBuku();
    
    string kode;
    cout << "\nKode Buku: ";
    cin >> kode;
    
    NodeBuku* buku = bukuBST.cariBuku(kode);
    if(buku == NULL) {
        cout << "Buku tidak ditemukan!\n";
        return;
    }
    
    if(reviewList.sudahReview(username, kode)) {
        cout << "\nAnda sudah review buku ini. Review akan diupdate.\n";
    }
    
    cout << "\nBuku: " << buku->nama << endl;
    
    int rating;
    do {
        cout << "Rating (1-5): ";
        cin >> rating;
    } while(rating < 1 || rating > 5);
    
    cin.ignore();
    string komentar;
    cout << "Komentar: ";
    getline(cin, komentar);
    
    reviewList.tambahReview(username, kode, rating, komentar);
    reviewList.simpanFile();
    
    cout << "\n>> Review berhasil disimpan! <<\n";
}

void lihatReviewBarang() {
    clearScreen();
    cout << "\n=== LIHAT REVIEW BUKU ===\n";
    
    bukuBST.tampilkanBuku();
    
    string kode;
    cout << "\nKode Buku: ";
    cin >> kode;
    
    NodeBuku* buku = bukuBST.cariBuku(kode);
    if(buku == NULL) {
        cout << "Buku tidak ditemukan!\n";
        return;
    }
    
    clearScreen();
    cout << "\n=== " << buku->nama << " ===\n";
    cout << "Kode: " << buku->kode << " | Harga: Rp " << buku->harga << endl;
    
    reviewList.tampilkanReview(kode);
}

// Menu utama
void menuAdmin() {
    int p;
    do {
        clearScreen();
        cout << "\n=== MENU ADMIN ===\n";
        cout << "1. Dashboard Statistik\n";
        cout << "2. Lihat Barang\n";
        cout << "3. Tambah Barang (dengan Kategori)\n";
        cout << "4. Update Stok\n";
        cout << "5. Hapus Barang\n";
        cout << "6. Menu Kategori (TREE)\n";
        cout << "7. Laporan Penjualan\n";
        cout << "8. Stok Rendah\n";
        cout << "9. Statistik Antrian\n";
        cout << "10. Kelola Review\n";
        cout << "11. Manajemen User\n";
        cout << "12. Proses Refund (Stack)\n";
        cout << "13. Logout\n";
        cout << "Pilih: ";
        cin >> p;
        
        switch(p) {
            case 1: tampilkanDashboard(); break;
            case 2: lihatBuku(); break;
            case 3: tambahBukuDenganKategori(); break;
            case 4: updateStok(); break;
            case 5: hapusBuku(); break;
            case 6: menuKategori(); break;
            case 7: laporanPenjualanByRentangTanggal(); break;
            case 8: stokRendah(); break;
            case 9: statistikAntrian(); break;
            case 10: kelolaReview(); break;
            case 11: manajemenUser(); break;
            case 12: prosesRefund(); break;
        }
        
        if(p != 13) {
            cout << "\nEnter...";
            cin.ignore();
            cin.get();
        }
    } while(p != 13);
}

void menuKasir() {
    int p;
    do {
        clearScreen();
        cout << "\n=== MENU KASIR ===\n";
        cout << "1. Transaksi Manual\n";
        cout << "2. Proses Pesanan dari Antrian\n";
        cout << "3. Lihat Antrian Pesanan\n";
        cout << "4. Lihat Riwayat Transaksi Sesi Ini\n";
        cout << "5. Hapus Riwayat Sesi\n";
        cout << "6. Laporan Penjualan\n";
        cout << "7. Stok Rendah\n";
        cout << "8. Logout\n";
        cout << "Pilih: ";
        cin >> p;
        
        switch(p) {
            case 1: transaksiManual(); break;
            case 2: prosesPesananDariAntrian(); break;
            case 3: lihatAntrianPesanan(); break;
            case 4: lihatRiwayatTransaksi(); break;
            case 5: hapusRiwayatTransaksi(); break;
            case 6: laporanPenjualan(); break;
            case 7: stokRendah(); break;
        }
        
        if(p != 8) {
            cout << "\nEnter...";
            cin.ignore();
            cin.get();
        }
    } while(p != 8);
}

void menuPengguna(string username, bool isVIP) {
    int p;
    do {
        clearScreen();
        cout << "\n=== MENU PENGGUNA (" << username;
        if(isVIP) cout << " - VIP";
        cout << ") ===\n";
        cout << "1. Lihat Barang\n";
        cout << "2. Lihat Barang by Rating\n";
        cout << "3. Lihat Barang by Kategori (TREE)\n";
        cout << "4. Buat Pesanan (Masuk Antrian)\n";
        cout << "5. Lihat Antrian Pesanan\n";
        cout << "6. Beri Review Barang\n";
        cout << "7. Lihat Review Barang\n";
        cout << "8. Ajukan Refund (Stack)\n";
        cout << "9. Logout\n";
        cout << "Pilih: ";
        cin >> p;
        
        switch(p) {
            case 1: lihatBuku(); break;
            case 2: lihatBarangByRating(); break;
            case 3: lihatBarangByKategori(); break;
            case 4: buatPesanan(username, isVIP); break;
            case 5: lihatAntrianPesanan(); break;
            case 6: beriReview(username); break;
            case 7: lihatReviewBarang(); break;
            case 8: ajukanRefund(username); break;
        }
        
        if(p != 9) {
            cout << "\nEnter...";
            cin.ignore();
            cin.get();
        }
    } while(p != 9);
}

int main() {
    inisialisasi();
    int p;
    
    do {
        clearScreen();
        cout << "-------------------------------------------------------------------------------------\n";
        cout << "|  SISTEM OPERASIONAL TOKO BUKU |    						 \n";
        cout << "-------------------------------------------------------------------------------------\n";
        cout << "\n1. Login\n";
        cout << "2. Registrasi (dengan KTP)\n";
        cout << "3. Keluar\n";
        cout << "\nPilih: ";
        cin >> p;
        
        if(p == 1) {
            NodeUser* user = login();
            if(user != NULL) {
                cout << "\nEnter...";
                cin.ignore();
                cin.get();
                
                if(user->role == "admin") {
                    menuAdmin();
                } else if(user->role == "kasir") {
                    menuKasir();
                } else {
                    menuPengguna(user->username, user->isVIP);
                }
            } else {
                cout << "\nEnter...";
                cin.ignore();
                cin.get();
            }
        } else if(p == 2) {
            registrasi();
            cout << "\nEnter...";
            cin.ignore();
            cin.get();
        }
    } while(p != 3);
    
    cout << "\n>> Terima kasih telah menggunakan sistem! <<\n";
    return 0;
}