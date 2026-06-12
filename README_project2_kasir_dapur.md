# Project 2 C++

Dokumen utama proyek ada di `README.md`.

Program ini adalah Sistem Catatan Pesanan Kasir ke Dapur berbasis struktur data C++ sesuai brief PDF:

- Single Linked List untuk daftar menu.
- Queue untuk antrean pesanan dapur.
- Stack untuk riwayat pesanan selesai.
- Double Linked List untuk pesanan aktif.
- Tree optional untuk kategori menu.
- Kasir bisa menambahkan lebih dari satu jenis menu dalam satu pesanan.

Compile:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp src/MenuList.cpp src/OrderQueue.cpp src/HistoryStack.cpp src/ActiveOrderList.cpp src/CategoryTree.cpp -o kasir_dapur.exe
```

Jalankan di Windows:

```bash
kasir_dapur.exe
```

Jalankan test:

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\run_tests.ps1
```
