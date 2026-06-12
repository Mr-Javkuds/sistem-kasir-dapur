#include "../include/ActiveOrderList.hpp"

#include <iomanip>
#include <iostream>

ActiveOrderList::ActiveOrderList() : head(nullptr), tail(nullptr) {}

bool ActiveOrderList::isEmpty() const {
    return head == nullptr;
}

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

Pesanan* ActiveOrderList::cariPesanan(int nomorPesanan) const {
    Pesanan* temp = head;
    while (temp != nullptr) {
        if (temp->nomorPesanan == nomorPesanan) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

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

void ActiveOrderList::tampilMaju() const {
    if (isEmpty()) {
        std::cout << "Tidak ada pesanan aktif.\n";
        return;
    }

    std::cout << "\n========== PESANAN AKTIF (MAJU) ==========\n";
    Pesanan* temp = head;
    while (temp != nullptr) {
        std::cout << "< Pesanan #" << std::right << std::setw(3) << std::setfill('0')
                  << temp->nomorPesanan << std::setfill(' ') << " - "
                  << temp->namaPelanggan << " - " << temp->status << " >\n";
        temp = temp->next;
    }
}

void ActiveOrderList::tampilMundur() const {
    if (isEmpty()) {
        std::cout << "Tidak ada pesanan aktif.\n";
        return;
    }

    std::cout << "\n========== PESANAN AKTIF (MUNDUR) ==========\n";
    Pesanan* temp = tail;
    while (temp != nullptr) {
        std::cout << "< Pesanan #" << std::right << std::setw(3) << std::setfill('0')
                  << temp->nomorPesanan << std::setfill(' ') << " - "
                  << temp->namaPelanggan << " - " << temp->status << " >\n";
        temp = temp->prev;
    }
}
