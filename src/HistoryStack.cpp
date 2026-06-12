#include "../include/HistoryStack.hpp"

#include <iomanip>
#include <iostream>

HistoryStack::HistoryStack() : top(nullptr) {}

bool HistoryStack::isEmpty() const {
    return top == nullptr;
}

void HistoryStack::push(Pesanan* pesanan) {
    StackRiwayat* nodeBaru = new StackRiwayat(pesanan);
    nodeBaru->next = top;
    top = nodeBaru;
}

Pesanan* HistoryStack::pop() {
    if (isEmpty()) {
        return nullptr;
    }

    StackRiwayat* temp = top;
    Pesanan* pesanan = temp->dataPesanan;
    top = top->next;
    delete temp;
    return pesanan;
}

Pesanan* HistoryStack::peek() const {
    if (isEmpty()) {
        return nullptr;
    }
    return top->dataPesanan;
}

void HistoryStack::tampilRiwayat() const {
    if (isEmpty()) {
        std::cout << "Riwayat pesanan selesai masih kosong.\n";
        return;
    }

    std::cout << "\n========== RIWAYAT PESANAN SELESAI ==========\n";
    StackRiwayat* temp = top;
    while (temp != nullptr) {
        std::cout << "Pesanan #" << std::right << std::setw(3) << std::setfill('0')
                  << temp->dataPesanan->nomorPesanan << std::setfill(' ') << " - "
                  << temp->dataPesanan->namaPelanggan << " - "
                  << temp->dataPesanan->status << "\n";
        temp = temp->next;
    }
}
