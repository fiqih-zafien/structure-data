#include <iostream>
#include <string>

#define cls system("cls");
using namespace std;

struct Doctor {
    int id;
    string name;
    string specialization;
    bool available;    // true = tersedia, false = tidak tersedia
    Doctor* next;
};
Doctor* headDoctor = nullptr;

struct Patient {
    int id;             // Bisa auto increment dari global counter
    string name;
    int age;
    string address;
    string paymentStatus;  // "BPJS" atau "Mandiri"
    string doctorName;     // Nama dokter yang dipilih
    Patient* left;
    Patient* right;
};
Patient* rootPatient = nullptr;
int patientCounter = 0;  // Untuk ID pasien auto increment

struct QueueNode {
    Patient* patientData;
    QueueNode* next;
};

QueueNode* frontQueue = nullptr;
QueueNode* rearQueue = nullptr;

struct Inpatient {
    int patientID;
    string patientName;
    string room;
    int floor;
    Inpatient* left;
    Inpatient* right;
};
Inpatient* rootInpatient = nullptr;

struct StackNode {
    Patient* patientData;
    string medicine;
    StackNode* next;
};
StackNode* topStack = nullptr;

struct PaymentNode {
    Patient* patientData;
    string medicine;
    int medicineFee;
    int doctorFee;
    string paymentStatus; // "BPJS" atau "Mandiri"
    PaymentNode* next;
};
PaymentNode* topPayment = nullptr;


struct InpatientNode {
    string name;
    string room;
    int floor;
    InpatientNode* left;
    InpatientNode* right;
};

struct RoomNode {
    string name;
    RoomNode* next; // pointer ke node tetangga berikutnya
};

struct GraphRoom {
    string name;
    RoomNode* adjacencyList; // kepala linked list tetangga
};

void enqueueClinic(Patient* patient);
void pushPayment(Patient* patient, string medicine, int medicineFee, int doctorFee, string paymentStatus);
InpatientNode* rootInpatientNode = nullptr; // Tambahkan variabel global untuk BST InpatientNode

const int NUM_ROOMS = 6;
GraphRoom hospitalMap[NUM_ROOMS] = {
    {"Lobby", nullptr},
    {"Poli Umum", nullptr},
    {"Poli Anak", nullptr},
    {"Apotik", nullptr},
    {"Rawat Inap", nullptr},
    {"Kasir", nullptr}
};

///

Patient* insertPatient(Patient* root, Patient* newPatient) {
    if (root == nullptr) {
        return newPatient;
    }
    if (newPatient->id < root->id) {
        root->left = insertPatient(root->left, newPatient);
    } else {
        root->right = insertPatient(root->right, newPatient);
    }
    return root;
}

Doctor* findDoctor(string name) {
    Doctor* temp = headDoctor;
    while (temp != nullptr) {
        if (temp->name == name) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;  // Tidak ketemu
}

Patient* dequeueClinic() {
    if (frontQueue == nullptr) {
        cout << "Antrian klinik kosong.\n";
        return nullptr;
    }

    QueueNode* temp = frontQueue;
    Patient* patient = temp->patientData;
    frontQueue = frontQueue->next;

    if (frontQueue == nullptr) {
        rearQueue = nullptr;
    }
    delete temp;
    return patient;
}

Inpatient* insertInpatient(Inpatient* root, Inpatient* newNode) {
    if (root == nullptr) return newNode;

    if (newNode->patientID < root->patientID) {
        root->left = insertInpatient(root->left, newNode);
    } else {
        root->right = insertInpatient(root->right, newNode);
    }
    return root;
}

// Cari pasien antrian klinik pertama yang dokter-nya sesuai, lalu dequeue pasien tersebut
Patient* dequeueClinicByDoctor(string doctorName) {
    if (frontQueue == nullptr) {
        cout << "Antrian klinik kosong.\n";
        return nullptr;
    }

    QueueNode* current = frontQueue;
    QueueNode* prev = nullptr;

    while (current != nullptr) {
        if (current->patientData->doctorName == doctorName) {
            // Dequeue node ini
            if (prev == nullptr) {
                // Node depan queue
                frontQueue = current->next;
            } else {
                prev->next = current->next;
            }

            if (current == rearQueue) {
                rearQueue = prev;
            }

            Patient* patient = current->patientData;
            delete current;
            return patient;
        }
        prev = current;
        current = current->next;
    }
    cout << "Tidak ada pasien dengan dokter " << doctorName << " di antrian klinik.\n";
    return nullptr;
}

Patient* popApotik(string& obatKeluar) {
    if (topStack == nullptr) {
        cout << "Antrian apotik kosong.\n";
        obatKeluar = "";
        return nullptr;
    }

    StackNode* temp = topStack;
    Patient* pasien = temp->patientData;
    obatKeluar = temp->medicine;

    topStack = topStack->next;
    delete temp;

    return pasien;
}

PaymentNode* popPayment() {
    if (topPayment == nullptr) {
        cout << "Antrian pembayaran kosong.\n";
        return nullptr;
    }

    PaymentNode* temp = topPayment;
    topPayment = topPayment->next;
    return temp;
}

InpatientNode* insertInpatient(InpatientNode* root, string name, string room, int floor) {
    if (root == nullptr) {
        InpatientNode* newNode = new InpatientNode;
        newNode->name = name;
        newNode->room = room;
        newNode->floor = floor;
        newNode->left = newNode->right = nullptr;
        return newNode;
    }
    if (name < root->name)
        root->left = insertInpatient(root->left, name, room, floor);
    else if (name > root->name)
        root->right = insertInpatient(root->right, name, room, floor);
    else
        cout << "Pasien sudah terdaftar di rawat inap.\n";
    return root;
}

InpatientNode* searchInpatient(InpatientNode* root, string name) {
    if (root == nullptr || root->name == name)
        return root;
    if (name < root->name)
        return searchInpatient(root->left, name);
    else
        return searchInpatient(root->right, name);
}

// semua fungsi 
void mainmenu();
void setupDoctors();
void list_Doctor();
void registrasiPasien();
void tampilkanAntrianKlinik();
void outPatient();
void tampilkanAntrianApotik();
void drugTaken();
void payment();
void searchInpatientPatient(InpatientNode* root);
void addConnection(string from, string to);
void initHospitalMap();
void hospitalMapView();
void enqueueClinic(Patient* patient);
void pushApotik(Patient* patient, string medicine);
void pushPayment(Patient* patient, string medicine, int medicineFee, int doctorFee, string paymentStatus);


int main() {
    int choice;
    setupDoctors();       // buat linked list dokter
    initHospitalMap();      // buat peta graph rumah sakit

    while (true) {
        mainmenu();
        cout << "Pilih menu: ";
        cin >> choice;

        switch (choice) {
            case 1:
                list_Doctor();
                break;
            case 2:
                registrasiPasien();
                break;
            case 3:
            
                tampilkanAntrianKlinik();
                break;
            case 4:
                outPatient();
                break;
            case 5:
                tampilkanAntrianApotik();
                break;
            case 6:
                drugTaken();
                break;
            case 7:
                payment();
                break;
            case 8:
                searchInpatientPatient(rootInpatientNode);
                break;
            case 9:
                hospitalMapView();
                break;
            case 0:
                cout << "Program selesai. Terima kasih!\n";
                return 0;
            default:
                cout << "Pilihan tidak valid. Coba lagi.\n";
        }

        cout << "\n---------------------------------------\n";
    }

    return 0;
}

void mainmenu() {
    cout << "\n=== MENU UTAMA ===\n";
    cout << "1. Daftar Dokter\n";
    cout << "2. Registrasi Pasien\n";
    cout << "3. Tampilkan Antrian Klinik\n";
    cout << "4. Proses Outpatient\n";
    cout << "5. Tampilkan Antrian Apotik\n";
    cout << "6. Pengambilan Obat\n";
    cout << "7. Pembayaran\n";
    cout << "8. Cari Pasien Rawat Inap\n";
    cout << "9. Lihat Peta Rumah Sakit\n";
    cout << "0. Keluar\n";
}

void setupDoctors() {
    Doctor* d1 = new Doctor{101, "dr. Rafi", "Umum", true, nullptr};
    Doctor* d2 = new Doctor{102, "dr. Nadia", "Anak", true, nullptr};
    Doctor* d3 = new Doctor{103, "dr. Yusuf", "Bedah", true, nullptr};

    // Hubungkan linked list
    headDoctor = d1;
    d1->next = d2;
    d2->next = d3;
}

void list_Doctor() {
    cout << "=== Daftar Dokter ===\n";
    Doctor* temp = headDoctor;
    while (temp != nullptr) {
        cout << "ID: " << temp->id
             << " | Nama: " << temp->name
             << " | Spesialisasi: " << temp->specialization
             << " | Status: " << (temp->available ? "Tersedia" : "Tidak tersedia") << endl;
        temp = temp->next;
    }
    cout << endl;
}

void registrasiPasien() {
    cout << "=== Registrasi Pasien ===\n";
    Patient* newPatient = new Patient;
    newPatient->id = ++patientCounter;
    
    cout << "Nama Pasien: ";
    cin.ignore();
    getline(cin, newPatient->name);
    
    cout << "Umur: ";
    cin >> newPatient->age;
    cin.ignore();
    
    cout << "Alamat: ";
    getline(cin, newPatient->address);
    
    // Input status pembayaran harus BPJS atau Mandiri
    do {
        cout << "Status Pembayaran (BPJS/Mandiri): ";
        getline(cin, newPatient->paymentStatus);
    } while (newPatient->paymentStatus != "BPJS" && newPatient->paymentStatus != "Mandiri");
    
    // Pilih dokter, cek valid dan tersedia
    string dokterDipilih;
    Doctor* dokterPtr = nullptr;
    do {
        cout << "Pilih Dokter (masukkan nama dokter): ";
        getline(cin, dokterDipilih);
        dokterPtr = findDoctor(dokterDipilih);
        if (dokterPtr == nullptr) {
            cout << "Dokter tidak ditemukan. Coba lagi.\n";
        } else if (!dokterPtr->available) {
            cout << "Dokter sedang tidak tersedia. Pilih dokter lain.\n";
            dokterPtr = nullptr;
        }
    } while (dokterPtr == nullptr);
    
    newPatient->doctorName = dokterDipilih;
    newPatient->left = newPatient->right = nullptr;

    // Update status dokter jadi tidak tersedia
    dokterPtr->available = false;

    // Masukkan pasien ke BST
    rootPatient = insertPatient(rootPatient, newPatient);
    enqueueClinic(newPatient);


    cout << "Registrasi berhasil. Pasien ID: " << newPatient->id << endl;
}

void tampilkanAntrianKlinik() {
    if (frontQueue == nullptr) {
        cout << "Antrian klinik kosong.\n";
        return;
    }
    cout << "=== Antrian Klinik ===\n";
    QueueNode* temp = frontQueue;
    while (temp != nullptr) {
        cout << "Pasien ID: " << temp->patientData->id
             << " | Nama: " << temp->patientData->name
             << " | Dokter: " << temp->patientData->doctorName << endl;
        temp = temp->next;
    }
    cout << endl;
}

void enqueueClinic(Patient* patient) {
    QueueNode* newNode = new QueueNode;
    newNode->patientData = patient;
    newNode->next = nullptr;

    if (rearQueue == nullptr) {  // Queue kosong
        frontQueue = rearQueue = newNode;
    } else {
        rearQueue->next = newNode;
        rearQueue = newNode;
    }
    cout << "Pasien " << patient->name << " telah masuk antrian klinik.\n";
}

void pushApotik(Patient* patient, string medicine) {
    StackNode* newNode = new StackNode;
    newNode->patientData = patient;
    newNode->medicine = medicine;
    newNode->next = topStack;
    topStack = newNode;
    cout << "Pasien " << patient->name << " dengan obat " << medicine << " masuk antrian apotik.\n";
}

void outPatient() {
    cout << "=== Outpatient Process ===\n";
    cout << "Masukkan nama dokter yang akan diproses: ";
    string dokterDiproses;
    cin.ignore();
    getline(cin, dokterDiproses);

    Doctor* dokterPtr = findDoctor(dokterDiproses);
    if (dokterPtr == nullptr) {
        cout << "Dokter tidak ditemukan.\n";
        return;
    }

    Patient* pasien = dequeueClinicByDoctor(dokterDiproses);
    if (pasien == nullptr) return;

    cout << "Pasien yang sedang di proses: " << pasien->name << endl;

    cout << "Masukkan diagnosa: ";
    string diagnosa;
    getline(cin, diagnosa);

    cout << "Apakah pasien perlu rawat inap? (y/n): ";
    char jawab;
    cin >> jawab;

    if (jawab == 'y' || jawab == 'Y') {
        Inpatient* newInpatient = new Inpatient;
        newInpatient->patientID = pasien->id;
        newInpatient->patientName = pasien->name;
        cout << "Masukkan nomor ruang: ";
        cin >> newInpatient->room;
        cout << "Masukkan lantai: ";
        cin >> newInpatient->floor;
        newInpatient->left = newInpatient->right = nullptr;

        rootInpatient = insertInpatient(rootInpatient, newInpatient);
        cout << "Pasien " << pasien->name << " berhasil dimasukkan ke rawat inap.\n";
    } else {
        // Input obat
        cin.ignore();
        cout << "Masukkan nama obat yang cocok untuk pasien: ";
        string obat;
        getline(cin, obat);

        pushApotik(pasien, obat);
    }

    // Setelah proses outpatient, dokter kembali tersedia
    dokterPtr->available = true;
}

void drugTaken() {
    cout << "=== Pengambilan Obat ===\n";

    string obatKeluar;
    Patient* pasien = popApotik(obatKeluar);

    if (pasien == nullptr) return;

    cout << "Pasien: " << pasien->name << endl;
    cout << "Obat: " << obatKeluar << endl;

    cout << "Masukkan harga obat: ";
    int hargaObat;
    cin >> hargaObat;

    cout << "Masukkan status pembayaran (BPJS/Mandiri): ";
    string statusBayar;
    cin >> statusBayar;

    int doctorFee = 0;
    if (statusBayar == "Mandiri" || statusBayar == "mandiri") {
        cout << "Masukkan fee dokter: ";
        cin >> doctorFee;
    } else {
        cout << "BPJS, fee dokter gratis.\n";
    }

    pushPayment(pasien, obatKeluar, hargaObat, doctorFee, statusBayar);

}

// Fungsi untuk menampilkan antrian apotik (stack)
void tampilkanAntrianApotik() {
    if (topStack == nullptr) {
        cout << "Antrian apotik kosong.\n";
        return;
    }
    cout << "=== Antrian Apotik ===\n";
    StackNode* temp = topStack;
    while (temp != nullptr) {
        cout << "Pasien ID: " << temp->patientData->id
             << " | Nama: " << temp->patientData->name
             << " | Obat: " << temp->medicine << endl;
        temp = temp->next;
    }
    cout << endl;
}

void pushPayment(Patient* patient, string medicine, int medicineFee, int doctorFee, string paymentStatus) {
    PaymentNode* newNode = new PaymentNode;
    newNode->patientData = patient;
    newNode->medicine = medicine;
    newNode->medicineFee = medicineFee;
    newNode->doctorFee = doctorFee;
    newNode->paymentStatus = paymentStatus;
    newNode->next = topPayment;
    topPayment = newNode;
    cout << "Data pembayaran pasien " << patient->name << " berhasil ditambahkan ke antrian pembayaran.\n";
}

void payment() {
    cout << "=== Pembayaran ===\n";

    PaymentNode* payNode = popPayment();
    if (payNode == nullptr) return;

    cout << "Pasien: " << payNode->patientData->name << endl;
    cout << "Obat: " << payNode->medicine << endl;
    cout << "Status pembayaran: " << payNode->paymentStatus << endl;

    int total = 0;
    if (payNode->paymentStatus == "Mandiri" || payNode->paymentStatus == "mandiri") {
        total = payNode->medicineFee + payNode->doctorFee;
        cout << "Fee obat: " << payNode->medicineFee << endl;
        cout << "Fee dokter: " << payNode->doctorFee << endl;
    } else {
        total = 0;
        cout << "Semua biaya ditanggung BPJS (gratis).\n";
    }
    cout << "Total pembayaran: " << total << endl;

    delete payNode;
}

void searchInpatientPatient(InpatientNode* root) {
    cout << "Masukkan nama pasien rawat inap yang dicari: ";
    string cariNama;
    cin.ignore();
    getline(cin, cariNama);

    InpatientNode* found = searchInpatient(root, cariNama);
    if (found != nullptr) {
        cout << "Data pasien ditemukan:\n";
        cout << "Nama: " << found->name << endl;
        cout << "Ruangan: " << found->room << endl;
        cout << "Lantai: " << found->floor << endl;
    } else {
        cout << "Pasien dengan nama tersebut tidak ditemukan.\n";
    }
}

void addConnection(string from, string to) {
    int fromIndex = -1, toIndex = -1;

    for (int i = 0; i < NUM_ROOMS; ++i) {
        if (hospitalMap[i].name == from)
            fromIndex = i;
        if (hospitalMap[i].name == to)
            toIndex = i;
    }

    if (fromIndex == -1 || toIndex == -1) {
        cout << "Ruang tidak ditemukan.\n";
        return;
    }

    RoomNode* newNode = new RoomNode;
    newNode->name = to;
    newNode->next = hospitalMap[fromIndex].adjacencyList;
    hospitalMap[fromIndex].adjacencyList = newNode;

    // Jika koneksi dua arah
    RoomNode* newNodeBack = new RoomNode;
    newNodeBack->name = from;
    newNodeBack->next = hospitalMap[toIndex].adjacencyList;
    hospitalMap[toIndex].adjacencyList = newNodeBack;
}

void initHospitalMap() {
    addConnection("Lobby", "Poli Umum");
    addConnection("Lobby", "Poli Anak");
    addConnection("Poli Umum", "Rawat Inap");
    addConnection("Poli Anak", "Apotik");
    addConnection("Rawat Inap", "Kasir");
    addConnection("Apotik", "Kasir");
}

void hospitalMapView() {
    cout << "\n==== PETA RUMAH SAKIT ====\n";
    for (int i = 0; i < NUM_ROOMS; ++i) {
        cout << hospitalMap[i].name << " --> ";
        RoomNode* temp = hospitalMap[i].adjacencyList;
        while (temp != nullptr) {
            cout << temp->name;
            if (temp->next) cout << ", ";
            temp = temp->next;
        }
        cout << endl;
    }
}