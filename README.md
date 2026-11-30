# E-Book Shelf & Reading Recap Management

### Your Reading Journey, Wrapped in One Place!

## Description

**E-Book Shelf & Reading Recap Management** merupakan aplikasi pengelolaan koleksi buku digital yang membantu pengguna mengorganisasi ebook berdasarkan rak dan genre, sekaligus memantau perkembangan membaca.

Terinspirasi dari Spotify Wrapped, aplikasi ini menghadirkan fitur **Reading Recap** untuk merangkum kebiasaan membaca melalui statistik koleksi. Selain itu, terdapat fitur Reading Challenge, Persona Pembaca, dan Rekomendasi Bacaan untuk memberikan pengalaman membaca yang lebih menarik.

## Main Features

- **Shelf & Book Management**  
  Mengelola rak dan koleksi ebook, mulai dari menambah, mengubah, menghapus, hingga memindahkan ebook antar-rak.

- **Genre Classification**  
  Mengelompokkan ebook berdasarkan genre agar koleksi lebih terorganisasi.

- **Reading Progress Tracking**  
  Memantau halaman yang telah dibaca serta status ebook, mulai dari Belum Dibaca, Sedang Dibaca, hingga Selesai.

- **Reading Recap**  
  Menampilkan statistik membaca, seperti total halaman, jumlah ebook selesai, genre terfavorit, penulis terbanyak, dan ebook dengan rating tertinggi.

- **Reading Challenge**  
  Membantu pengguna mencapai target membaca dalam periode tertentu melalui perhitungan progres, evaluasi target, dan rekomendasi Quick Win.

- **Reader Persona & Recommendation**  
  Mengidentifikasi tipe pembaca berdasarkan kebiasaan membaca serta memberikan rekomendasi ebook sesuai genre dan penulis favorit.

## Data Structure

Aplikasi ini menggunakan **Multi Linked List (MLL)** dengan relasi Parent-Child satu ke banyak (1 to N).

- **Parent: Shelf (Rak)**  
  Menyimpan informasi rak, seperti ID, nama, deskripsi, jumlah ebook, dan kapasitas.

- **Child: Book (Ebook)**  
  Menyimpan informasi ebook, seperti judul, penulis, genre, deskripsi, jumlah halaman, progres membaca, rating, dan status.

Struktur ini memungkinkan satu rak menampung banyak ebook serta memudahkan pengelolaan dan pemindahan data antar-rak.

## Reading Recap

Reading Recap menjadi salah satu fitur utama aplikasi yang memberikan gambaran mengenai koleksi dan kebiasaan membaca pengguna melalui statistik seluruh rak, seperti:

- Total halaman yang telah dibaca.
- Jumlah ebook yang diselesaikan.
- Genre terfavorit dan penulis terbanyak.
- Ebook dengan rating tertinggi.
- Rak dengan progres membaca paling aktif.

## Project Goals

- Menerapkan konsep Multi Linked List dalam pengelolaan koleksi ebook.
- Mempermudah pengguna mengorganisasi dan memantau progres membaca.
- Meningkatkan motivasi membaca melalui Reading Recap, Reading Challenge, dan rekomendasi bacaan.

---

**E-Book Shelf & Reading Recap Management**  
*Organize Your Books, Track Your Progress, Celebrate Your Reading Journey.*