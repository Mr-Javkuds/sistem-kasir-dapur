    #include <iomanip>
#include <iostream>
#include <limits>
#include <string>

#include "include/ActiveOrderList.hpp"
#include "include/CategoryTree.hpp"
#include "include/HistoryStack.hpp"
#include "include/MenuList.hpp"
#include "include/OrderQueue.hpp"

MenuList daftarMenu;
CategoryTree treeKategori;
OrderQueue antreanDapur;
HistoryStack riwayatPesanan;
ActiveOrderList pesananAktif;

int nomorPesananCounter = 1;

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int bacaInt(const std::string& prompt, int minimal = std::numeric_limits<int>::min()) {
    int nilai;

    while (true) {
        std::cout << prompt;
        if (std::cin >> nilai && nilai >= minimal) {
            clearInput();
            return nilai;
        }

        std::cout << "Input harus berupa angka";
        if (minimal != std::numeric_limits<int>::min()) {
            std::cout << " minimal " << minimal;
        }
        std::cout << ".\n";
        clearInput();
    }
}

std::string bacaTeks(const std::string& prompt) {
    std::string teks;
    std::cout << prompt;
    std::getline(std::cin, teks);
    return teks;
}

void tampilNomorPesanan(int nomor) {
    std::cout << "#" << std::right << std::setw(3) << std::setfill('0') << nomor
              << std::setfill(' ');
}

void tambahMenuAwal(int id, const std::string& nama, const std::string& kategori) {
    daftarMenu.tambahMenu(id, nama, kategori);
    treeKategori.tambahMenu(Menu(id, nama, kategori));
}

void seedMenu() {
    tambahMenuAwal(1, "Mie Ayam", "Makanan");
    tambahMenuAwal(2, "Bakso", "Makanan");
    tambahMenuAwal(3, "Nasi Goreng", "Makanan");
    tambahMenuAwal(4, "Es Teh", "Minuman");
    tambahMenuAwal(5, "Es Jeruk", "Minuman");
    tambahMenuAwal(6, "Kopi", "Minuman");
    tambahMenuAwal(7, "Roti Bakar", "Dessert");
    tambahMenuAwal(8, "Puding", "Dessert");
}

void hapusItemPesanan(ItemPesanan* item) {
    while (item != nullptr) {
        ItemPesanan* next = item->next;
        delete item;
        item = next;
    }
}

void hapusPesanan(Pesanan* pesanan) {
    if (pesanan == nullptr) {
        return;
    }
    hapusItemPesanan(pesanan->daftarItem);
    delete pesanan;
}

bool pesananPunyaItem(Pesanan* pesanan) {
    return pesanan != nullptr && pesanan->daftarItem != nullptr;
}

void kirimPesananKeDapur(Pesanan*& pesanan) {
    antreanDapur.enqueue(pesanan);
    std::cout << "Pesanan ";
    tampilNomorPesanan(pesanan->nomorPesanan);
    std::cout << " berhasil dikirim ke dapur. Status: Menunggu\n";
    pesanan = nullptr;
}

void tambahItemKePesanan(Pesanan* pesanan) {
    if (pesanan == nullptr) {
        std::cout << "Belum ada pesanan saat ini. Buat pesanan baru terlebih dahulu.\n";
        return;
    }

    daftarMenu.tampilMenu();

    int idMenu = bacaInt("\nMasukkan ID menu: ", 1);
    Menu* menu = daftarMenu.cariMenu(idMenu);

    if (menu == nullptr) {
        std::cout << "Menu dengan ID tersebut tidak ditemukan.\n";
        return;
    }

    int jumlah = bacaInt("Jumlah pesanan: ", 1);
    std::string catatan = bacaTeks("Catatan khusus (boleh kosong): ");

    ItemPesanan* itemBaru = new ItemPesanan(menu->id, menu->nama, jumlah, catatan);

    if (pesanan->daftarItem == nullptr) {
        pesanan->daftarItem = itemBaru;
    } else {
        ItemPesanan* temp = pesanan->daftarItem;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = itemBaru;
    }

    std::cout << "Item berhasil ditambahkan ke pesanan.\n";
}

void tambahBeberapaItemKePesanan(Pesanan* pesanan) {
    if (pesanan == nullptr) {
        std::cout << "Belum ada pesanan saat ini. Buat pesanan baru terlebih dahulu.\n";
        return;
    }

    std::string jawaban;
    do {
        tambahItemKePesanan(pesanan);
        jawaban = bacaTeks("Tambah jenis menu lagi? (y/n): ");
    } while (!jawaban.empty() && (jawaban[0] == 'y' || jawaban[0] == 'Y'));
}

void tampilDetailPesanan(Pesanan* pesanan) {
    if (pesanan == nullptr) {
        std::cout << "Pesanan tidak tersedia.\n";
        return;
    }

    std::cout << "\n====================================\n";
    std::cout << "PESANAN ";
    tampilNomorPesanan(pesanan->nomorPesanan);
    std::cout << "\n";
    std::cout << "Pelanggan/Meja : " << pesanan->namaPelanggan << "\n";
    std::cout << "Status         : " << pesanan->status << "\n";
    std::cout << "====================================\n";

    if (pesanan->daftarItem == nullptr) {
        std::cout << "Belum ada item menu.\n";
        return;
    }

    std::cout << "Daftar Menu:\n";
    ItemPesanan* item = pesanan->daftarItem;
    int nomor = 1;
    while (item != nullptr) {
        std::cout << nomor << ". " << item->namaMenu << " x" << item->jumlah << "\n";
        std::cout << "   Catatan: " << (item->catatan.empty() ? "-" : item->catatan) << "\n";
        item = item->next;
        nomor++;
    }
}

void tampilPesananAktifDetail() {
    if (pesananAktif.isEmpty()) {
        std::cout << "Tidak ada pesanan aktif.\n";
        return;
    }

    int pilihan;
    do {
        std::cout << "\n========== PESANAN AKTIF ==========\n";
        std::cout << "1. Tampil maju\n";
        std::cout << "2. Tampil mundur\n";
        std::cout << "3. Cari detail berdasarkan nomor pesanan\n";
        std::cout << "4. Kembali\n";
        pilihan = bacaInt("Pilih menu: ");

        if (pilihan == 1) {
            pesananAktif.tampilMaju();
        } else if (pilihan == 2) {
            pesananAktif.tampilMundur();
        } else if (pilihan == 3) {
            int nomor = bacaInt("Masukkan nomor pesanan: ", 1);
            Pesanan* ditemukan = pesananAktif.cariPesanan(nomor);
            if (ditemukan == nullptr) {
                std::cout << "Pesanan aktif tidak ditemukan.\n";
            } else {
                tampilDetailPesanan(ditemukan);
            }
        } else if (pilihan != 4) {
            std::cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 4);
}

void menuKasir() {
    Pesanan* pesananSaatIni = nullptr;
    int pilihan;
    bool keluar = false;

    do {
        std::cout << "\n========== MENU KASIR ==========\n";
        std::cout << "1. Lihat Daftar Menu\n";
        std::cout << "2. Buat Pesanan Baru\n";
        std::cout << "3. Tambah Item ke Pesanan\n";
        std::cout << "4. Lihat Pesanan Saat Ini\n";
        std::cout << "5. Kirim Pesanan ke Dapur\n";
        std::cout << "6. Batalkan Pesanan Terakhir\n";
        std::cout << "7. Lihat Pesanan yang Sudah Dikirim\n";
        std::cout << "8. Keluar\n";
        pilihan = bacaInt("Pilih menu: ");

        if (pilihan == 1) {
            daftarMenu.tampilMenu();
            treeKategori.tampilKategori();
        } else if (pilihan == 2) {
            if (pesananSaatIni != nullptr) {
                std::cout << "Masih ada pesanan saat ini. Kirim atau batalkan terlebih dahulu.\n";
                continue;
            }

            std::string namaPelanggan = bacaTeks("Masukkan nama pelanggan / nomor meja: ");
            if (namaPelanggan.empty()) {
                namaPelanggan = "Tanpa Nama";
            }

            pesananSaatIni = new Pesanan(nomorPesananCounter++, namaPelanggan);
            std::cout << "Pesanan ";
            tampilNomorPesanan(pesananSaatIni->nomorPesanan);
            std::cout << " berhasil dibuat.\n";
        } else if (pilihan == 3) {
            tambahBeberapaItemKePesanan(pesananSaatIni);
        } else if (pilihan == 4) {
            tampilDetailPesanan(pesananSaatIni);
        } else if (pilihan == 5) {
            if (!pesananPunyaItem(pesananSaatIni)) {
                std::cout << "Pesanan belum memiliki item, tidak bisa dikirim ke dapur.\n";
                continue;
            }

            kirimPesananKeDapur(pesananSaatIni);
        } else if (pilihan == 6) {
            if (pesananSaatIni != nullptr) {
                std::cout << "Pesanan ";
                tampilNomorPesanan(pesananSaatIni->nomorPesanan);
                std::cout << " dibatalkan sebelum dikirim.\n";
                hapusPesanan(pesananSaatIni);
                pesananSaatIni = nullptr;
            } else {
                Pesanan* dibatalkan = antreanDapur.batalkanPesananTerakhir();
                if (dibatalkan == nullptr) {
                    std::cout << "Tidak ada pesanan menunggu yang bisa dibatalkan.\n";
                } else {
                    std::cout << "Pesanan ";
                    tampilNomorPesanan(dibatalkan->nomorPesanan);
                    std::cout << " dibatalkan dari antrean dapur.\n";
                    hapusPesanan(dibatalkan);
                }
            }
        } else if (pilihan == 7) {
            antreanDapur.tampilAntrean();
        } else if (pilihan == 8) {
            if (pesananSaatIni == nullptr) {
                keluar = true;
            } else if (pesananPunyaItem(pesananSaatIni)) {
                std::cout << "\nMasih ada pesanan saat ini yang belum dikirim.\n";
                std::cout << "1. Kirim ke dapur lalu keluar\n";
                std::cout << "2. Batalkan pesanan lalu keluar\n";
                std::cout << "3. Kembali ke menu kasir\n";
                int konfirmasi = bacaInt("Pilih menu: ");

                if (konfirmasi == 1) {
                    kirimPesananKeDapur(pesananSaatIni);
                    keluar = true;
                } else if (konfirmasi == 2) {
                    std::cout << "Pesanan ";
                    tampilNomorPesanan(pesananSaatIni->nomorPesanan);
                    std::cout << " dibatalkan sebelum keluar.\n";
                    hapusPesanan(pesananSaatIni);
                    pesananSaatIni = nullptr;
                    keluar = true;
                } else if (konfirmasi != 3) {
                    std::cout << "Pilihan tidak valid. Kembali ke menu kasir.\n";
                }
            } else {
                std::cout << "\nPesanan saat ini belum memiliki item.\n";
                std::cout << "1. Batalkan pesanan lalu keluar\n";
                std::cout << "2. Kembali ke menu kasir\n";
                int konfirmasi = bacaInt("Pilih menu: ");

                if (konfirmasi == 1) {
                    std::cout << "Pesanan ";
                    tampilNomorPesanan(pesananSaatIni->nomorPesanan);
                    std::cout << " dibatalkan sebelum keluar.\n";
                    hapusPesanan(pesananSaatIni);
                    pesananSaatIni = nullptr;
                    keluar = true;
                } else if (konfirmasi != 2) {
                    std::cout << "Pilihan tidak valid. Kembali ke menu kasir.\n";
                }
            }
        } else {
            std::cout << "Pilihan tidak valid.\n";
        }
    } while (!keluar);

    if (pesananSaatIni != nullptr) {
        hapusPesanan(pesananSaatIni);
    }
}

void menuKoki() {
    int pilihan;

    do {
        std::cout << "\n========== SISTEM DAPUR ==========\n";
        std::cout << "1. Lihat Antrean Pesanan\n";
        std::cout << "2. Proses Pesanan Berikutnya\n";
        std::cout << "3. Lihat Pesanan yang Sedang Diproses\n";
        std::cout << "4. Tandai Pesanan Selesai\n";
        std::cout << "5. Lihat Riwayat Pesanan\n";
        std::cout << "6. Keluar\n";
        pilihan = bacaInt("Pilih menu: ");

        if (pilihan == 1) {
            antreanDapur.tampilAntrean();
        } else if (pilihan == 2) {
            Pesanan* pesanan = antreanDapur.dequeue();

            if (pesanan == nullptr) {
                std::cout << "Tidak ada antrean pesanan. Buat dan kirim pesanan dari menu Kasir terlebih dahulu.\n";
            } else {
                pesanan->status = "Diproses";
                pesananAktif.tambahPesananAktif(pesanan);

                std::cout << "Pesanan ";
                tampilNomorPesanan(pesanan->nomorPesanan);
                std::cout << " sedang diproses.\n";
                tampilDetailPesanan(pesanan);
            }
        } else if (pilihan == 3) {
            tampilPesananAktifDetail();
        } else if (pilihan == 4) {
            int nomor = bacaInt("Masukkan nomor pesanan yang selesai: ", 1);
            Pesanan* selesai = pesananAktif.hapusPesanan(nomor);

            if (selesai == nullptr) {
                std::cout << "Pesanan aktif tidak ditemukan.\n";
            } else {
                selesai->status = "Selesai";
                riwayatPesanan.push(selesai);
                std::cout << "Pesanan ";
                tampilNomorPesanan(nomor);
                std::cout << " selesai dan masuk ke riwayat.\n";
            }
        } else if (pilihan == 5) {
            riwayatPesanan.tampilRiwayat();
            Pesanan* terakhir = riwayatPesanan.peek();
            if (terakhir != nullptr) {
                std::cout << "\nPesanan selesai terakhir: ";
                tampilNomorPesanan(terakhir->nomorPesanan);
                std::cout << " - " << terakhir->namaPelanggan << "\n";
            }
        } else if (pilihan != 6) {
            std::cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 6);
}

int main() {
    seedMenu();
    int pilihan;

    do {
        std::cout << "\n====================================\n";
        std::cout << " SISTEM PESANAN KASIR KE DAPUR\n";
        std::cout << "====================================\n";
        std::cout << "1. Masuk sebagai Kasir\n";
        std::cout << "2. Masuk sebagai Koki\n";
        std::cout << "3. Keluar\n";
        pilihan = bacaInt("Pilih menu: ");

        if (pilihan == 1) {
            menuKasir();
        } else if (pilihan == 2) {
            menuKoki();
        } else if (pilihan == 3) {
            std::cout << "Program selesai.\n";
        } else {
            std::cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 3);

    return 0;
}
