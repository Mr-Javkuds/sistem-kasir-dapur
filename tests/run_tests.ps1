$ErrorActionPreference = "Stop"

$root = Split-Path -Parent $PSScriptRoot
Set-Location $root

$sources = @(
    "src/MenuList.cpp",
    "src/OrderQueue.cpp",
    "src/HistoryStack.cpp",
    "src/ActiveOrderList.cpp",
    "src/CategoryTree.cpp"
)

Write-Host "Compile aplikasi untuk feature test..."
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp @sources -o tests/feature_app.exe

Write-Host "Compile unit test..."
g++ -std=c++17 -Wall -Wextra -pedantic tests/unit_tests.cpp @sources -o tests/unit_tests.exe

Write-Host "Jalankan unit test struktur data..."
& .\tests\unit_tests.exe

Write-Host "Jalankan feature test alur Kasir dan Koki..."
$inputText = @"
1
9
1
2
Meja 4
4
3
99
n
3
1
2
Tidak pedas
y
4
2
Es sedikit
n
8
3
5
7
8
2
1
2
3
1
2
3
1
4
4
1
5
6
3
"@

$outputText = ($inputText | & .\tests\feature_app.exe) -join "`n"

$checks = @(
    "Pilihan tidak valid.",
    "========== DAFTAR MENU ==========",
    "Pesanan #001 berhasil dibuat.",
    "Menu dengan ID tersebut tidak ditemukan.",
    "Item berhasil ditambahkan ke pesanan.",
    "Masih ada pesanan saat ini yang belum dikirim.",
    "Pesanan #001 berhasil dikirim ke dapur. Status: Menunggu",
    "Pesanan #001 - Meja 4 - Menunggu",
    "Detail item:",
    "Mie Ayam x2",
    "Catatan: Tidak pedas",
    "Es Teh x2",
    "Catatan: Es sedikit",
    "Pesanan #001 sedang diproses.",
    "========== PESANAN AKTIF (MAJU) ==========",
    "========== PESANAN AKTIF (MUNDUR) ==========",
    "Pesanan #001 selesai dan masuk ke riwayat.",
    "Pesanan #001 - Meja 4 - Selesai",
    "Program selesai."
)

foreach ($check in $checks) {
    if ($outputText -notlike "*$check*") {
        Write-Host $outputText
        throw "Feature test gagal. Output tidak mengandung: $check"
    }
}

Write-Host "Semua feature test PASS."
