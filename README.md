# Sistem Catatan Pesanan Kasir ke Dapur

Program terminal C++ untuk simulasi pencatatan pesanan dari kasir ke dapur. Sistem ini dibuat untuk mempraktikkan struktur data dasar dalam satu studi kasus: daftar menu, pesanan pelanggan, antrean dapur, pesanan aktif, dan riwayat pesanan selesai.

Program berjalan sepenuhnya di terminal, tidak memakai database, tidak menghitung pembayaran, dan menyimpan data hanya selama program aktif.

## Daftar Isi

- [Gambaran Umum](#gambaran-umum)
- [User dan Perannya](#user-dan-perannya)
- [Fitur Utama](#fitur-utama)
- [Struktur Data yang Digunakan](#struktur-data-yang-digunakan)
- [Mind Map Sistem](#mind-map-sistem)
- [Data Flow](#data-flow)
- [Struktur Folder](#struktur-folder)
- [Penjelasan File](#penjelasan-file)
- [Potongan Kode Penting Antar File](#potongan-kode-penting-antar-file)
- [Alur Program](#alur-program)
- [Cara Compile dan Menjalankan](#cara-compile-dan-menjalankan)
- [Cara Menjalankan Test](#cara-menjalankan-test)
- [Batasan Program](#batasan-program)

## Gambaran Umum

Sistem ini menggambarkan proses sederhana di tempat makan:

1. Kasir membuat pesanan pelanggan atau meja.
2. Kasir menambahkan satu atau lebih item menu ke pesanan.
3. Kasir mengirim pesanan ke antrean dapur.
4. Koki mengambil pesanan berikutnya dari antrean.
5. Pesanan berpindah menjadi pesanan aktif dengan status `Diproses`.
6. Koki menandai pesanan sebagai selesai.
7. Pesanan masuk ke riwayat pesanan selesai.

Fokus utama proyek adalah penggunaan beberapa struktur data:

- Single linked list untuk daftar menu.
- Single linked list untuk item dalam satu pesanan.
- Queue untuk antrean dapur.
- Double linked list untuk pesanan aktif.
- Stack untuk riwayat pesanan selesai.
- Binary search tree sederhana untuk kategori menu.

## User dan Perannya

### 1. Kasir

Kasir adalah user yang bertugas mencatat pesanan pelanggan.

Fitur yang bisa dilakukan kasir:

- Melihat daftar menu.
- Melihat kategori menu.
- Membuat pesanan baru berdasarkan nama pelanggan atau nomor meja.
- Menambahkan item menu ke pesanan.
- Menambahkan lebih dari satu jenis menu dalam satu pesanan.
- Melihat detail pesanan saat ini.
- Mengirim pesanan ke dapur.
- Membatalkan pesanan yang belum dikirim.
- Membatalkan pesanan terakhir yang masih menunggu di antrean dapur.
- Melihat pesanan yang sudah dikirim ke dapur.

### 2. Koki

Koki adalah user yang bertugas memproses pesanan dari dapur.

Fitur yang bisa dilakukan koki:

- Melihat antrean pesanan yang menunggu.
- Mengambil pesanan berikutnya berdasarkan prinsip FIFO.
- Melihat pesanan yang sedang diproses.
- Menampilkan pesanan aktif dari depan ke belakang.
- Menampilkan pesanan aktif dari belakang ke depan.
- Mencari detail pesanan aktif berdasarkan nomor pesanan.
- Menandai pesanan sebagai selesai.
- Melihat riwayat pesanan selesai.
- Melihat pesanan selesai terakhir.

### 3. Developer atau Penguji

Developer atau penguji menjalankan program, melakukan compile, dan menjalankan test.

Tugasnya:

- Compile aplikasi utama.
- Menjalankan unit test struktur data.
- Menjalankan feature test alur terminal.
- Memastikan output program sesuai skenario.

## Fitur Utama

### Fitur Menu Utama

Saat program dijalankan, user memilih:

```txt
1. Masuk sebagai Kasir
2. Masuk sebagai Koki
3. Keluar
```

### Fitur Kasir

```txt
1. Lihat Daftar Menu
2. Buat Pesanan Baru
3. Tambah Item ke Pesanan
4. Lihat Pesanan Saat Ini
5. Kirim Pesanan ke Dapur
6. Batalkan Pesanan Terakhir
7. Lihat Pesanan yang Sudah Dikirim
8. Keluar
```

### Fitur Koki

```txt
1. Lihat Antrean Pesanan
2. Proses Pesanan Berikutnya
3. Lihat Pesanan yang Sedang Diproses
4. Tandai Pesanan Selesai
5. Lihat Riwayat Pesanan
6. Keluar
```

## Struktur Data yang Digunakan

| Struktur Data | File | Fungsi |
|---|---|---|
| Single linked list | `MenuList` | Menyimpan daftar menu dari awal sampai akhir. |
| Single linked list | `ItemPesanan` | Menyimpan banyak item dalam satu pesanan. |
| Queue | `OrderQueue` | Menyimpan antrean pesanan dapur dengan prinsip FIFO. |
| Double linked list | `ActiveOrderList` | Menyimpan pesanan aktif agar bisa ditampilkan maju dan mundur. |
| Stack | `HistoryStack` | Menyimpan riwayat pesanan selesai dengan prinsip LIFO. |
| Binary search tree | `CategoryTree` | Mengelompokkan menu berdasarkan kategori. |

## Mind Map Sistem

```mermaid
mindmap
  root((Sistem Kasir ke Dapur))
    User
      Kasir
        Lihat menu
        Buat pesanan
        Tambah item
        Kirim ke dapur
        Batalkan pesanan
      Koki
        Lihat antrean
        Proses pesanan
        Lihat pesanan aktif
        Tandai selesai
        Lihat riwayat
      Developer
        Compile
        Run
        Test
    Data
      Menu
        ID
        Nama
        Kategori
      Pesanan
        Nomor pesanan
        Nama pelanggan
        Status
        Daftar item
      Item pesanan
        ID menu
        Nama menu
        Jumlah
        Catatan
    Struktur Data
      MenuList
        Single linked list
      OrderQueue
        Queue FIFO
      ActiveOrderList
        Double linked list
      HistoryStack
        Stack LIFO
      CategoryTree
        Binary search tree
    Status Pesanan
      Menunggu
      Diproses
      Selesai
```

## Data Flow

### Ringkasan Aliran Data

```txt
seedMenu()
   |
   +--> MenuList
   |       menyimpan daftar menu linear
   |
   +--> CategoryTree
           menyimpan menu berdasarkan kategori

Kasir membuat Pesanan
   |
   +--> Pesanan berisi nomor, pelanggan, status Menunggu
   |
   +--> Kasir menambahkan ItemPesanan
           |
           +--> ItemPesanan masuk ke linked list pesanan->daftarItem

Kasir mengirim pesanan
   |
   +--> OrderQueue.enqueue()
           |
           +--> Pesanan masuk antrean dapur

Koki memproses pesanan
   |
   +--> OrderQueue.dequeue()
   |
   +--> status berubah menjadi Diproses
   |
   +--> ActiveOrderList.tambahPesananAktif()

Koki menandai selesai
   |
   +--> ActiveOrderList.hapusPesanan()
   |
   +--> status berubah menjadi Selesai
   |
   +--> HistoryStack.push()
```

### Diagram Flow Pesanan

```mermaid
flowchart TD
    A[Program mulai] --> B[seedMenu mengisi daftar menu]
    B --> C[User memilih role]
    C --> D[Kasir]
    C --> E[Koki]

    D --> F[Buat Pesanan]
    F --> G[Tambah ItemPesanan]
    G --> H{Pesanan punya item?}
    H -->|Tidak| G
    H -->|Ya| I[Kirim ke dapur]
    I --> J[OrderQueue: status Menunggu]

    E --> K[Lihat antrean]
    K --> L[Proses pesanan berikutnya]
    L --> M[OrderQueue.dequeue]
    M --> N[Status Diproses]
    N --> O[ActiveOrderList]
    O --> P[Tandai selesai]
    P --> Q[Status Selesai]
    Q --> R[HistoryStack]
```

### Perubahan Status Pesanan

```txt
Menunggu  -> saat pesanan dibuat dan dikirim ke antrean dapur
Diproses  -> saat koki mengambil pesanan dari antrean
Selesai   -> saat koki menandai pesanan selesai
```

## Struktur Folder

```txt
.
|-- README.md
|-- README_project2_kasir_dapur.md
|-- main.cpp
|-- kasir_dapur.exe
|-- include/
|   |-- ActiveOrderList.hpp
|   |-- CategoryTree.hpp
|   |-- HistoryStack.hpp
|   |-- ItemPesanan.hpp
|   |-- Menu.hpp
|   |-- MenuList.hpp
|   |-- OrderQueue.hpp
|   `-- Pesanan.hpp
|-- src/
|   |-- ActiveOrderList.cpp
|   |-- CategoryTree.cpp
|   |-- HistoryStack.cpp
|   |-- MenuList.cpp
|   `-- OrderQueue.cpp
|-- tests/
|   |-- run_tests.ps1
|   `-- unit_tests.cpp
`-- arsip/
    `-- aset dan dokumen pendukung laporan
```

## Penjelasan File

### `main.cpp`

File utama program. Berisi:

- Deklarasi object global untuk struktur data utama.
- Fungsi input seperti `bacaInt()` dan `bacaTeks()`.
- Fungsi seed menu awal.
- Fungsi menu kasir.
- Fungsi menu koki.
- Fungsi `main()` sebagai titik awal program.

Object global yang dipakai:

```cpp
MenuList daftarMenu;
CategoryTree treeKategori;
OrderQueue antreanDapur;
HistoryStack riwayatPesanan;
ActiveOrderList pesananAktif;
```

Artinya, semua role dalam program memakai sumber data yang sama selama program berjalan.

### `include/Menu.hpp`

Mendefinisikan data satu menu.

Field penting:

- `id`: nomor menu.
- `nama`: nama menu.
- `kategori`: kategori menu.
- `next`: pointer ke menu berikutnya.

### `include/MenuList.hpp` dan `src/MenuList.cpp`

Mengatur daftar menu dengan single linked list.

Fungsi penting:

- `tambahMenu()`: menambahkan menu ke akhir list.
- `tampilMenu()`: menampilkan semua menu.
- `tampilMenuByKategori()`: menampilkan menu sesuai kategori.
- `cariMenu()`: mencari menu berdasarkan ID.
- `isEmpty()`: mengecek apakah list kosong.

### `include/ItemPesanan.hpp`

Mendefinisikan satu item di dalam pesanan.

Satu pesanan bisa memiliki banyak `ItemPesanan`, misalnya:

```txt
Pesanan #001
1. Mie Ayam x2
2. Es Teh x2
```

Item-item tersebut disimpan sebagai single linked list melalui pointer `next`.

### `include/Pesanan.hpp`

Mendefinisikan data utama pesanan.

Field penting:

- `nomorPesanan`: nomor unik pesanan.
- `namaPelanggan`: nama pelanggan atau nomor meja.
- `status`: `Menunggu`, `Diproses`, atau `Selesai`.
- `daftarItem`: pointer ke linked list item pesanan.
- `next`: pointer untuk queue atau active list.
- `prev`: pointer untuk double linked list pesanan aktif.

### `include/OrderQueue.hpp` dan `src/OrderQueue.cpp`

Mengatur antrean dapur dengan queue.

Fungsi penting:

- `enqueue()`: memasukkan pesanan ke belakang antrean.
- `dequeue()`: mengambil pesanan dari depan antrean.
- `batalkanPesananTerakhir()`: membatalkan pesanan paling belakang yang masih menunggu.
- `tampilAntrean()`: menampilkan seluruh antrean.
- `berisiNomor()`: mengecek nomor pesanan tertentu di antrean.

### `include/ActiveOrderList.hpp` dan `src/ActiveOrderList.cpp`

Mengatur pesanan yang sedang diproses dengan double linked list.

Fungsi penting:

- `tambahPesananAktif()`: memasukkan pesanan ke daftar aktif.
- `cariPesanan()`: mencari pesanan aktif berdasarkan nomor.
- `hapusPesanan()`: menghapus pesanan aktif saat selesai.
- `tampilMaju()`: menampilkan dari head ke tail.
- `tampilMundur()`: menampilkan dari tail ke head.

### `include/HistoryStack.hpp` dan `src/HistoryStack.cpp`

Mengatur riwayat pesanan selesai dengan stack.

Fungsi penting:

- `push()`: memasukkan pesanan selesai ke riwayat.
- `pop()`: mengambil pesanan paling atas.
- `peek()`: melihat pesanan selesai paling baru tanpa menghapus.
- `tampilRiwayat()`: menampilkan riwayat pesanan selesai.

### `include/CategoryTree.hpp` dan `src/CategoryTree.cpp`

Mengatur kategori menu dengan binary search tree sederhana.

Fungsi penting:

- `tambahMenu()`: memasukkan menu ke kategori yang sesuai.
- `tambahKategori()`: membuat node kategori baru jika belum ada.
- `cariKategori()`: mencari kategori di tree.
- `tampilKategori()`: menampilkan kategori dan menu secara in-order.
- `hapusTree()`: membersihkan memori tree.

### `tests/unit_tests.cpp`

Berisi unit test struktur data:

- Test `MenuList`.
- Test FIFO dan batal terakhir pada `OrderQueue`.
- Test cari dan hapus pada `ActiveOrderList`.
- Test LIFO pada `HistoryStack`.
- Test `CategoryTree` agar bisa menerima menu tanpa crash.

### `tests/run_tests.ps1`

Script PowerShell untuk:

1. Compile aplikasi utama sebagai feature test.
2. Compile unit test.
3. Menjalankan unit test.
4. Menjalankan feature test dengan input otomatis.
5. Mengecek output penting dari alur kasir dan koki.

## Potongan Kode Penting Antar File

Bagian ini menjelaskan hubungan kode antar file dan fungsi masing-masing.

### 1. Data Menu: `Menu.hpp`

```cpp
struct Menu {
    int id;
    std::string nama;
    std::string kategori;
    Menu* next;
};
```

Fungsi:

- Menyimpan satu data menu.
- Pointer `next` membuat menu bisa disambungkan sebagai single linked list.
- Struct ini digunakan oleh `MenuList` dan `CategoryTree`.

### 2. Daftar Menu: `MenuList.cpp`

```cpp
void MenuList::tambahMenu(int id, const std::string& nama, const std::string& kategori) {
    Menu* menuBaru = new Menu(id, nama, kategori);

    if (head == nullptr) {
        head = menuBaru;
        return;
    }

    Menu* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = menuBaru;
}
```

Fungsi:

- Membuat node menu baru.
- Jika list kosong, node menjadi `head`.
- Jika list sudah berisi data, program bergerak sampai node terakhir lalu menyambungkan menu baru.

Dipakai oleh:

- `seedMenu()` di `main.cpp`.
- Saat program membutuhkan daftar menu awal.

### 3. Seed Menu Awal: `main.cpp`

```cpp
void tambahMenuAwal(int id, const std::string& nama, const std::string& kategori) {
    daftarMenu.tambahMenu(id, nama, kategori);
    treeKategori.tambahMenu(Menu(id, nama, kategori));
}
```

Fungsi:

- Menambahkan menu ke dua tempat sekaligus.
- `daftarMenu` menyimpan menu sebagai list biasa.
- `treeKategori` menyimpan menu berdasarkan kategori.

Alasan dibuat seperti ini:

- Kasir bisa melihat menu lengkap dari `MenuList`.
- User juga bisa melihat kategori menu dari `CategoryTree`.

### 4. Data Item Pesanan: `ItemPesanan.hpp`

```cpp
struct ItemPesanan {
    int idMenu;
    std::string namaMenu;
    int jumlah;
    std::string catatan;
    ItemPesanan* next;
};
```

Fungsi:

- Menyimpan satu item yang dipesan pelanggan.
- Pointer `next` memungkinkan satu pesanan memiliki banyak item.
- Contoh: `Mie Ayam x2` lalu `Es Teh x1`.

### 5. Data Pesanan: `Pesanan.hpp`

```cpp
struct Pesanan {
    int nomorPesanan;
    std::string namaPelanggan;
    std::string status;
    ItemPesanan* daftarItem;
    Pesanan* next;
    Pesanan* prev;
};
```

Fungsi:

- Menjadi data pusat dari sistem.
- `daftarItem` menunjuk ke linked list item pesanan.
- `next` dipakai saat pesanan berada di queue dan active list.
- `prev` dipakai saat pesanan berada di double linked list pesanan aktif.

### 6. Menambah Item ke Pesanan: `main.cpp`

```cpp
Menu* menu = daftarMenu.cariMenu(idMenu);

if (menu == nullptr) {
    std::cout << "Menu dengan ID tersebut tidak ditemukan.\n";
    return;
}

ItemPesanan* itemBaru = new ItemPesanan(menu->id, menu->nama, jumlah, catatan);
```

Fungsi:

- Kasir memasukkan ID menu.
- Program mencari menu melalui `daftarMenu.cariMenu()`.
- Jika menu ditemukan, program membuat `ItemPesanan`.
- Data item mengambil ID dan nama dari menu yang valid.

### 7. Menyambungkan Item ke Pesanan: `main.cpp`

```cpp
if (pesanan->daftarItem == nullptr) {
    pesanan->daftarItem = itemBaru;
} else {
    ItemPesanan* temp = pesanan->daftarItem;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = itemBaru;
}
```

Fungsi:

- Jika pesanan belum memiliki item, item baru menjadi item pertama.
- Jika sudah ada item, item baru ditambahkan ke akhir linked list.
- Dengan cara ini satu pesanan bisa berisi banyak menu.

### 8. Mengirim Pesanan ke Dapur: `main.cpp`

```cpp
void kirimPesananKeDapur(Pesanan*& pesanan) {
    antreanDapur.enqueue(pesanan);
    std::cout << "Pesanan ";
    tampilNomorPesanan(pesanan->nomorPesanan);
    std::cout << " berhasil dikirim ke dapur. Status: Menunggu\n";
    pesanan = nullptr;
}
```

Fungsi:

- Mengirim pesanan saat ini ke `OrderQueue`.
- Setelah dikirim, pointer `pesananSaatIni` dibuat `nullptr`.
- Tujuannya agar kasir tidak mengedit pesanan yang sudah masuk antrean.

### 9. Queue Antrean Dapur: `OrderQueue.cpp`

```cpp
void OrderQueue::enqueue(Pesanan* pesanan) {
    pesanan->next = nullptr;
    pesanan->prev = nullptr;

    if (rear == nullptr) {
        front = rear = pesanan;
        return;
    }

    rear->next = pesanan;
    rear = pesanan;
}
```

Fungsi:

- Memasukkan pesanan ke belakang antrean.
- Jika queue kosong, `front` dan `rear` menunjuk ke pesanan yang sama.
- Jika tidak kosong, pesanan disambungkan setelah `rear`.

### 10. Mengambil Pesanan Berikutnya: `OrderQueue.cpp`

```cpp
Pesanan* OrderQueue::dequeue() {
    if (isEmpty()) {
        return nullptr;
    }

    Pesanan* temp = front;
    front = front->next;

    if (front == nullptr) {
        rear = nullptr;
    }

    temp->next = nullptr;
    temp->prev = nullptr;
    return temp;
}
```

Fungsi:

- Mengambil pesanan paling depan.
- Prinsipnya FIFO: pesanan yang pertama masuk akan pertama diproses.
- Setelah keluar dari queue, pointer `next` dan `prev` dibersihkan.

### 11. Memproses Pesanan oleh Koki: `main.cpp`

```cpp
Pesanan* pesanan = antreanDapur.dequeue();

if (pesanan == nullptr) {
    std::cout << "Tidak ada antrean pesanan. Buat dan kirim pesanan dari menu Kasir terlebih dahulu.\n";
} else {
    pesanan->status = "Diproses";
    pesananAktif.tambahPesananAktif(pesanan);
}
```

Fungsi:

- Koki mengambil pesanan dari antrean dapur.
- Jika antrean kosong, program memberi pesan.
- Jika ada pesanan, status berubah menjadi `Diproses`.
- Pesanan dipindahkan ke `ActiveOrderList`.

### 12. Pesanan Aktif: `ActiveOrderList.cpp`

```cpp
void ActiveOrderList::tambahPesananAktif(Pesanan* pesanan) {
    pesanan->next = nullptr;
    pesanan->prev = nullptr;

    if (head == nullptr) {
        head = tail = pesanan;
        return;
    }

    tail->next = pesanan;
    pesanan->prev = tail;
    tail = pesanan;
}
```

Fungsi:

- Memasukkan pesanan ke daftar aktif.
- Menggunakan `next` dan `prev` agar bisa ditelusuri maju atau mundur.
- Cocok untuk menu koki yang menampilkan pesanan aktif secara dua arah.

### 13. Menghapus Pesanan Aktif Saat Selesai: `ActiveOrderList.cpp`

```cpp
Pesanan* ActiveOrderList::hapusPesanan(int nomorPesanan) {
    Pesanan* target = cariPesanan(nomorPesanan);
    if (target == nullptr) {
        return nullptr;
    }

    if (target == head) {
        head = head->next;
    }
    if (target == tail) {
        tail = tail->prev;
    }
    if (target->prev != nullptr) {
        target->prev->next = target->next;
    }
    if (target->next != nullptr) {
        target->next->prev = target->prev;
    }

    target->next = nullptr;
    target->prev = nullptr;
    return target;
}
```

Fungsi:

- Mencari pesanan aktif berdasarkan nomor.
- Menghapus node dari posisi mana pun: depan, tengah, atau belakang.
- Mengembalikan pointer pesanan agar bisa dimasukkan ke riwayat.

### 14. Menandai Pesanan Selesai: `main.cpp`

```cpp
Pesanan* selesai = pesananAktif.hapusPesanan(nomor);

if (selesai == nullptr) {
    std::cout << "Pesanan aktif tidak ditemukan.\n";
} else {
    selesai->status = "Selesai";
    riwayatPesanan.push(selesai);
}
```

Fungsi:

- Koki memasukkan nomor pesanan yang selesai.
- Program menghapus pesanan dari `ActiveOrderList`.
- Status berubah menjadi `Selesai`.
- Pesanan dimasukkan ke `HistoryStack`.

### 15. Stack Riwayat Pesanan: `HistoryStack.cpp`

```cpp
void HistoryStack::push(Pesanan* pesanan) {
    StackRiwayat* nodeBaru = new StackRiwayat(pesanan);
    nodeBaru->next = top;
    top = nodeBaru;
}
```

Fungsi:

- Membungkus pointer pesanan ke node stack.
- Node baru diletakkan di paling atas.
- Riwayat terbaru tampil lebih dulu.

### 16. Melihat Pesanan Selesai Terakhir: `HistoryStack.cpp`

```cpp
Pesanan* HistoryStack::peek() const {
    if (isEmpty()) {
        return nullptr;
    }
    return top->dataPesanan;
}
```

Fungsi:

- Mengambil pesanan paling atas tanpa menghapusnya.
- Dipakai di menu koki untuk menampilkan pesanan selesai terakhir.

### 17. Tree Kategori Menu: `CategoryTree.cpp`

```cpp
KategoriNode* CategoryTree::tambahKategori(KategoriNode* node, const std::string& kategori) {
    if (node == nullptr) {
        return new KategoriNode(kategori);
    }

    if (kategori < node->namaKategori) {
        node->left = tambahKategori(node->left, kategori);
    } else if (kategori > node->namaKategori) {
        node->right = tambahKategori(node->right, kategori);
    }

    return node;
}
```

Fungsi:

- Menyisipkan kategori berdasarkan urutan string.
- Kategori yang lebih kecil masuk ke kiri.
- Kategori yang lebih besar masuk ke kanan.
- Jika kategori sudah ada, node tidak dibuat ulang.

### 18. Validasi Input Angka: `main.cpp`

```cpp
int bacaInt(const std::string& prompt, int minimal = std::numeric_limits<int>::min()) {
    int nilai;

    while (true) {
        std::cout << prompt;
        if (std::cin >> nilai && nilai >= minimal) {
            clearInput();
            return nilai;
        }

        std::cout << "Input harus berupa angka";
        clearInput();
    }
}
```

Fungsi:

- Memastikan input angka benar.
- Bisa memberi batas minimal, misalnya jumlah pesanan minimal `1`.
- Mengulang input jika user memasukkan data yang tidak valid.

## Alur Program

### Alur Kasir Membuat Pesanan

```txt
Masuk sebagai Kasir
Pilih Buat Pesanan Baru
Masukkan nama pelanggan atau nomor meja
Tambah item menu
Pilih ID menu
Masukkan jumlah
Masukkan catatan
Tambah item lain atau berhenti
Kirim pesanan ke dapur
```

### Alur Koki Memproses Pesanan

```txt
Masuk sebagai Koki
Lihat antrean pesanan
Proses pesanan berikutnya
Pesanan masuk daftar aktif
Lihat pesanan aktif
Tandai pesanan selesai
Pesanan masuk riwayat
```

### Contoh Skenario Lengkap

```txt
1. Program dijalankan.
2. User memilih Masuk sebagai Kasir.
3. Kasir membuat pesanan untuk Meja 4.
4. Kasir menambahkan Mie Ayam x2 dengan catatan Tidak pedas.
5. Kasir menambahkan Es Teh x2 dengan catatan Es sedikit.
6. Kasir mengirim pesanan ke dapur.
7. User kembali ke menu utama.
8. User memilih Masuk sebagai Koki.
9. Koki melihat antrean pesanan.
10. Koki memproses pesanan berikutnya.
11. Pesanan berpindah ke daftar aktif.
12. Koki menandai pesanan selesai.
13. Pesanan masuk riwayat.
14. Program selesai.
```

## Cara Compile dan Menjalankan

### Kebutuhan

- Compiler C++ dengan dukungan C++17.
- Contoh compiler: `g++`.
- Terminal atau PowerShell.

### Compile di Windows

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp src/MenuList.cpp src/OrderQueue.cpp src/HistoryStack.cpp src/ActiveOrderList.cpp src/CategoryTree.cpp -o kasir_dapur.exe
```

### Jalankan di Windows

```powershell
.\kasir_dapur.exe
```

Atau jika folder saat ini sudah masuk ke PATH terminal:

```powershell
kasir_dapur.exe
```

### Compile di Linux atau macOS

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp src/MenuList.cpp src/OrderQueue.cpp src/HistoryStack.cpp src/ActiveOrderList.cpp src/CategoryTree.cpp -o kasir_dapur
```

### Jalankan di Linux atau macOS

```bash
./kasir_dapur
```

## Cara Menjalankan Test

Jalankan dari PowerShell:

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\run_tests.ps1
```

Test akan melakukan:

- Compile aplikasi utama ke `tests/feature_app.exe`.
- Compile unit test ke `tests/unit_tests.exe`.
- Menjalankan unit test struktur data.
- Menjalankan feature test alur kasir dan koki.
- Mengecek output penting, seperti pesanan dibuat, item ditambahkan, pesanan dikirim, pesanan diproses, dan riwayat tampil.

Jika berhasil, output pentingnya:

```txt
Semua unit test struktur data PASS.
Semua feature test PASS.
```

## Ringkasan Unit Test

| Test | Yang Diuji |
|---|---|
| `testMenuList()` | Menu bisa ditambah, dicari, dan list tidak kosong setelah diisi. |
| `testOrderQueueFifoDanBatalTerakhir()` | Queue berjalan FIFO dan pesanan terakhir bisa dibatalkan. |
| `testActiveOrderList()` | Pesanan aktif bisa ditambah, dicari, dan dihapus. |
| `testHistoryStackLifo()` | Stack berjalan LIFO dengan `push`, `pop`, dan `peek`. |
| `testCategoryTreeTidakCrash()` | Tree kategori bisa menerima menu dari beberapa kategori. |

## Desain Memori

Program memakai alokasi dinamis dengan `new` untuk:

- `Menu`
- `ItemPesanan`
- `Pesanan`
- `StackRiwayat`
- `KategoriNode`

Beberapa pembersihan memori yang sudah ada:

- `MenuList::~MenuList()` menghapus semua node menu.
- `CategoryTree::~CategoryTree()` menghapus semua node kategori dan menu di dalam tree.
- `hapusPesanan()` di `main.cpp` menghapus pesanan dan semua itemnya.
- `HistoryStack::pop()` menghapus node stack yang diambil.

Catatan:

- Data pesanan aktif dan riwayat hidup selama program berjalan.
- Program terminal sederhana ini belum memakai smart pointer.
- Untuk pengembangan berikutnya, pengelolaan memori bisa dibuat lebih aman dengan `std::unique_ptr`.

## Validasi dan Penanganan Error

Program sudah menangani beberapa kondisi:

- Input angka tidak valid akan diminta ulang oleh `bacaInt()`.
- Jumlah pesanan minimal `1`.
- ID menu yang tidak ditemukan akan ditolak.
- Pesanan tanpa item tidak bisa dikirim ke dapur.
- Jika antrean kosong, koki tidak bisa memproses pesanan.
- Jika nomor pesanan aktif tidak ditemukan, pesanan tidak bisa ditandai selesai.
- Jika kasir keluar saat masih ada pesanan, program meminta konfirmasi kirim, batal, atau kembali.

## Batasan Program

- Data tidak tersimpan permanen.
- Tidak memakai file database.
- Tidak memakai database eksternal.
- Tidak menghitung harga.
- Tidak menghitung total pembayaran.
- Tidak mencatat waktu pesanan.
- Tidak memiliki login user.
- Tidak memiliki interface GUI.
- Riwayat hilang saat program ditutup.

## Ide Pengembangan

Beberapa fitur yang bisa ditambahkan:

- Harga menu dan total pembayaran.
- Cetak struk.
- Simpan riwayat ke file `.txt` atau `.csv`.
- Load menu dari file.
- Pencarian menu berdasarkan nama.
- Edit jumlah item sebelum pesanan dikirim.
- Hapus item tertentu dari pesanan.
- Estimasi waktu masak.
- Prioritas pesanan tertentu.
- Login sederhana untuk kasir dan koki.
- GUI berbasis desktop atau web.

## Kesimpulan

Proyek ini memperlihatkan bagaimana beberapa struktur data dapat bekerja bersama dalam satu sistem sederhana. `MenuList` dan `CategoryTree` mengatur data menu, `Pesanan` dan `ItemPesanan` menyimpan transaksi pesanan, `OrderQueue` mengatur antrean dapur, `ActiveOrderList` mengatur pesanan yang sedang diproses, dan `HistoryStack` menyimpan pesanan yang sudah selesai.

Alur utama sistem adalah:

```txt
Menu -> Pesanan -> Antrean Dapur -> Pesanan Aktif -> Riwayat Selesai
```
