#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cstdlib>
using namespace std;

//menyimpan data karyawan
struct karyawan {
	int id;
	char nama[100];
};

//menyimpan data barang
struct barang {
	char nama[100];
	int harga, stok;
};

//login sebagai admin
bool loginAdmin() {
	string user, pw;
	
	cout << endl;
	cout << "===== LOGIN =====" << endl;
	cout << "username : ";
	cin >> user;
	cout << "password : ";
	cin >> pw;
	
	if (user == "admin" && pw == "123") {
		cout << "login berhasil" << endl;
		system("pause");
		return true;
	} else {
		cout << "username atau password salah, coba lagi" << endl;
		system ("pause");
		return false;
	}
}

//menambah data karyawan ke file
void tambahKaryawan() {
	FILE *file;
	int n;
	
	cout << endl;
	cout << "jumlah karyawan : ";
	cin >> n;
	
	karyawan *k = new karyawan[n]; //array dinamis
	
	file=fopen ("karyawan.txt","a");
	if (file == NULL) {
		cout << "file tidak dapat diakses" << endl;
		system("pause");
		return;
	}
	
	for (int i=0; i<n; i++) {
		cout << "\nData ke-" << i+1 << endl;
		cout << "ID : ";
		cin >> k[i].id;
		cin.ignore();
		cout << "nama : ";
		cin.getline(k[i].nama, 100);
		fprintf(file, "%d|%s\n", k[i].id, k[i].nama); //menyimpan id dan nama
	}
	fclose(file);
	delete[] k;
	
	cout << "data berhasil disimpan" << endl;
	system("pause");
}

//menampilkan data karyawan
void lihatKaryawan() {
	FILE *file;
	file=fopen ("karyawan.txt", "r");
	if (file==NULL) {
		cout << " belum ada data" << endl;
		system("pause");
		return;
	}
	
	karyawan k;
    char line[200];

    cout << "\n==============================\n";
    cout << left << setw(10) << "ID" << setw(20) << "nama" << endl;
    cout << "==============================\n";

    while(fgets(line, sizeof(line), file)){
        sscanf(line, "%d|%[^\n]",&k.id, k.nama); //membaca data dari file lalu dipisahkan berdasarkan "|"
        cout << left << setw(10) << k.id << setw(20) << k.nama << endl;
    }
    cout << "==============================\n";
	
	fclose(file);
	system("pause");
}

//mencari karyawan dari id nya
void cariKaryawan() {
	FILE *file;
	int cariID;
	bool ketemu=false;
	cout << "\nmasukkan ID karyawan : " << endl;
	cin >> cariID;
	
	file=fopen("karyawan.txt", "r");
	if (file == NULL) {
		cout << "file tidak ditemukan" << endl;
		system("pause");
		return;
	}
	karyawan k;
	char line[200];
	
	while (fgets(line, sizeof(line), file)) {
		sscanf (line, "%d|%[^\n]",&k.id,k.nama);
		if (k.id == cariID) {
			cout << "data ditemukan" << endl;
			cout << "ID : "<< k.id << endl;
			cout << "nama : " << k.nama << endl;
			ketemu = true;
			break;
		}
	}
	if (!ketemu) {
		cout << "data tidak ditemukan" << endl;
	}
	fclose(file);
	system("pause");
}

//menu admin
void menuAdmin() {
	int pilih;
	
	do {
		system("cls");
		cout << "===== MENU ADMIN =====" << endl;
		cout << "1. tambah data karyawan" << endl;
		cout << "2. lihat data karyawan" << endl;
		cout << "3. searching data karyawan" << endl;
		cout << "4. logout" << endl;
		cout << "pilih : ";
		cin >> pilih;
		
		switch (pilih) {
			case 1 : tambahKaryawan(); break;
			case 2 : lihatKaryawan(); break;
			case 3 : cariKaryawan(); break;
		}
	} while (pilih!=4);
}

//menambah barang
void tambahBarang() {
	FILE *file;
	int n;
	cout << "\njumlah barang : ";
	cin >> n;
	
	barang *b = new barang[n];
	file=fopen("barang.txt", "a");
	if (file == NULL) {
		cout << "file tidak dapat diakses" << endl;
		system ("pause");
		return;
	}
	for (int i=0; i<n; i++) {
		cin.ignore();
		cout << "\nnama barang : ";
		cin.getline(b[i].nama, 100);
		cout << "harga : ";
		cin >> b[i].harga;
		cout << "stok : ";
		cin >> b[i].stok;
		
		fprintf(file,"%s|%d|%d\n",b[i].nama,b[i].harga,b[i].stok);
	}
	fclose(file);
	delete[]b;
	
	cout << "data berhasil ditambahkan " << endl;
	system("pause");
}

//bubblesort berdasar harga
void bubblesortBarang(barang arr[], int n) {
    for(int i=0; i<n-1; i++) {
        for(int j=0; j<n-i-1; j++) {
            if(arr[j].harga>arr[j+1].harga) {
                barang temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

//pivot untuk quicksort
int partition(barang arr[], int low, int high) {
    double pivot = arr[high].harga;
    int i = low-1;

    for(int j=low; j<high; j++) {

        if(arr[j].harga>=pivot) {
            i++;

            barang temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    barang temp = arr[i+1];
    arr[i+1] = arr[high];
    arr[high] = temp;

    return i+1;
}

//quicksort berdasar harga
void quicksortBarang(barang arr[], int low, int high) {
    if(low < high) {
        int p = partition(arr, low, high);
        quicksortBarang(arr, low,p-1);
        quicksortBarang(arr, p+1,high);
    }
}

//sequential search berdasar nama barang
int sequentialSearch(barang arr[], int n, const char *nama) {
	for(int i=0; i<n; i++) {
		if(strcmp(arr[i].nama, nama) ==0) {
			return i;
		}
	}
	return -1;
}

//mengurutkan barang
void sortNamaBarang(barang arr[], int n) {
    for(int i=0; i<n-1; i++) {
        for(int j=0; j<n-i-1; j++) {
            if(strcmp(arr[j].nama, arr[j+1].nama) >0) {

                barang temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

//binarysort
int binarySearch(barang arr[], int n, const char *nama) {
    int kiri = 0;
    int kanan = n-1;

    while (kiri<=kanan) {
        int mid =(kiri+kanan)/2;
        int cmp = strcmp(arr[mid].nama, nama);
        if(cmp == 0) return mid;
        if(cmp < 0)
            kiri = mid+1;
        else
            kanan = mid-1;
    }
    return -1;
}

//melihat data barang
void lihatBarang() {
	FILE *file;
	int n=0;
	char line[200];
	
	file=fopen("barang.txt", "r");
	if (file == NULL) {
		cout << "belum ada data" << endl;
		system("pause");
		return;
	} while (fgets(line,sizeof(line),file)) {
		n++;
	}
	rewind (file);
	
	barang *b = new barang[n];

    for(int i=0;i<n;i++){
        fgets(line,sizeof(line),file);
        sscanf(line,"%[^|]|%d|%d",b[i].nama,&b[i].harga,&b[i].stok);
    }
    
   fclose(file);
   char pilih;
   
   cout << "\nsorting harga" << endl;
   cout << "a. ascending" << endl;
   cout << "b. descending" << endl;
   cout << "pilih : ";
   cin >> pilih;
   
   if (pilih == 'a') {
	   bubblesortBarang(b,n);
   } else {
	   quicksortBarang(b,0,n-1);
   }
   
   cout << "\n======================================\n";
   cout << left << setw(15) << "nama" 
		<< setw(10) << "harga" 
		<< setw(10) << "stok" << endl;
   cout << "======================================\n";

    for (int i=0;i<n;i++){
        cout << left << setw(15) << b[i].nama 
        << setw(10) << b[i].harga 
        << setw(10) << b[i].stok << endl;
    }
	cout << "======================================\n";

    delete[] b;
    system("pause");
}

//mengedit barang
void editBarang() {
    FILE *file;
    char line[200];
    int n = 0;

    file = fopen("barang.txt", "r");
    if(file == NULL){
        cout << "belum ada data barang" << endl;
        system("pause");
        return;
    }
    while(fgets(line,sizeof(line),file)) {
        n++;
    }
    rewind(file);

    barang *b = new barang[n];

    for(int i=0; i<n; i++) {
        fgets(line, sizeof(line),file);
        sscanf(line, "%[^|]|%d|%d", b[i].nama, &b[i].harga, &b[i].stok);
    }
    fclose(file);
    
    char cari[100];
    bool ketemu = false;
    cout << "\nmasukkan nama barang yang ingin diedit : ";
    cin.ignore();
    cin.getline(cari, 100);

    for(int i=0; i<n; i++) {
        if(strcmp(b[i].nama, cari)==0) {
            cout << "data ditemukan" << endl;
            cout << "nama : " << b[i].nama << endl;
            cout << "harga lama : " << b[i].harga << endl;
            cout << "stok lama : " << b[i].stok << endl;
            cout << "\nharga baru : ";
            cin >> b[i].harga;
            cout << "stok baru : ";
            cin >> b[i].stok;
            ketemu = true;
            break;
        }
    }
    if(!ketemu) {
        cout << "barang tidak ditemukan" << endl;
        delete[] b;
        system("pause");
        return;
    }
    file = fopen("barang.txt","w");
    for(int i=0; i<n; i++) {
        fprintf(file,"%s|%d|%d\n", b[i].nama, b[i].harga, b[i].stok);
    }
    fclose(file);
    delete[] b;

    cout << "\ndata berhasil diupdate" << endl;
    system("pause");
}

//mencari barang
void cariBarang() {
	FILE *file;
	char cariBrg[100];
	int metode;
	
	cout << "\n1. sequential search" << endl;
	cout << "2. binary search" << endl;
	cout << "pilih : ";
	cin >> metode;
	cin.ignore();
	cout << "nama barang : ";
	cin.getline(cariBrg, 100);
	
	file=fopen("barang.txt", "r");
	if(file == NULL) {
		cout << "file tidak ada" << endl;
		system("pause");
		return;
	}
	char line[200];
	int n=0;
	while(fgets(line,sizeof(line),file)){
        n++;
	}
	rewind(file);
	
	barang *b = new barang[n];
	
	for (int i=0; i<n; i++) {
        fgets(line, sizeof(line), file);
        sscanf(line,"%[^|]|%d|%d",b[i].nama,&b[i].harga,&b[i].stok);
    }
    fclose(file);
    int index;
    if (metode == 1) {
		index = sequentialSearch(b, n, cariBrg);
	} else {
		sortNamaBarang(b, n);
		index = binarySearch(b, n, cariBrg);
	}
	if (index != -1) {
		cout << "\ndata ditemukan" << endl;
		cout << "nama : " <<b[index].nama << endl;
		cout << "harga : " <<b[index].harga << endl;
		cout << "stok : " <<b[index].stok << endl;
	} else {
		cout << "data tidak ditemukan" << endl;
	}
	delete[] b;
	system("pause");
}

//menu karyawan
void menuKaryawan() {

    int pilih;

    do{
        system ("cls");
        cout << "===== MENU KARYAWAN =====" << endl;
        cout << "1. tambah barang" << endl;
        cout << "2. lihat barang" << endl;
        cout << "3. edit barang" << endl;
        cout << "4. cari barang" << endl;
        cout << "5. logout" << endl;
        cout << "pilih : ";
        cin >> pilih;

        switch (pilih) {
            case 1: tambahBarang(); break;
            case 2: lihatBarang(); break;
            case 3: editBarang(); break;
            case 4: cariBarang(); break;
        }

    } while (pilih!=5);
}

//menu utama
void tampilkanMenu() {
	system("cls");
	cout << "==================================" <<endl;
    cout << "         COCOA HEAVEN" <<endl;
    cout << "==================================" <<endl;
    cout << "1. Login admin" <<endl;
    cout << "2. Menu karyawan" <<endl;
    cout << "3. Keluar" <<endl;
    cout << "pilih menu : ";
}

int main() {
	int pilih;
	
	do {
		tampilkanMenu();
		cin >> pilih;
		
		switch (pilih) {
			case 1: if(loginAdmin()) {
						menuAdmin();
					}
					break;
			case 2: menuKaryawan();
					break;
			case 3: cout << "program selesai, terimakasih" << endl;
					break;
		}
	} while (pilih!=3);
	
	return 0;
}
