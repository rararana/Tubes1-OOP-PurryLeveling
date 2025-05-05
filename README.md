# Tugas Besar 1 IF2010 Pemrograman Berorientasi Objek
## Purry Leveling 
### KLR - Kelompok OOPs
| Nama | NIM |
|------|-----|
| Ranashahira Reztaputri | 13523007 |
| Shannon Aurellius Anastasya Lie | 13523019 |
| Najwa Kahani Fatima | 13523043 |
| Mayla Yaffa Ludmilla | 13523050 |
| Naomi Risaka Sitorus | 13523122 |

## Deskripsi Singkat
Purry Leveling adalah sebuah permainan berbasis teks yang dirancang menggunakan prinsip Pemrograman Berorientasi Objek (PBO), di mana pemain berperan sebagai seekor kucing petualang bernama Perry yang harus menjelajahi dungeon, mengalahkan monster, dan meningkatkan level serta kekuatannya. Dalam game ini, Perry dapat mengumpulkan berbagai item seperti senjata, armor, potion, dan pendant, yang dapat disimpan dalam backpack berukuran 8x4 dan dipakai untuk meningkatkan atribut tempur. Pemain juga dapat berinteraksi dengan sistem shop untuk membeli atau menjual item, serta mengatur equipment untuk strategi bertarung yang optimal. Selain itu, game ini dilengkapi dengan sistem inventory terstruktur, sistem leveling karakter, dan berbagai elemen gameplay yang mendorong pemain untuk berpikir strategis dalam memilih perlengkapan dan mengelola sumber daya.

## 4 Bot yang Dibuat
<b>1. Belle (Greedy Center Guard) </b><br/>
Belle menerapkan algoritma yang mengontrol jalur tengah dan siap menyerang balik. Pada algoritma ini, bot akan menuju ke tengah arena pada awal permainan. <br /><br />
<b>2. Ariel (Greedy Center Guard) </b><br />
Ariel menerapkan algoritma yang selalu mengincar musuh terdekat dengan serangan kuat. Pada algoritma ini, bot akan scan, memilih bot yang terdekat dan bergerak zig-zag menujunya sambil menyerang dengan serangan terkuat hingga bot tersebut sudah mati. <br /><br />
<b>3. Elsa (Greedy Swift Shooter) </b><br />
Elsa menerapkan algoritma yang menyerang cepat lalu kabur sebelum diserang balik. Pada algoritma ini, bot akan bergerak di arena dalam pola persegi. <br /><br />
<b>4. Moana (Wave Hunter) </b><br />
Moana menerapkan algoritma yang bergerak secara sinusoidal, menjaga jarak terhadap musuh, dan mengeluarkan tembakan berdasarkan jarak musuh.<br /><br />

## Struktur Program
```
Tubes1_biskitop/
├── doc/
│   ├── biskitop.txt
├── src/
│   ├── alternative-bots/
│   │   ├── Ariel/
│   │   ├── Elsa/
│   │   ├── Moana/
│   ├── Belle/
├── README.md
```

## Instalasi
1. **Install C# dan .NET**  
   - Unduh dan install .NET SDK dari Microsoft  
   - Pastikan C# sudah bisa digunakan dengan menjalankan:  
     ```bash
     dotnet --version
     ```
2. **Download dan Install Robocode Tank Royale**  
   - Unduh versi 0.30.0 dari [Robocode Tank Royale Releases](https://github.com/Ariel-HS/tubes1-if2211-starter-pack/releases/tag/v1.0)  
   - Ekstrak file yang diunduh ke folder pilihan  

## Cara Menjalankan
1. Clone repository ini dengan menjalankan perintah di bawah ini pada terminal IDE yang mendukung C# dan dotNET:
   ```sh
   git clone https://github.com/shanlie20/Tubes1_biskitop.git
2. Buka folder hasil clone di IDE.
3. Pindah ke directory Robocode Tank Royale diekstrak:
4. Jalankan di terminal :
   ```sh
   java -jar robocode-tankroyale-gui-0.30.0.jar
5. Klik ``Config``
6. Klik ``Boot Root Directories``
7. Klik ``Add`` dan pilih direktori bot yang ingin digunakan (yang telah diclone dan yang dari asisten), lalu klik ``OK``
8. Klik ``Battle``, lalu klik ``Start Battle``
9. Pilih mode yang ingin digunakan
10. Pilih bot-bot yang ingin dideploy
11. Tekan ``Boot``, tekan ``Add All``, dan ``Start Battle``
12. Robocode Tank Royale akan berjalan dan klik ``X`` untuk menutup hasil pertandingan
