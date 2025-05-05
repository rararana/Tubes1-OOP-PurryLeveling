# Tugas Besar 1 IF2010 Pemrograman Berorientasi Objek
## Purry Leveling
![image](https://github.com/user-attachments/assets/47b82d63-0312-4a61-9852-7c1e41c481c7)

### KLR - Kelompok OOPs
| Nama | NIM |
|------|-----|
| Ranashahira Reztaputri | 13523007 |
| Shannon Aurellius Anastasya Lie | 13523019 |
| Najwa Kahani Fatima | 13523043 |
| Mayla Yaffa Ludmilla | 13523050 |
| Naomi Risaka Sitorus | 13523122 |

## Deskripsi Singkat
<p align="justify">Purry Leveling adalah sebuah permainan berbasis teks yang dirancang menggunakan prinsip Pemrograman Berorientasi Objek (PBO), di mana pemain berperan sebagai seekor kucing petualang bernama Perry yang harus menjelajahi dungeon, mengalahkan monster, dan meningkatkan level serta kekuatannya. Dalam game ini, Perry dapat mengumpulkan berbagai item seperti senjata, armor, potion, dan pendant, yang dapat disimpan dalam backpack berukuran 8x4 dan dipakai untuk meningkatkan atribut tempur. Pemain juga dapat berinteraksi dengan sistem shop untuk membeli atau menjual item, serta mengatur equipment untuk strategi bertarung yang optimal. Selain itu, game ini dilengkapi dengan sistem inventory terstruktur, sistem leveling karakter, dan berbagai elemen gameplay yang mendorong pemain untuk berpikir strategis dalam memilih perlengkapan dan mengelola sumber daya.</p>

## Fitur Utama
1. Unit
   <br>Struktur dasar untuk semua entitas hidup (Character dan Mob), menyimpan atribut seperti health, attack, defense, dan sebagainya.
2. Character
   <br>Representasi pemain dalam game yang memiliki karakteristik tertentu tergantung pada tipe karakter yang dipilih. 
3. Mob
   <br>Musuh dalam dungeon yang harus dikalahkan oleh character.
4. Skill dan Skill Path
   <br>Kemampuan yang dimiliki unit yang dapat dikembangkan berdasarkan skill path.
5. Effect
   <br>Efek yang diberikan oleh skill atau item.
6. Chamber
   <br>Ruangan dalam dungeon yang berisi mob.
7. Dungeon
   <br>Tempat pertempuran bagi character untuk melatih diri dan mendapatkan resources, terdiri dari beberapa chamber.
8. Shop
   <br>Tempat jual beli item menggunakan gold.
9. Item
   <br>Barang seperti potion, armor, weapon, dan pendant yang dapat dipakai oleh karakter.
10. Inventory
    <br>Menyimpan item yang dimiliki pemain.
11. Save & Load
    <br>Memuat serta menyimpan konfigurasi permainan.  
12. Game (Global)
    <br>Mengatur keseluruhan alur permainan.

## Fitur Bonus
1. Quest
   <br>Misi tambahan yang memberikan reward jika diselesaikan pemain.
2. Cheat
   <br>Perintah khusus untuk memodifikasi game secara langsung.
3. Coin Gacha (Kreasi Kelompok)
   <br>Sistem gacha bagi pemain untuk mencoba keberuntungannya demi mendapatkan hadiah sebesar 300 koin.
4. Easter Egg (Kreasi Kelompok)
   <br>Kode tertentu yang jika dimasukkan pada menu permainan akan menghasilkan event tak terduga.
5. ASCII Styling (Kreasi Kelompok)
   <br>Membuat tampilan yang lebih menarik pada beberapa bagian permainan, seperti awal dan akhir permainan serta ketika masuk ke menu tertentu. 

## Struktur Program
```
├── Makefile
├── README.md
├── data
│   ├── config
│   └── default
├── include
│   ├── core
│   │   └── characters
│   ├── exceptions
│   ├── gameplay
│   │   └── effects
│   ├── system
│   └── utils
└── src
    ├── core             # Berisi unit, mob, dan character
    │   └── characters
    ├── gameplay         # Berisi effect, chamber, dungeon, game, skill, skillpath, cheat, cheatcode, dan quest
    │   └── effects
    ├── main.cpp         # Program utama yang menginisiasi game serta membersihkan hasil game
    ├── system           # Berisi item, inventory, dan shop
    └── utils            # Berisi config, factory, random generator, save, load, dan styling
```

## Cara Menjalankan
1. Clone repository ini dengan menjalankan perintah di bawah ini pada terminal IDE yang mendukung C++:
   ```sh
   git clone https://github.com/Labpro-21/if2010-2425-tubes-1-klr.git
2. Buka folder hasil clone di IDE.
3. Jalankan di terminal dengan perintah berikut:
   ```sh
   make run
4. Mainkan game Purry Leveling sesuai dengan perintah yang muncul di CLI.
> [!NOTE]
> Konfigurasi default yang dapat digunakan saat permainan dapat diakses dengan path ./data/config
