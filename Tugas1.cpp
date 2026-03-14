#include <iostream>
#include <iomanip>
#include <cstring>

using namespace std;
	
struct film {
	char judul[100];
	int harga;
	int tahun;
	float rating;
};
	
film arr[200];
int jumlahFilm = 0;


// Menampilkan menu
void tampilMenu() {
	cout << endl;
	cout << "+-----------------------------------+" << endl;
	cout << "|     NETFILM SYSTEM - DASHBOARD    |" << endl;
	cout << "+-----------------------------------+" << endl;
	cout << "|                                   |" << endl;
	cout << "| " << left << setw(34) << "[1] Lihat Katalog Film" << "|" << endl;
	cout << "| " << left << setw(34) << "[2] Urutkan Rating (Quick Sort)" << "|" << endl;
	cout << "| " << left << setw(34) << "[3] Urutkan Abjad (Bubble Sort)"<< "|" << endl;
	cout << "| " << left << setw(34) << "[4] Cari Film (Linear Search)" << "|" << endl;
	cout << "| " << left << setw(34) << "[5] Cari Film (Binary Search)" << "|" << endl;
	cout << "| " << left << setw(34) << "[6] Tambah Film Baru" << "|" << endl;
	cout << "| " << left << setw(34) << "[0] Keluar & Simpan" << "|" << endl;
	cout << "|                                   |" << endl;
	cout << "+-----------------------------------+" << endl;
	cout << endl;	
}


// Enter untuk melanjutkan
void enter() {
	cout << "\nTekan Enter untuk melanjutkan...";
	cin.ignore();
	cin.get();
}


// Menampilkan katalog film
void tampilKatalog() {
	cout << "\nN E T F I L M  C O N T E N T  K A T A L O G" << endl;
	cout << "-------------------------------------------------------------------" << endl;
	cout << " ID  JUDUL FILM                    LISENSI      TAHUN    RATING   " << endl;
	cout << "-------------------------------------------------------------------" << endl;
	
	if (jumlahFilm == 0) {
		cout << " (Katalog masih kosong)\n";
	} else {
		for (int i = 0; i < jumlahFilm; i++) {
			cout << left << " [" << right << setw(1) << i + 1 << "]" << "  " << left << setw(30) << arr[i].judul << "Rp " << left << setw(10) << arr[i].harga << setw(8) << arr[i].tahun << " " << arr[i].rating << endl;
		}
	}
	cout << "-------------------------------------------------------------------" << endl;
}


// Menyimpan data ke file
void simpanFile() {
	FILE *ptr = fopen("netfilm_db.txt", "w");
	if (ptr == NULL) {
		cout << "Gagal membuka file untuk disimpan!" << endl;
		return;
	}
	for (int i = 0; i < jumlahFilm; i++) {
		fprintf(ptr, "%s;%d;%d;%.1f\n", arr[i].judul, arr[i].harga, arr[i].tahun, arr[i].rating); 
	}
	fclose(ptr);
	cout << "[ SUCCESS ] Data berhasil disinkronkan ke netfilm_db.txt" << endl;
}


// Baca data dari file
void readFile() {
	FILE *ptr = fopen("netfilm_db.txt", "r");
	if (ptr == NULL) {
		return;
	}
	
	jumlahFilm = 0;
	while (fscanf(ptr, " %[^;];%d;%d;%f\n", arr[jumlahFilm].judul, &arr[jumlahFilm].harga, &arr[jumlahFilm].tahun, &arr[jumlahFilm].rating) != EOF) { 
		jumlahFilm++;
	}
	fclose(ptr);
}


// Quick Sort Rating Descending
void quickSort(int first, int last) {
	int low = first;
	int high = last;
	float pivot = arr[(first + last) / 2].rating;
	
	do {
		//cari dari kiri yang lebih kecil dari pivot
		while (arr[low].rating > pivot) low++;
		//cari dari kanan yang lebih besar dari pivot
		while (arr[high].rating < pivot) high--;
		
		if (low <= high) {
			film temp = arr[low];
			arr[low] = arr[high];
			arr[high] = temp;
			low++;
			high--;
		}
	} while (low <= high);
	
	if (first < high) quickSort(first, high);
	if (low < last) quickSort(low, last);
}


// Bubble Sort Judul Ascending
void bubbleSort() {
	film temp;
	for (int i = 0; i < jumlahFilm - 1; i++) {
		for (int j = 0; j < jumlahFilm - 1 - i; j++) {
			if (strcmp(arr[j].judul, arr[j+1].judul) > 0) {
				temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
			}
		}
	}
	tampilKatalog();
	cout << "[!] Katalog berhasil diurutkan berdasarkan abjad (A-Z)." << endl;
}


// Linear Search Judul
void linearSearch() {
	if (jumlahFilm >= 30) {
		cout << "[!] Jumlah film >= 30. Pakai [5] Binary Search." << endl;
		enter();
		return;
	}
	char cari[100];
	cout << "\nkeyword judul : ";
	cin.ignore();
	cin.getline(cari, 100);
	
	int index = 0;
	bool ketemu = false;
	
	while (index < jumlahFilm && ketemu != true) {
		if (strcmp(arr[index].judul, cari) == 0) {
			ketemu = true;
		} else {
			index++;
		}
	}
	
	if(ketemu) {
		cout << "[ FOUND ] " << arr[index].judul << " (" << arr[index].tahun << ")" << endl;
	} else {
		cout << "[!] Judul tidak ditemukan." << endl;
	}
}
	

// Binary Search Judul
void binarySearch() {
	if (jumlahFilm < 30) {
		cout << "[!] Jumlah Film < 30. Pakai [4] Linear search." << endl;
		enter();
		return;
	}
	char cari[100];
	cout << "\nJudul Lengkap (Exact) : ";
	cin.ignore();
	cin.getline(cari, 100);
	
	int awal = 0; 
	int akhir = jumlahFilm - 1;
	int tengah = 0;
	bool found = false;
	
	while ((!found) && (awal <= akhir)) {
		tengah = (awal + akhir) / 2;
		if (strcmp(cari, arr[tengah].judul) == 0) {
			found = true;
		} else if (strcmp(cari, arr[tengah].judul) < 0) {
			akhir = tengah - 1;
		} else {
			awal = tengah + 1;
		}
	}
	
	if (found) {
		cout << "[ FOUND ] " << arr[tengah].judul << " (" << arr[tengah].tahun << ")" << endl;
	} else {
		cout << "[!] Judul tidak ditemukan. Pastikan data sudah di-sort A-Z." << endl;
	}
}


// Menambahkan film baru
void tambahFilm () {
	if (jumlahFilm >= 200) {
		cout << "[!] Kapasitas penuh!." << endl;
		return;
	}
	
	film data;
	cout << "\nInput Judul : ";
	cin.ignore();
	cin.getline(data.judul, 100);
	cout << "Input Harga : ";
	cin >> data.harga;
	cout << "Input Tahun : ";
	cin >> data.tahun;
	cout << "Input Rating : ";
	cin >> data.rating;
	arr[jumlahFilm] = data;
	jumlahFilm++;
	simpanFile();
	cout << "[ SUCCESS ] Film ditambahkan." << endl;
}

 
	
int main() {
	readFile();
	int pilihan;
	
	do {
		tampilMenu();
		cout << "Pilihan Menu > ";
		cin >> pilihan;
		
		switch (pilihan) {
			case 1: tampilKatalog();
					enter();
					break;
					
			case 2: if (jumlahFilm < 2) {
						cout << "[!] Data tidak cukup untuk diurutkan." << endl;
					} else {
						quickSort(0, jumlahFilm - 1);
						tampilKatalog();
						cout << "[!] Katalog berhasil diurutkan berdasarkan rating tertinggi." << endl;
					}
					enter();
					break;	
					
			case 3: if (jumlahFilm < 2) {
						cout << "[!] Data tidak cukup untuk diurutkan." << endl;
					} else {
						bubbleSort();
					}
					enter();
					break;		
					
			case 4: linearSearch();
					enter();
					break;
					
			case 5: binarySearch();
					enter();
					break;
					
			case 6: tambahFilm();
					enter();
					break;
					
			case 0: simpanFile();
					cout << "\nKeluar Program. Terimakasih!." << endl;
					break;
				}
			} while (pilihan != 0);
			return 0;
		}
