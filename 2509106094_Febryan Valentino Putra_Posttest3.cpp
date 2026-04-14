#include <iostream>
#include <string>

using namespace std;

#define MAX 5

struct Penumpang {
    string nama;
    string rute;
    int harga;
};

struct Transaksi {
    string namaPenumpang;
    string ruteKereta;
    string status;
};

// Global Variables
Penumpang antrianTiket[MAX];
Transaksi riwayatTransaksi[MAX];
int front = -1, rear = -1; 
int top = -1;              

// --- FUNGSI QUEUE (Antrian Beli Tiket) ---

bool isQueueFull() { return rear == MAX - 1; }
bool isQueueEmpty() { return front == -1 || front > rear; }

// Syarat: Fungsi menerima parameter struct*
void enqueue(Penumpang *p) {
    if (isQueueFull()) {
        cout << "\n[!] Antrian Penuh! Mohon tunggu beberapa saat.\n";
    } else {
        if (front == -1) front = 0;
        rear++;
        // Menggunakan dereferensi pointer untuk memasukkan data
        *(antrianTiket + rear) = *p; 
        cout << "[+] Penumpang " << p->nama << " berhasil masuk antrian.\n";
    }
}

void dequeue() {
    if (isQueueEmpty()) {
        cout << "\n[!] Antrian Kosong! Tidak ada tiket yang perlu diproses.\n";
    } else {
        // Akses data menggunakan pointer aritmatika
        Penumpang* p = (antrianTiket + front);
        cout << "\n>>> Memproses Tiket: " << p->nama << " | Rute: " << p->rute << endl;
        front++;
        if (front > rear) front = rear = -1; 
    }
}

// --- FUNGSI STACK (Riwayat Transaksi) ---

bool isStackFull() { return top == MAX - 1; }
bool isStackEmpty() { return top == -1; }

void push(Transaksi t) {
    if (isStackFull()) {
        cout << "[!] Riwayat Transaksi Penuh (Stack Overflow)!\n";
    } else {
        top++;
        *(riwayatTransaksi + top) = t; 
        cout << "[*] Transaksi berhasil dicatat ke riwayat.\n";
    }
}

void pop() {
    if (isStackEmpty()) {
        cout << "\n[!] Riwayat Kosong! Tidak ada transaksi yang bisa dibatalkan.\n";
    } else {
        Transaksi* t = (riwayatTransaksi + top);
        cout << "[-] Membatalkan Transaksi Terakhir: " << t->namaPenumpang << " (" << t->ruteKereta << ")\n";
        top--;
    }
}

// --- FUNGSI DISPLAY & PEEK ---

void peek() {
    cout << "\n======= PEEK DATA =======" << endl;
    if (!isQueueEmpty()) {
        Penumpang* p = (antrianTiket + front);
        cout << "Antrian Terdepan : " << p->nama << " (" << p->rute << ")" << endl;
    } else cout << "Antrian Terdepan : - KOSONG -" << endl;

    if (!isStackEmpty()) {
        Transaksi* t = (riwayatTransaksi + top);
        cout << "Transaksi Terakhir: " << t->namaPenumpang << " [" << t->ruteKereta << "]" << endl;
    } else cout << "Transaksi Terakhir: - KOSONG -" << endl;
    cout << "=========================" << endl;
}

void tampilkanAntrian() {
    if (isQueueEmpty()) {
        cout << "\nAntrian tiket saat ini kosong.\n";
        return;
    }
    cout << "\n--- DAFTAR ANTRIAN TIKET (Front to Rear) ---\n";
    for (int i = front; i <= rear; i++) {
        Penumpang* p = (antrianTiket + i); // Pointer Aritmatika
        cout << "Posisi " << i - front + 1 << " | Nama: " << p->nama << " | Rute: " << p->rute << endl;
    }
}

void tampilkanRiwayat() {
    if (isStackEmpty()) {
        cout << "\nBelum ada riwayat transaksi.\n";
        return;
    }
    cout << "\n--- RIWAYAT TRANSAKSI (Top to Bottom) ---\n";
    for (int i = top; i >= 0; i--) {
        Transaksi* t = (riwayatTransaksi + i); 
        cout << "ID: " << i << " | Penumpang: " << t->namaPenumpang << " | Rute: " << t->ruteKereta << endl;
    }
}

int main() {
    int pilihan = -1; // Beri nilai awal selain 0
    do {
        cout << "\n=== SISTEM MANAJEMEN KERETA API (NIM GENAP) ===\n";
        cout << "1. Enqueue (Pesan Tiket/Antrian)\n";
        cout << "2. Dequeue (Proses Pembayaran & Simpan Riwayat)\n";
        cout << "3. Pop (Batalkan Transaksi Terakhir)\n";
        cout << "4. Peek (Lihat Data Teratas)\n";
        cout << "5. Tampilkan Semua Antrian\n";
        cout << "6. Tampilkan Semua Riwayat\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: "; cin >> pilihan;

        if (pilihan == 1) {
            Penumpang p;
            cout << "Masukkan Nama Penumpang: "; cin.ignore(); getline(cin, p.nama);
            cout << "Masukkan Rute Kereta  : "; getline(cin, p.rute);
            enqueue(&p); // Mengirim alamat (struct*)
        } else if (pilihan == 2) {
            if (!isQueueEmpty()) {
                // Ambil data antrian terdepan untuk dipindah ke stack
                Penumpang* pSkrg = (antrianTiket + front);
                Transaksi t;
                t.namaPenumpang = pSkrg->nama;
                t.ruteKereta = pSkrg->rute;
                t.status = "LUNAS";
                
                push(t);    // Masuk ke Stack
                dequeue(); // Keluar dari Queue
            } else {
                dequeue(); // Akan memicu pesan Underflow
            }
        } else if (pilihan == 3) {
            pop();
        } else if (pilihan == 4) {
            peek();
        } else if (pilihan == 5) {
            tampilkanAntrian();
        } else if (pilihan == 6) {
            tampilkanRiwayat();
        }
    } while (pilihan != 0);

    cout << "\nProgram selesai. Terima kasih!\n";
    return 0;
}