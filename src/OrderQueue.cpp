#include "../include/OrderQueue.hpp"

#include <iomanip>
#include <iostream>

OrderQueue::OrderQueue() : front(nullptr), rear(nullptr) {}

namespace {
void tampilItemPesanan(const Pesanan* pesanan) {
    if (pesanan->daftarItem == nullptr) {
        std::cout << "  Belum ada item menu.\n";
        return;
    }

    ItemPesanan* item = pesanan->daftarItem;
    int nomor = 1;
    while (item != nullptr) {
        std::cout << "  " << nomor << ". " << item->namaMenu << " x" << item->jumlah << "\n";
        std::cout << "     Catatan: " << (item->catatan.empty() ? "-" : item->catatan) << "\n";
        item = item->next;
        nomor++;
    }
}
}

bool OrderQueue::isEmpty() const {
    return front == nullptr;
}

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

Pesanan* OrderQueue::batalkanPesananTerakhir() {
    if (isEmpty()) {
        return nullptr;
    }

    if (front == rear) {
        Pesanan* target = rear;
        front = rear = nullptr;
        target->next = nullptr;
        return target;
    }

    Pesanan* sebelumRear = front;
    while (sebelumRear->next != rear) {
        sebelumRear = sebelumRear->next;
    }

    Pesanan* target = rear;
    rear = sebelumRear;
    rear->next = nullptr;
    target->next = nullptr;
    return target;
}

void OrderQueue::tampilAntrean() const {
    if (isEmpty()) {
        std::cout << "Antrean dapur kosong. Buat dan kirim pesanan dari menu Kasir terlebih dahulu.\n";
        return;
    }

    std::cout << "\n========== ANTREAN DAPUR ==========\n";
    Pesanan* temp = front;
    while (temp != nullptr) {
        std::cout << "Pesanan #" << std::right << std::setw(3) << std::setfill('0')
                  << temp->nomorPesanan << std::setfill(' ') << " - "
                  << temp->namaPelanggan << " - " << temp->status << "\n";
        std::cout << "Detail item:\n";
        tampilItemPesanan(temp);
        temp = temp->next;
        if (temp != nullptr) {
            std::cout << "\n";
        }
    }
}

bool OrderQueue::berisiNomor(int nomorPesanan) const {
    Pesanan* temp = front;
    while (temp != nullptr) {
        if (temp->nomorPesanan == nomorPesanan) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}
