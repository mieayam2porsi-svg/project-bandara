// ==========================================================
//   SISTEM INFORMASI BANDARA SEDERHANA
// ==========================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

// ======================== STRUCT ==========================
struct Penerbangan {
    string kode;
    string maskapai;
    string tujuan;
    string jam;
    int gate;
    int kursi;
    int harga;
};

struct Tiket {
    string nama;
    string kodePenerbangan;
    int jumlah;
    int total;
    string status;   // "LUNAS" atau "BELUM BAYAR"
};

struct Gate {
    int nomor;
    string terminal;
};

// ===================== DATA GLOBAL ========================
vector<Penerbangan> daftarPenerbangan;   // vector of struct
vector<Tiket> daftarTiket;               // vector of struct

Gate daftarGate[5] = {                   // array of struct
    {1, "Terminal 1"},
    {2, "Terminal 1"},
    {3, "Terminal 2"},
    {4, "Terminal 2"},
    {5, "Terminal 3"}
};

string daftarMaskapai[4] = {             // array biasa
    "Garuda Indonesia", "Lion Air", "Citilink", "Batik Air"
};

// ===================== FUNGSI BANTU =======================
void bersihkan() {
    cout << "\033[2J\033[1;1H";   // kode khusus untuk menghapus layar terminal
}

void garis() {
    for (int i = 0; i < 80; i++) {
        cout << "=";
    }
    cout << endl;
}

void judul(string teks) {
    garis();
    cout << "   " << teks << endl;
    garis();
}

void jeda() {
    cout << "\nTekan ENTER untuk kembali ke menu...";
    cin.ignore();   // buang sisa ENTER dari input sebelumnya
    cin.get();      // tunggu user menekan ENTER
}

// Mencari posisi penerbangan berdasarkan kode. Hasil -1 = tidak ketemu
int cariIndex(string kode) {
    for (int i = 0; i < daftarPenerbangan.size(); i++) {
        if (daftarPenerbangan[i].kode == kode) {
            return i;
        }
    }
    return -1;
}

// Mengubah huruf besar menjadi huruf kecil (A=65, a=97, selisih 32)
string hurufKecil(string teks) {
    for (int i = 0; i < teks.length(); i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            teks[i] = teks[i] + 32;
        }
    }
    return teks;
}

void headerTabel() {
    garis();
    cout << left
         << setw(4)  << "No"
         << setw(8)  << "Kode"
         << setw(18) << "Maskapai"
         << setw(12) << "Tujuan"
         << setw(7)  << "Jam"
         << setw(6)  << "Gate"
         << setw(12) << "Terminal"
         << setw(6)  << "Kursi"
         << right << setw(7) << "Harga" << endl;
    garis();
}

void barisTabel(int no, Penerbangan p) {
    cout << left
         << setw(4)  << no
         << setw(8)  << p.kode
         << setw(18) << p.maskapai
         << setw(12) << p.tujuan
         << setw(7)  << p.jam
         << setw(6)  << p.gate
         << setw(12) << daftarGate[p.gate - 1].terminal
         << setw(6)  << p.kursi
         << right << setw(7) << p.harga << endl;
}

// Menambahkan satu data penerbangan ke vector
void tambahData(string kode, string maskapai, string tujuan, string jam,
                int gate, int kursi, int harga) {
    Penerbangan p;
    p.kode     = kode;
    p.maskapai = maskapai;
    p.tujuan   = tujuan;
    p.jam      = jam;
    p.gate     = gate;
    p.kursi    = kursi;
    p.harga    = harga;
    daftarPenerbangan.push_back(p);
}

void dataAwal() {
    tambahData("GA101", "Garuda Indonesia", "Majalengka", "08:30", 1, 50, 1500000);
    tambahData("JT202", "Lion Air",         "Samarinda",  "10:15", 3, 80,  900000);
    tambahData("QG303", "Citilink",         "Amsterdam",  "06:45", 2, 60, 1100000);
    tambahData("ID404", "Batik Air",        "Cileduk",    "13:00", 4, 40,  750000);
}

// ================== 1. TAMBAH (CREATE) ====================
void tambahPenerbangan() {
    judul("TAMBAH PENERBANGAN");
    Penerbangan p;

    cout << "Kode penerbangan : ";
    cin >> p.kode;
    if (cariIndex(p.kode) != -1) {
        cout << "Kode sudah dipakai!" << endl;
        return;
    }

    cout << "\nDaftar maskapai:" << endl;
    for (int i = 0; i < 4; i++) {
        cout << "  " << i + 1 << ". " << daftarMaskapai[i] << endl;
    }
    int pilih;
    cout << "Pilih maskapai (1-4) : ";
    cin >> pilih;
    if (pilih < 1 || pilih > 4) {
        cout << "Pilihan tidak ada!" << endl;
        return;
    }
    p.maskapai = daftarMaskapai[pilih - 1];

    cout << "Kota tujuan      : ";
    cin >> p.tujuan;
    cout << "Jam (HH:MM)      : ";
    cin >> p.jam;
    cout << "Gate (1-5)       : ";
    cin >> p.gate;
    if (p.gate < 1 || p.gate > 5) {
        cout << "Gate tidak ada!" << endl;
        return;
    }
    cout << "Jumlah kursi     : ";
    cin >> p.kursi;
    cout << "Harga tiket (Rp) : ";
    cin >> p.harga;

    daftarPenerbangan.push_back(p);
    cout << "\nPenerbangan berhasil ditambahkan!" << endl;
}

// ================== 2. LIHAT (READ) =======================
void lihatPenerbangan() {
    judul("JADWAL PENERBANGAN");
    if (daftarPenerbangan.size() == 0) {
        cout << "Belum ada data penerbangan." << endl;
        return;
    }
    headerTabel();
    for (int i = 0; i < daftarPenerbangan.size(); i++) {
        barisTabel(i + 1, daftarPenerbangan[i]);
    }
    garis();
}

// ================== 3. UBAH (UPDATE) ======================
void ubahPenerbangan() {
    judul("UBAH PENERBANGAN");
    string kode;
    cout << "Kode penerbangan yang diubah: ";
    cin >> kode;

    int i = cariIndex(kode);
    if (i == -1) {
        cout << "Penerbangan tidak ditemukan!" << endl;
        return;
    }

    cout << "\nData lama:" << endl;
    headerTabel();
    barisTabel(1, daftarPenerbangan[i]);
    garis();

    cout << "\nMasukkan data baru" << endl;
    cout << "Kota tujuan      : ";
    cin >> daftarPenerbangan[i].tujuan;
    cout << "Jam (HH:MM)      : ";
    cin >> daftarPenerbangan[i].jam;
    cout << "Gate (1-5)       : ";
    cin >> daftarPenerbangan[i].gate;
    cout << "Jumlah kursi     : ";
    cin >> daftarPenerbangan[i].kursi;
    cout << "Harga tiket (Rp) : ";
    cin >> daftarPenerbangan[i].harga;

    cout << "\nData berhasil diubah!" << endl;
}

// ================== 4. HAPUS (DELETE) =====================
void hapusPenerbangan() {
    judul("HAPUS PENERBANGAN");
    string kode;
    cout << "Kode penerbangan yang dihapus: ";
    cin >> kode;

    int i = cariIndex(kode);
    if (i == -1) {
        cout << "Penerbangan tidak ditemukan!" << endl;
        return;
    }

    char yakin;
    cout << "Yakin ingin menghapus " << kode << "? (y/n): ";
    cin >> yakin;
    if (yakin == 'y' || yakin == 'Y') {
        // geser data di belakangnya maju satu langkah
        for (int j = i; j < daftarPenerbangan.size() - 1; j++) {
            daftarPenerbangan[j] = daftarPenerbangan[j + 1];
        }
        daftarPenerbangan.pop_back();   // buang data paling belakang
        cout << "Penerbangan berhasil dihapus!" << endl;
    } else {
        cout << "Batal menghapus." << endl;
    }
}

// ================== 5. CARI ===============================
void cariPenerbangan() {
    judul("CARI PENERBANGAN");
    string kunci;
    cout << "Masukkan kota tujuan atau kode: ";
    cin >> kunci;

    int ketemu = 0;
    headerTabel();
    for (int i = 0; i < daftarPenerbangan.size(); i++) {
        if (hurufKecil(daftarPenerbangan[i].tujuan) == hurufKecil(kunci) ||
            hurufKecil(daftarPenerbangan[i].kode)   == hurufKecil(kunci)) {
            ketemu++;

           barisTabel(ketemu, daftarPenerbangan[i]);
        }
    }
    garis();

    if (ketemu == 0) {
        cout << "Data tidak ditemukan." << endl;
    } else {
        cout << "Ditemukan " << ketemu << " penerbangan." << endl;
    }
}

// ================== PROSES BAYAR ==========================
// Membayar tiket pada posisi ke-i di daftarTiket
void bayarTiket(int i) {
    int uang;
    cout << "Total tagihan : Rp " << daftarTiket[i].total << endl;
    cout << "Masukkan uang : Rp ";
    cin >> uang;

    if (uang >= daftarTiket[i].total) {
        daftarTiket[i].status = "LUNAS";
        cout << "\nPembayaran BERHASIL!" << endl;
        cout << "Kembalian     : Rp " << uang - daftarTiket[i].total << endl;
    } else {
        cout << "\nPembayaran GAGAL! Uang kurang Rp "
             << daftarTiket[i].total - uang << endl;
        cout << "Silakan bayar lewat menu Pembayaran." << endl;
    }
}

// ================== 6. PESAN TIKET ========================
void pesanTiket() {
    lihatPenerbangan();
    cout << endl;
    judul("PESAN TIKET");

    Tiket t;
    cout << "Nama penumpang   : ";
    cin >> t.nama;
    cout << "Kode penerbangan : ";
    cin >> t.kodePenerbangan;

    int i = cariIndex(t.kodePenerbangan);
    if (i == -1) {
        cout << "Penerbangan tidak ditemukan!" << endl;
        return;
    }

    cout << "Jumlah tiket     : ";
    cin >> t.jumlah;
    if (t.jumlah < 1 || t.jumlah > daftarPenerbangan[i].kursi) {
        cout << "Jumlah tidak valid atau kursi tidak cukup!" << endl;
        return;
    }

    t.total  = t.jumlah * daftarPenerbangan[i].harga;
    t.status = "BELUM BAYAR";

    // simpan tiket dan kurangi kursi
    daftarPenerbangan[i].kursi = daftarPenerbangan[i].kursi - t.jumlah;
    daftarTiket.push_back(t);

    cout << "\nTotal harga : Rp " << t.total << endl;
    cout << "1. Bayar sekarang" << endl;
    cout << "2. Bayar nanti di bandara" << endl;
    int metode;
    cout << "Pilih (1/2) : ";
    cin >> metode;

    int posisiTiket = daftarTiket.size() - 1;   // tiket yang baru disimpan
    if (metode == 1) {
        bayarTiket(posisiTiket);
    } else {
        cout << "Silakan bayar lewat menu Pembayaran sebelum berangkat." << endl;
    }

    // cetak struk
    cout << endl;
    garis();
    cout << "STRUK TIKET" << endl;
    garis();
    cout << left;
    cout << setw(10) << "Nama"   << ": " << t.nama << endl;
    cout << setw(10) << "Kode"   << ": " << t.kodePenerbangan << endl;
    cout << setw(10) << "Tujuan" << ": " << daftarPenerbangan[i].tujuan << endl;
    cout << setw(10) << "Jam"    << ": " << daftarPenerbangan[i].jam << endl;
    cout << setw(10) << "Gate"   << ": " << daftarPenerbangan[i].gate << endl;
    cout << setw(10) << "Jumlah" << ": " << t.jumlah << " tiket" << endl;
    cout << setw(10) << "Total"  << ": Rp " << t.total << endl;
    cout << setw(10) << "Status" << ": " << daftarTiket[posisiTiket].status << endl;
    garis();
}

// ================== 7. PEMBAYARAN =========================
void menuPembayaran() {
    judul("PEMBAYARAN TIKET");

    int jumlahBelum = 0;
    cout << left
         << setw(5)  << "No"
         << setw(20) << "Nama"
         << setw(10) << "Kode"
         << right << setw(15) << "Tagihan (Rp)" << endl;
    garis();
    for (int i = 0; i < daftarTiket.size(); i++) {
        if (daftarTiket[i].status == "BELUM BAYAR") {
            cout << left
                 << setw(5)  << i + 1
                 << setw(20) << daftarTiket[i].nama
                 << setw(10) << daftarTiket[i].kodePenerbangan
                 << right << setw(15) << daftarTiket[i].total << endl;
            jumlahBelum++;
        }
    }
    garis();

    if (jumlahBelum == 0) {
        cout << "Tidak ada tiket yang belum dibayar." << endl;
        return;
    }

    int no;
    cout << "Pilih nomor tiket: ";
    cin >> no;
    if (no < 1 || no > daftarTiket.size() || daftarTiket[no - 1].status == "LUNAS") {
        cout << "Nomor tiket tidak valid!" << endl;
        return;
    }

    bayarTiket(no - 1);
}

// ================== 8. RIWAYAT TIKET ======================
void riwayatTiket() {
    judul("RIWAYAT TIKET");
    if (daftarTiket.size() == 0) {
        cout << "Belum ada tiket yang dipesan." << endl;
        return;
    }

    cout << left
         << setw(5)  << "No"
         << setw(20) << "Nama"
         << setw(10) << "Kode"
         << setw(8)  << "Jumlah"
         << setw(14) << "Status"
         << right << setw(15) << "Total (Rp)" << endl;
    garis();

    int pendapatan = 0;
    int belumBayar = 0;
    for (int i = 0; i < daftarTiket.size(); i++) {
        cout << left
             << setw(5)  << i + 1
             << setw(20) << daftarTiket[i].nama
             << setw(10) << daftarTiket[i].kodePenerbangan
             << setw(8)  << daftarTiket[i].jumlah
             << setw(14) << daftarTiket[i].status
             << right << setw(15) << daftarTiket[i].total << endl;

        if (daftarTiket[i].status == "LUNAS") {
            pendapatan = pendapatan + daftarTiket[i].total;
        } else {
            belumBayar = belumBayar + daftarTiket[i].total;
        }
    }
    garis();
    cout << left << setw(57) << "Total pendapatan (lunas)" << right << setw(15) << pendapatan << endl;
    cout << left << setw(57) << "Belum dibayar"            << right << setw(15) << belumBayar << endl;
}

// ======================== MENU ============================
void tampilMenu() {
    judul("SISTEM INFORMASI BANDARA");
    cout << " 1. Tambah Penerbangan" << endl;
    cout << " 2. Lihat Jadwal Penerbangan" << endl;
    cout << " 3. Ubah Penerbangan" << endl;
    cout << " 4. Hapus Penerbangan" << endl;
    cout << " 5. Cari Penerbangan" << endl;
    cout << " 6. Pesan Tiket" << endl;
    cout << " 7. Pembayaran" << endl;
    cout << " 8. Riwayat Tiket" << endl;
    cout << " 0. Keluar" << endl;
    garis();
    cout << "Pilih menu: ";
}

int main() {
    dataAwal();
    int pilihan;

    do {
        bersihkan();
        tampilMenu();
        cin >> pilihan;
        bersihkan();

        switch (pilihan) {
            case 1:  tambahPenerbangan(); break;
            case 2:  lihatPenerbangan();  break;
            case 3:  ubahPenerbangan();   break;
            case 4:  hapusPenerbangan();  break;
            case 5:  cariPenerbangan();   break;
            case 6:  pesanTiket();        break;
            case 7:  menuPembayaran();    break;
            case 8:  riwayatTiket();      break;
            case 0:  cout << "Terima kasih!" << endl; break;
            default: cout << "Menu tidak ada!" << endl;
        }

        if (pilihan != 0) {
            jeda();
        }
    } while (pilihan != 0);

    return 0;
}
