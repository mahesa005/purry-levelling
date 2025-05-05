
# 🐾 Purry Leveling - Dungeon Adventure RPG (Tugas Besar IF2010 OOP)

## 📖 Deskripsi Singkat

**Purry Leveling** adalah sebuah game RPG turn-based berbasis CLI (Command Line Interface) di mana pemain berperan sebagai agen OWCA yang menjelajahi dungeon untuk mengalahkan monster, mendapatkan loot, dan menyelamatkan dunia dari ancaman *Cyborg*. Game ini dikembangkan dengan paradigma **Pemrograman Berorientasi Objek (OOP)** dalam bahasa **C++**.

## 🧩 Fitur Utama

- 🔁 **Pertarungan Turn-Based**
- 💪 **5 Tipe Karakter Berbeda**: Fighter, Mage, Assassin, Necromancer, dan Berserker.
- ⚔️ **Skill Tree & Effect** dengan sistem mastery dan branching.
- 🧟‍♂️ **Beragam Mob dan Boss** dengan AI dan skill unik.
- 🛍️ **Shop System** lengkap dengan restock, rarity, dan harga dinamis.
- 🎒 **Inventory System** berbasis grid 8x4 dengan sistem stacking dan equipment.
- 💾 **Save/Load Game State** secara penuh (inventory, shop, karakter).
- 💥 **Damage System Realistis** dengan scaling & modifier.
- 🧪 **Over 10 Custom Effect** yang dapat berasal dari skill maupun item.

## 💡 Implementasi Konsep OOP

- ✅ **Inheritance & Polymorphism**: Kelas `Unit`, `Character`, `Mob`, dan turunannya.
- ✅ **Abstract Class & Virtual Function**: `Effect`, `Character`, dan beberapa `Skill`.
- ✅ **Function & Operator Overloading**: Menambahkan item ke inventory dengan `+`, membandingkan skill dengan `==`.
- ✅ **Exception Handling**: Validasi inventory penuh, penggunaan item tidak valid, pemanggilan skill tanpa mana.
- ✅ **Template / Generic**: Template class untuk sistem item.
- ✅ **STL**: `vector`, `map`, `string`, `fstream`, dan `algorithm`.

## 🎮 Bonus Fitur & Kreativitas

- 🎨 **Warna dan Styling Terminal**: Menambahkan drama dalam pertarungan!
- 🌈 **EasterEgg** dan efek unik setiap Boss.

## 📁 Struktur Proyek

```
src/
├── main.cpp
├── unit/
│   ├── Unit.hpp / Unit.cpp
│   ├── Character.hpp / Character.cpp
│   └── mob/Mob.hpp / Mob.cpp
├── skill/
├── effect/
├── item/
├── dungeon/
├── shop/
├── inventory/
include/
config/
docs/
Makefile
```

## 🔧 Cara Menjalankan

### 💻 Compile dengan Makefile (Linux/WSL)
```bash
make
./purry
```

### 📦 Dependencies
- G++ 11/14/17
- Terminal ANSI-support (untuk warna teks)

## 💾 Format Simpan & Konfigurasi
- `/config/item.txt` – Berisi semua definisi item
- `/config/shop.txt` – Data shop yang akan di-load
- `/config/backpack.txt` – Inventory pemain
- `/config/mobloot.txt` – Loot drop dan probabilitasnya
- `/config/equipment.txt` – Item yang sedang dipakai pemain

## 🎯 Tim & Info Tambahan

- Dibuat untuk memenuhi Tugas Besar 1 IF2010 - Pemrograman Berorientasi Objek.
- Tim: ADD
