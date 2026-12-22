
// Hospital Management System
// Language: C++ (Dev-C++)  |  Data is stored in .txt files

// ---------- 1. HEADER FILES ----------
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <conio.h>
using namespace std;

// ---------- 2. DEPARTMENTS AND FILE NAMES ----------
const int DEPT_COUNT = 6;
const string DEPT_NAMES[DEPT_COUNT] = {"General", "Cardiology", "Orthopedics", "Neurology", "Pediatrics", "Gynecology"};

string deptFile(string type, int dept) {
    return type + "_" + DEPT_NAMES[dept] + ".txt";
}

const string MEDICINE_FILE = "medicines.txt";
const string SALES_FILE = "pharmacy_sales.txt";
const int LOW_STOCK = 20;
const string COUNTER_FILE = "counter_sales.txt";
const string ADMIN_FILE = "admin.txt";

// ---------- 3. SMALL HELPER FUNCTIONS ----------
void pauseScreen() {
    cout << "\nPress any key to continue...";
    getch();
}

void line() {
    cout << "--------------------------------------------------------------------------------\n";
}

void heading(string title) {
    system("cls");
    line();
    cout << "   " << title << endl;
    line();
}

string readText(string message) {
    string text;
    cout << message;
    getline(cin, text);
    for (int i = 0; i < text.length(); i++) {
        if (text[i] == '|') {
            text[i] = '-';
        }
    }
    return text;
}

int readNumber(string message) {
    string text = readText(message);
    return atoi(text.c_str());
}

string nowText() {
    time_t t = time(0);
    tm *now = localtime(&t);
    char buffer[20];
    strftime(buffer, 20, "%Y-%m-%d %H:%M", now);
    return buffer;
}

bool confirm(string message) {
    string answer = readText(message + " (y/n): ");
    return (answer == "y" || answer == "Y");
}

string fit(string text, int width) {
    if ((int)text.length() > width - 2) {
        text = text.substr(0, width - 4) + "..";
    }
    return text;
}

int readMin(string message, int minimum) {
    int value = readNumber(message);
    while (value < minimum) {
        cout << "Invalid! Enter a number of at least " << minimum << ".\n";
        value = readNumber(message);
    }
    return value;
}

string readDate(string message) {
    string date = "";
    bool ok = false;
    while (!ok) {
        date = readText(message);
        ok = (date.length() == 10 && date[4] == '-' && date[7] == '-');
        for (int i = 0; i < date.length(); i++) {
            if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) {
                ok = false;
            }
        }
        if (!ok) {
            cout << "Invalid date! Use the format YYYY-MM-DD (example 2026-12-05).\n";
        }
    }
    return date;
}

string readPhone(string message) {
    string number = "";
    bool ok = false;
    while (!ok) {
        number = readText(message);
        ok = (number.length() == 10);
        for (int i = 0; i < number.length(); i++) {
            if (number[i] < '0' || number[i] > '9') {
                ok = false;
            }
        }
        if (!ok) {
            cout << "Invalid number! Enter exactly 10 digits (numbers only).\n";
        }
    }
    return "+977" + number;
}

// A name may contain only letters and the spaces between them
bool isValidName(string name) {
    int letters = 0;
    for (int i = 0; i < name.length(); i++) {
        if (isalpha((unsigned char)name[i])) {
            letters++;
        } else if (name[i] != ' ' || i == 0 || i == name.length() - 1 || name[i - 1] == ' ') {
            return false;
        }
    }
    return letters >= 2;
}

string readName(string message) {
    string name = readText(message);
    while (!isValidName(name)) {
        cout << "Invalid name! Use letters only, with single spaces (example Ram Bahadur Thapa).\n";
        name = readText(message);
    }
    return name;
}

int chooseDepartment() {
    cout << "\nDepartments:\n";
    for (int i = 0; i < DEPT_COUNT; i++) {
        cout << i + 1 << ". " << DEPT_NAMES[i] << endl;
    }
    int choice = 0;
    while (choice < 1 || choice > DEPT_COUNT) {
        choice = readNumber("Select department number: ");
    }
    return choice - 1;
}

string intToText(int number) {
    char buffer[20];
    sprintf(buffer, "%d", number);
    return buffer;
}

string makeID(string prefix, int number) {
    string id = prefix + "-";
    if (number < 100) id += "0";
    if (number < 10) id += "0";
    return id + intToText(number);
}

void splitLine(string text, string parts[]) {
    int count = 0;
    string current = "";
    for (int i = 0; i < text.length(); i++) {
        if (text[i] == '|') {
            parts[count] = current;
            count++;
            current = "";
        } else {
            current += text[i];
        }
    }
    parts[count] = current;
}

// ---------- 4. FILE HELPER FUNCTIONS ----------
void appendLine(string fileName, string text) {
    ofstream file(fileName.c_str(), ios::app);
    file << text << endl;
    file.close();
}

int highestInFile(string fileName) {
    int highest = 0;
    ifstream file(fileName.c_str());
    string text;
    while (getline(file, text)) {
        if (text != "") {
            string p[15];
            splitLine(text, p);
            int number = atoi(p[0].substr(3).c_str());
            if (number > highest) {
                highest = number;
            }
        }
    }
    file.close();
    return highest;
}

int nextNumber(string type) {
    int highest = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        int number = highestInFile(deptFile(type, d));
        if (number > highest) {
            highest = number;
        }
    }
    return highest + 1;
}

bool findInFile(string fileName, string id, string &found) {
    ifstream file(fileName.c_str());
    string text;
    while (getline(file, text)) {
        string p[15];
        splitLine(text, p);
        if (p[0] == id) {
            found = text;
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

int findRecord(string type, string id, string &found) {
    for (int d = 0; d < DEPT_COUNT; d++) {
        if (findInFile(deptFile(type, d), id, found)) {
            return d;
        }
    }
    return -1;
}

bool deleteRecord(string type, string id) {
    string found;
    int dept = findRecord(type, id, found);
    if (dept == -1) {
        return false;
    }
    string fileName = deptFile(type, dept);
    ifstream in(fileName.c_str());
    ofstream out("temp.txt");
    string text;
    while (getline(in, text)) {
        string p[15];
        splitLine(text, p);
        if (p[0] != id) {
            out << text << endl;
        }
    }
    in.close();
    out.close();
    remove(fileName.c_str());
    rename("temp.txt", fileName.c_str());
    return true;
}

bool replaceRecord(string fileName, string id, string newLine) {
    ifstream in(fileName.c_str());
    ofstream out("temp.txt");
    string text;
    bool replaced = false;
    while (getline(in, text)) {
        string p[15];
        splitLine(text, p);
        if (p[0] == id) {
            out << newLine << endl;
            replaced = true;
        } else {
            out << text << endl;
        }
    }
    in.close();
    out.close();
    remove(fileName.c_str());
    rename("temp.txt", fileName.c_str());
    return replaced;
}

bool updateRecord(string type, string id, string newLine) {
    string found;
    int dept = findRecord(type, id, found);
    if (dept == -1) {
        return false;
    }
    return replaceRecord(deptFile(type, dept), id, newLine);
}

int countLines(string fileName) {
    ifstream file(fileName.c_str());
    string text;
    int count = 0;
    while (getline(file, text)) {
        if (text != "") {
            count++;
        }
    }
    file.close();
    return count;
}

// ---------- 5. CLASSES ----------
class Person {
protected:
    string id, name, phone;
public:
    string getID() { return id; }
    string getName() { return name; }
    string getPhone() { return phone; }
};

class Patient : public Person {
public:
    int age;
    string gender, disease;
    string regTime;
    string treatment;
    string doctorID;
    string status;
    string dischargeTime;
    void input(string newID) {
        id = newID;
        name = readName("Name         : ");
        age = readMin("Age          : ", 0);
        gender = readText("Gender (M/F) : ");
        phone = readPhone("Phone (10 digits): +977 ");
        disease = readText("Disease      : ");
        regTime = nowText();
        status = "Active";
        dischargeTime = "-";
    }
    void update() {
        phone = readPhone("New phone (10 digits): +977 ");
        disease = readText("New disease           : ");
    }
    string toLine() {
        return id + "|" + name + "|" + intToText(age) + "|" + gender + "|" + phone + "|" + disease
               + "|" + regTime + "|" + treatment + "|" + doctorID + "|" + status + "|" + dischargeTime;
    }
    void fromLine(string text) {
        string p[15];
        splitLine(text, p);
        id = p[0];
        name = p[1];
        age = atoi(p[2].c_str());
        gender = p[3];
        phone = p[4];
        disease = p[5];
        regTime = p[6];
        treatment = p[7];
        doctorID = p[8];
        status = p[9];
        dischargeTime = p[10];
        if (regTime == "") { regTime = "-"; }
        if (treatment == "") { treatment = "Minor"; doctorID = "NONE"; }
        if (doctorID == "") { doctorID = "NONE"; }
        if (status == "") { status = "Active"; }
        if (dischargeTime == "") { dischargeTime = "-"; }
    }
    void show() {
        cout << left << setw(8) << id << setw(20) << fit(name, 20) << setw(4) << age << setw(15) << phone
             << setw(17) << regTime << setw(11) << status << disease << endl;
    }
};

class Doctor : public Person {
    string specialization;
    int fee;
public:
    int getFee() { return fee; }
    string getSpecialization() { return specialization; }
    void input(string newID) {
        id = newID;
        name = readName("Name           : ");
        phone = readPhone("Phone (10 digits): +977 ");
        specialization = readText("Specialization : ");
        fee = readMin("Consult fee Rs : ", 0);
    }
    string toLine() {
        return id + "|" + name + "|" + phone + "|" + specialization + "|" + intToText(fee);
    }
    void fromLine(string text) {
        string p[15];
        splitLine(text, p);
        id = p[0];
        name = p[1];
        phone = p[2];
        specialization = p[3];
        fee = atoi(p[4].c_str());
    }
    void update() {
        phone = readPhone("New phone (10 digits): +977 ");
        fee = readMin("New consultation fee Rs : ", 0);
    }
    void show() {
        cout << left << setw(9) << id << setw(22) << fit(name, 22) << setw(16) << phone
             << setw(26) << fit(specialization, 26) << fee << endl;
    }
};

class Appointment {
public:
    string id, patientID, doctorID, date, appTime;
    string toLine() {
        return id + "|" + patientID + "|" + doctorID + "|" + date + "|" + appTime;
    }
    void fromLine(string text) {
        string p[15];
        splitLine(text, p);
        id = p[0];
        patientID = p[1];
        doctorID = p[2];
        date = p[3];
        appTime = p[4];
    }
    void show() {
        cout << left << setw(9) << id << setw(11) << patientID << setw(11) << doctorID
             << setw(14) << date << appTime << endl;
    }
};

class Bill {
public:
    string id, patientID, doctorID, billTime;
    int consultFee, medicine, room, total, paid;
    int balance() {
        return total - paid;
    }
    string status() {
        if (paid >= total) {
            return "Paid";
        }
        if (paid == 0) {
            return "Unpaid";
        }
        return "Partial";
    }
    string toLine() {
        return id + "|" + patientID + "|" + doctorID + "|" + intToText(consultFee) + "|"
               + intToText(medicine) + "|" + intToText(room) + "|" + intToText(total) + "|" + intToText(paid) + "|" + billTime;
    }
    void fromLine(string text) {
        string p[15];
        splitLine(text, p);
        id = p[0];
        patientID = p[1];
        doctorID = p[2];
        consultFee = atoi(p[3].c_str());
        medicine = atoi(p[4].c_str());
        room = atoi(p[5].c_str());
        total = atoi(p[6].c_str());
        paid = atoi(p[7].c_str());
        billTime = p[8];
        if (billTime == "") { billTime = "-"; }
    }
    void show() {
        cout << left << setw(9) << id << setw(9) << patientID << setw(9) << doctorID
             << setw(9) << total << setw(9) << paid << setw(9) << balance() << setw(9) << status() << billTime.substr(0, 10) << endl;
    }
};

class Medicine {
public:
    string id, name;
    int price, stock;
    string toLine() {
        return id + "|" + name + "|" + intToText(price) + "|" + intToText(stock);
    }
    void fromLine(string text) {
        string p[15];
        splitLine(text, p);
        id = p[0];
        name = p[1];
        price = atoi(p[2].c_str());
        stock = atoi(p[3].c_str());
    }
    void show() {
        cout << left << setw(9) << id << setw(26) << fit(name, 26) << setw(11) << price << stock;
        if (stock < LOW_STOCK) {
            cout << "   (LOW STOCK)";
        }
        cout << endl;
    }
};

class Sale {
public:
    string id, patientID, medID, medName;
    int qty, total, billed;
    string toLine() {
        return id + "|" + patientID + "|" + medID + "|" + medName + "|"
               + intToText(qty) + "|" + intToText(total) + "|" + intToText(billed);
    }
    void fromLine(string text) {
        string p[15];
        splitLine(text, p);
        id = p[0];
        patientID = p[1];
        medID = p[2];
        medName = p[3];
        qty = atoi(p[4].c_str());
        total = atoi(p[5].c_str());
        billed = atoi(p[6].c_str());
    }
    void show() {
        cout << left << setw(9) << id << setw(26) << fit(medName, 26) << setw(6) << qty << setw(9) << total;
        if (billed == 1) {
            cout << "Billed";
        } else {
            cout << "Not billed";
        }
        cout << endl;
    }
};

// ---------- 6. MONEY HELPER FUNCTIONS ----------
int unbilledMedicineTotal(string patientID) {
    int sum = 0;
    ifstream file(SALES_FILE.c_str());
    string text;
    while (getline(file, text)) {
        Sale s;
        s.fromLine(text);
        if (s.patientID == patientID && s.billed == 0) {
            sum = sum + s.total;
        }
    }
    file.close();
    return sum;
}

void markSalesBilled(string patientID) {
    ifstream in(SALES_FILE.c_str());
    ofstream out("temp.txt");
    string text;
    while (getline(in, text)) {
        Sale s;
        s.fromLine(text);
        if (s.patientID == patientID) {
            s.billed = 1;
        }
        out << s.toLine() << endl;
    }
    in.close();
    out.close();
    remove(SALES_FILE.c_str());
    rename("temp.txt", SALES_FILE.c_str());
}

int patientDue(string patientID) {
    int due = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        ifstream file(deptFile("bills", d).c_str());
        string text;
        while (getline(file, text)) {
            Bill b;
            b.fromLine(text);
            if (b.patientID == patientID) {
                due = due + b.balance();
            }
        }
        file.close();
    }
    return due;
}

void patientTotals(string patientID, int &billed, int &paid) {
    billed = 0;
    paid = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        ifstream file(deptFile("bills", d).c_str());
        string text;
        while (getline(file, text)) {
            Bill b;
            b.fromLine(text);
            if (b.patientID == patientID) {
                billed = billed + b.total;
                paid = paid + b.paid;
            }
        }
        file.close();
    }
}

// ---------- 7. LOGIN ----------
string readPassword() {
    string pass = "";
    char ch = getch();
    while (ch != 13) {
        if (ch == 8) {
            if (pass.length() > 0) {
                pass.erase(pass.length() - 1);
                cout << "\b \b";
            }
        } else {
            pass += ch;
            cout << "*";
        }
        ch = getch();
    }
    cout << endl;
    return pass;
}

void loadAdmin(string &user, string &pass) {
    ifstream file(ADMIN_FILE.c_str());
    if (!file.is_open()) {
        appendLine(ADMIN_FILE, "admin|admin123");
        user = "admin";
        pass = "admin123";
        return;
    }
    string text;
    getline(file, text);
    file.close();
    string p[15];
    splitLine(text, p);
    user = p[0];
    pass = p[1];
    if (user == "") {
        user = "admin";
        pass = "admin123";
    }
}

bool login() {
    string adminUser, adminPass;
    loadAdmin(adminUser, adminPass);
    for (int attempt = 1; attempt <= 3; attempt++) {
        heading("HOSPITAL MANAGEMENT SYSTEM - LOGIN");
        string user = readText("Username : ");
        cout << "Password : ";
        string pass = readPassword();
        if (user == adminUser && pass == adminPass) {
            return true;
        }
        cout << "\nWrong username or password! Attempts left: " << 3 - attempt << endl;
        pauseScreen();
    }
    return false;
}

// ---------- 8. PATIENT MODULE ----------
void doctorHeader();
void appointmentHeader();
void billHeader();

void patientHeader() {
    cout << left << setw(8) << "ID" << setw(20) << "Name" << setw(4) << "Age" << setw(15) << "Phone"
         << setw(17) << "Registered" << setw(11) << "Status" << "Disease" << endl;
    line();
}

int activePatientsOf(string doctorID) {
    int count = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        ifstream file(deptFile("patients", d).c_str());
        string text;
        while (getline(file, text)) {
            Patient p;
            p.fromLine(text);
            if (p.doctorID == doctorID && p.status == "Active") {
                count++;
            }
        }
        file.close();
    }
    return count;
}

string autoDoctor(int dept) {
    ifstream file(deptFile("doctors", dept).c_str());
    string text, best = "";
    int bestCount = 0;
    while (getline(file, text)) {
        Doctor d;
        d.fromLine(text);
        int c = activePatientsOf(d.getID());
        if (best == "" || c < bestCount) {
            best = d.getID();
            bestCount = c;
        }
    }
    file.close();
    return best;
}

int requireActivePatient(string id, Patient &p) {
    string found;
    int dept = findRecord("patients", id, found);
    if (dept == -1) {
        cout << "\nPatient not found!\n";
        return -1;
    }
    p.fromLine(found);
    if (p.status != "Active") {
        cout << "\nThis patient was already discharged on " << p.dischargeTime << ".\n";
        cout << "Register the patient again for a new visit.\n";
        return -1;
    }
    return dept;
}

void addPatient() {
    heading("ADD NEW PATIENT");
    int dept = chooseDepartment();
    cout << "\nTreatment type:\n";
    cout << "1. With Doctor\n";
    cout << "2. Without Doctor (minor treatment, such as first aid or dressing)\n";
    int type = 0;
    while (type < 1 || type > 2) {
        type = readNumber("Select treatment type: ");
    }
    string doctorID = "NONE";
    string doctorName = "";
    if (type == 1) {
        if (countLines(deptFile("doctors", dept)) == 0) {
            cout << "\nNo doctor is registered in this department yet.\n";
            cout << "Add a doctor first, or register the patient without doctor.\n";
            pauseScreen();
            return;
        }
        cout << "\nDoctors of the " << DEPT_NAMES[dept] << " department:\n";
        doctorHeader();
        ifstream file(deptFile("doctors", dept).c_str());
        string text;
        while (getline(file, text)) {
            Doctor doc;
            doc.fromLine(text);
            doc.show();
        }
        file.close();
        string found;
        bool ok = false;
        while (!ok) {
            doctorID = readText("Doctor ID (0 = assign automatically, X = cancel): ");
            if (doctorID == "x" || doctorID == "X") {
                cout << "Registration cancelled.\n";
                pauseScreen();
                return;
            }
            if (doctorID == "0") {
                doctorID = autoDoctor(dept);
                ok = true;
            } else if (findInFile(deptFile("doctors", dept), doctorID, found)) {
                ok = true;
            } else {
                cout << "Doctor not found in this department! Try again.\n";
            }
        }
        findInFile(deptFile("doctors", dept), doctorID, found);
        Doctor chosen;
        chosen.fromLine(found);
        doctorName = chosen.getName();
    }
    Patient p;
    cout << endl;
    p.input(makeID("PT", nextNumber("patients")));
    if (type == 1) {
        p.treatment = "Doctor";
        p.doctorID = doctorID;
    } else {
        p.treatment = "Minor";
        p.doctorID = "NONE";
    }
    string fileName = deptFile("patients", dept);
    appendLine(fileName, p.toLine());
    cout << "\nPatient registered! Patient ID = " << p.getID() << endl;
    cout << "Registered on : " << p.regTime << "  (recorded automatically)" << endl;
    if (type == 1) {
        cout << "Treated by    : " << doctorName << " (" << p.doctorID << ")" << endl;
    } else {
        cout << "Treated by    : Without doctor (minor treatment)" << endl;
    }
    cout << "Saved in file : " << fileName << endl;
    pauseScreen();
}

void showPatients(string title, string filter) {
    heading(title);
    int count = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        ifstream file(deptFile("patients", d).c_str());
        string text;
        bool first = true;
        while (getline(file, text)) {
            Patient p;
            p.fromLine(text);
            if (filter == "" || p.status == filter) {
                if (first) {
                    cout << "\n[ " << DEPT_NAMES[d] << " Department ]\n";
                    patientHeader();
                    first = false;
                }
                p.show();
                count++;
            }
        }
        file.close();
    }
    if (count == 0) {
        cout << "No patient records found.\n";
    }
    pauseScreen();
}

void searchPatient() {
    heading("SEARCH PATIENT");
    string key = readText("Enter Patient ID or name: ");
    int found = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        ifstream file(deptFile("patients", d).c_str());
        string text;
        bool first = true;
        while (getline(file, text)) {
            Patient p;
            p.fromLine(text);
            if (p.getID() == key || p.getName().find(key) != string::npos) {
                if (first) {
                    cout << "\n[ " << DEPT_NAMES[d] << " Department ]\n";
                    patientHeader();
                    first = false;
                }
                p.show();
                found++;
            }
        }
        file.close();
    }
    if (found == 0) {
        cout << "No matching patient found.\n";
    }
    pauseScreen();
}

void dischargePatient() {
    heading("DISCHARGE PATIENT");
    string id = readText("Enter Patient ID: ");
    Patient p;
    if (requireActivePatient(id, p) == -1) {
        pauseScreen();
        return;
    }
    int due = patientDue(id) + unbilledMedicineTotal(id);
    if (due > 0) {
        cout << "\nCannot discharge! Amount pending: Rs " << due << endl;
        cout << "Generate the bill and clear all dues first.\n";
        pauseScreen();
        return;
    }
    if (!confirm("Discharge " + p.getName() + "?")) {
        cout << "Discharge cancelled.\n";
        pauseScreen();
        return;
    }
    p.status = "Discharged";
    p.dischargeTime = nowText();
    updateRecord("patients", id, p.toLine());
    int billed = 0, paid = 0;
    patientTotals(id, billed, paid);
    cout << "\nPatient discharged.\n";
    cout << "Registered on : " << p.regTime << endl;
    cout << "Discharged on : " << p.dischargeTime << endl;
    cout << "Total billed  : Rs " << billed << "   Paid: Rs " << paid << endl;
    cout << "The history stays available under Patient History.\n";
    pauseScreen();
}

void updatePatient() {
    heading("UPDATE PATIENT");
    string id = readText("Enter Patient ID: ");
    string found;
    if (findRecord("patients", id, found) == -1) {
        cout << "Patient not found!\n";
        pauseScreen();
        return;
    }
    Patient p;
    p.fromLine(found);
    cout << "\nCurrent record:\n";
    patientHeader();
    p.show();
    cout << "\nEnter the new details:\n";
    p.update();
    updateRecord("patients", id, p.toLine());
    cout << "\nPatient record updated.\n";
    pauseScreen();
}

void patientHistory() {
    heading("PATIENT HISTORY");
    string id = readText("Enter Patient ID: ");
    string found;
    int dept = findRecord("patients", id, found);
    if (dept == -1) {
        cout << "Patient not found!\n";
        pauseScreen();
        return;
    }
    Patient p;
    p.fromLine(found);
    cout << endl;
    line();
    cout << "Patient ID     : " << p.getID() << endl;
    cout << "Name           : " << p.getName() << endl;
    cout << "Age / Gender   : " << p.age << " / " << p.gender << endl;
    cout << "Phone          : " << p.getPhone() << endl;
    cout << "Department     : " << DEPT_NAMES[dept] << endl;
    cout << "Disease        : " << p.disease << endl;
    cout << "Registered on  : " << p.regTime << endl;
    if (p.treatment == "Doctor") {
        string docText;
        string docName = "";
        if (findRecord("doctors", p.doctorID, docText) != -1) {
            Doctor doc;
            doc.fromLine(docText);
            docName = doc.getName();
        }
        cout << "Treated by     : " << docName << " (" << p.doctorID << ")" << endl;
    } else {
        cout << "Treated by     : Without doctor (minor treatment)" << endl;
    }
    if (p.status == "Discharged") {
        cout << "Status         : Discharged on " << p.dischargeTime << endl;
    } else {
        cout << "Status         : Active (under treatment)" << endl;
    }
    line();
    cout << "APPOINTMENTS\n";
    int count = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        ifstream file(deptFile("appointments", d).c_str());
        string text;
        while (getline(file, text)) {
            Appointment a;
            a.fromLine(text);
            if (a.patientID == id) {
                if (count == 0) {
                    appointmentHeader();
                }
                a.show();
                count++;
            }
        }
        file.close();
    }
    if (count == 0) {
        cout << "No appointments.\n";
    }
    cout << "\nBILLS\n";
    count = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        ifstream file(deptFile("bills", d).c_str());
        string text;
        while (getline(file, text)) {
            Bill b;
            b.fromLine(text);
            if (b.patientID == id) {
                if (count == 0) {
                    billHeader();
                }
                b.show();
                count++;
            }
        }
        file.close();
    }
    if (count == 0) {
        cout << "No bills.\n";
    }
    cout << "\nMEDICINES GIVEN\n";
    count = 0;
    ifstream sfile(SALES_FILE.c_str());
    string stext;
    while (getline(sfile, stext)) {
        Sale s;
        s.fromLine(stext);
        if (s.patientID == id) {
            if (count == 0) {
                cout << left << setw(9) << "Sale" << setw(26) << "Medicine" << setw(6) << "Qty" << setw(9) << "Amount" << "Status" << endl;
                line();
            }
            s.show();
            count++;
        }
    }
    sfile.close();
    if (count == 0) {
        cout << "No medicines given.\n";
    }
    int billed = 0, paid = 0;
    patientTotals(id, billed, paid);
    cout << "\nTotal billed: Rs " << billed << "   Paid: Rs " << paid << "   Due: Rs " << billed - paid << endl;
    cout << "Medicines not yet billed: Rs " << unbilledMedicineTotal(id) << endl;
    pauseScreen();
}

void patientMenu() {
    int choice;
    do {
        heading("PATIENT MANAGEMENT");
        cout << "1. Add New Patient\n";
        cout << "2. View Active Patients\n";
        cout << "3. View Discharged Patients (History)\n";
        cout << "4. Search Patient\n";
        cout << "5. Patient History (Full Record)\n";
        cout << "6. Update Patient\n";
        cout << "7. Discharge Patient\n";
        cout << "0. Back to Main Menu\n";
        line();
        choice = readNumber("Enter your choice: ");
        switch (choice) {
            case 1: addPatient(); break;
            case 2: showPatients("ACTIVE PATIENTS", "Active"); break;
            case 3: showPatients("DISCHARGED PATIENTS (HISTORY)", "Discharged"); break;
            case 4: searchPatient(); break;
            case 5: patientHistory(); break;
            case 6: updatePatient(); break;
            case 7: dischargePatient(); break;
            case 0: break;
            default: cout << "Invalid choice!\n"; pauseScreen();
        }
    } while (choice != 0);
}

// ---------- 9. DOCTOR MODULE ----------
void doctorHeader() {
    cout << left << setw(9) << "ID" << setw(22) << "Name" << setw(16) << "Phone"
         << setw(26) << "Specialization" << "Fee (Rs)" << endl;
    line();
}

void addDoctor() {
    heading("ADD NEW DOCTOR");
    int dept = chooseDepartment();
    Doctor d;
    d.input(makeID("DR", nextNumber("doctors")));
    string fileName = deptFile("doctors", dept);
    appendLine(fileName, d.toLine());
    cout << "\nDoctor saved! Doctor ID = " << d.getID() << endl;
    cout << "Saved in file: " << fileName << endl;
    pauseScreen();
}

void viewDoctors() {
    heading("ALL DOCTORS");
    int count = 0;
    for (int dept = 0; dept < DEPT_COUNT; dept++) {
        ifstream file(deptFile("doctors", dept).c_str());
        string text;
        bool first = true;
        while (getline(file, text)) {
            if (first) {
                cout << "\n[ " << DEPT_NAMES[dept] << " Department ]\n";
                doctorHeader();
                first = false;
            }
            Doctor d;
            d.fromLine(text);
            d.show();
            count++;
        }
        file.close();
    }
    if (count == 0) {
        cout << "No doctor records found.\n";
    }
    pauseScreen();
}

void searchDoctor() {
    heading("SEARCH DOCTOR");
    string key = readText("Enter Doctor ID, name or specialization: ");
    int found = 0;
    for (int dept = 0; dept < DEPT_COUNT; dept++) {
        ifstream file(deptFile("doctors", dept).c_str());
        string text;
        bool first = true;
        while (getline(file, text)) {
            Doctor d;
            d.fromLine(text);
            if (d.getID() == key || d.getName().find(key) != string::npos || d.getSpecialization().find(key) != string::npos) {
                if (first) {
                    cout << "\n[ " << DEPT_NAMES[dept] << " Department ]\n";
                    doctorHeader();
                    first = false;
                }
                d.show();
                found++;
            }
        }
        file.close();
    }
    if (found == 0) {
        cout << "No matching doctor found.\n";
    }
    pauseScreen();
}

void updateDoctor() {
    heading("UPDATE DOCTOR");
    string id = readText("Enter Doctor ID: ");
    string found;
    if (findRecord("doctors", id, found) == -1) {
        cout << "Doctor not found!\n";
        pauseScreen();
        return;
    }
    Doctor d;
    d.fromLine(found);
    cout << "\nCurrent record:\n";
    doctorHeader();
    d.show();
    cout << "\nEnter the new details:\n";
    d.update();
    updateRecord("doctors", id, d.toLine());
    cout << "\nDoctor record updated.\n";
    pauseScreen();
}

void removeDoctor() {
    heading("REMOVE DOCTOR");
    string id = readText("Enter Doctor ID: ");
    string found;
    if (findRecord("doctors", id, found) == -1) {
        cout << "Doctor not found!\n";
        pauseScreen();
        return;
    }
    int active = activePatientsOf(id);
    if (active > 0) {
        cout << "\nCannot remove! This doctor has " << active << " active patient(s).\n";
        cout << "Discharge the patients first.\n";
        pauseScreen();
        return;
    }
    Doctor d;
    d.fromLine(found);
    if (!confirm("Remove " + d.getName() + "?")) {
        cout << "Removal cancelled.\n";
        pauseScreen();
        return;
    }
    deleteRecord("doctors", id);
    cout << "Doctor record removed.\n";
    pauseScreen();
}

void doctorMenu() {
    int choice;
    do {
        heading("DOCTOR MANAGEMENT");
        cout << "1. Add New Doctor\n";
        cout << "2. View All Doctors\n";
        cout << "3. Search Doctor\n";
        cout << "4. Update Doctor\n";
        cout << "5. Remove Doctor\n";
        cout << "0. Back to Main Menu\n";
        line();
        choice = readNumber("Enter your choice: ");
        switch (choice) {
            case 1: addDoctor(); break;
            case 2: viewDoctors(); break;
            case 3: searchDoctor(); break;
            case 4: updateDoctor(); break;
            case 5: removeDoctor(); break;
            case 0: break;
            default: cout << "Invalid choice!\n"; pauseScreen();
        }
    } while (choice != 0);
}

// ---------- 10. APPOINTMENT MODULE ----------
bool isDoctorBusy(string doctorID, int dept, string date, string appTime) {
    ifstream file(deptFile("appointments", dept).c_str());
    string text;
    while (getline(file, text)) {
        Appointment a;
        a.fromLine(text);
        if (a.doctorID == doctorID && a.date == date && a.appTime == appTime) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void bookAppointment() {
    heading("BOOK APPOINTMENT");
    Appointment a;
    Patient pt;
    string found;
    a.patientID = readText("Patient ID : ");
    if (requireActivePatient(a.patientID, pt) == -1) {
        pauseScreen();
        return;
    }
    a.doctorID = readText("Doctor ID  : ");
    int dept = findRecord("doctors", a.doctorID, found);
    if (dept == -1) {
        cout << "\nDoctor not found!\n";
        pauseScreen();
        return;
    }
    a.date = readDate("Date (YYYY-MM-DD)  : ");
    a.appTime = readText("Time (e.g. 10:30 AM): ");
    if (isDoctorBusy(a.doctorID, dept, a.date, a.appTime)) {
        cout << "\nThis doctor already has an appointment at that date and time!\n";
        pauseScreen();
        return;
    }
    a.id = makeID("AP", nextNumber("appointments"));
    string fileName = deptFile("appointments", dept);
    appendLine(fileName, a.toLine());
    cout << "\nAppointment booked! Appointment ID = " << a.id << endl;
    cout << "Saved in file: " << fileName << endl;
    pauseScreen();
}

void appointmentHeader() {
    cout << left << setw(9) << "ID" << setw(11) << "Patient" << setw(11) << "Doctor"
         << setw(14) << "Date" << "Time" << endl;
    line();
}

void viewAppointments() {
    heading("ALL APPOINTMENTS");
    int count = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        ifstream file(deptFile("appointments", d).c_str());
        string text;
        bool first = true;
        while (getline(file, text)) {
            if (first) {
                cout << "\n[ " << DEPT_NAMES[d] << " Department ]\n";
                appointmentHeader();
                first = false;
            }
            Appointment a;
            a.fromLine(text);
            a.show();
            count++;
        }
        file.close();
    }
    if (count == 0) {
        cout << "No appointments found.\n";
    }
    pauseScreen();
}

void cancelAppointment() {
    heading("CANCEL APPOINTMENT");
    string id = readText("Enter Appointment ID: ");
    string found;
    if (findRecord("appointments", id, found) == -1) {
        cout << "Appointment not found!\n";
        pauseScreen();
        return;
    }
    if (!confirm("Cancel appointment " + id + "?")) {
        cout << "Cancellation stopped.\n";
        pauseScreen();
        return;
    }
    deleteRecord("appointments", id);
    cout << "Appointment cancelled.\n";
    pauseScreen();
}

void appointmentMenu() {
    int choice;
    do {
        heading("APPOINTMENT MANAGEMENT");
        cout << "1. Book Appointment\n";
        cout << "2. View All Appointments\n";
        cout << "3. Cancel Appointment\n";
        cout << "0. Back to Main Menu\n";
        line();
        choice = readNumber("Enter your choice: ");
        switch (choice) {
            case 1: bookAppointment(); break;
            case 2: viewAppointments(); break;
            case 3: cancelAppointment(); break;
            case 0: break;
            default: cout << "Invalid choice!\n"; pauseScreen();
        }
    } while (choice != 0);
}

// ---------- 11. BILLING MODULE ----------
void generateBill() {
    heading("GENERATE BILL");
    Bill b;
    Patient p;
    b.patientID = readText("Patient ID : ");
    int dept = requireActivePatient(b.patientID, p);
    if (dept == -1) {
        pauseScreen();
        return;
    }
    string treatedBy = "Without doctor (minor treatment)";
    string feeLabel = "Treatment charge  ";
    if (p.treatment == "Doctor") {
        string found;
        b.doctorID = p.doctorID;
        if (findRecord("doctors", b.doctorID, found) == -1) {
            cout << "\nThe doctor assigned to this patient no longer exists!\n";
            pauseScreen();
            return;
        }
        Doctor d;
        d.fromLine(found);
        b.consultFee = d.getFee();
        treatedBy = d.getName() + " (" + b.doctorID + ")";
        feeLabel = "Consultation fee ";
        cout << "Treated by         : " << treatedBy << endl;
        cout << "Consultation fee   : Rs " << b.consultFee << endl;
    } else {
        b.doctorID = "NONE";
        cout << "Treatment          : Without doctor (minor treatment)\n";
        b.consultFee = readMin("Treatment charge (Rs): ", 0);
    }
    b.medicine = unbilledMedicineTotal(b.patientID);
    cout << "Medicine cost from pharmacy : Rs " << b.medicine << endl;
    b.room = readMin("Room charge (Rs)  : ", 0);
    b.total = b.consultFee + b.medicine + b.room;
    cout << "Total bill amount           : Rs " << b.total << endl;
    b.paid = readMin("Amount paid now (Rs, 0 if none): ", 0);
    while (b.paid > b.total) {
        cout << "Paid amount cannot be more than the total!\n";
        b.paid = readMin("Amount paid now (Rs, 0 if none): ", 0);
    }
    b.id = makeID("BL", nextNumber("bills"));
    b.billTime = nowText();
    string fileName = deptFile("bills", dept);
    appendLine(fileName, b.toLine());
    markSalesBilled(b.patientID);
    cout << endl;
    line();
    cout << "            HOSPITAL BILL RECEIPT" << endl;
    line();
    cout << "Bill ID          : " << b.id << endl;
    cout << "Date and time    : " << b.billTime << endl;
    cout << "Department       : " << DEPT_NAMES[dept] << endl;
    cout << "Patient          : " << p.getName() << " (" << b.patientID << ")" << endl;
    cout << "Treated by       : " << treatedBy << endl;
    cout << feeLabel << ": Rs " << b.consultFee << endl;
    cout << "Medicine cost    : Rs " << b.medicine << endl;
    cout << "Room charge      : Rs " << b.room << endl;
    line();
    cout << "TOTAL AMOUNT     : Rs " << b.total << endl;
    cout << "Amount paid      : Rs " << b.paid << endl;
    cout << "Balance due      : Rs " << b.balance() << endl;
    cout << "Status           : " << b.status() << endl;
    line();
    cout << "Saved in file: " << fileName << endl;
    pauseScreen();
}

void billHeader() {
    cout << left << setw(9) << "ID" << setw(9) << "Patient" << setw(9) << "Doctor"
         << setw(9) << "Total" << setw(9) << "Paid" << setw(9) << "Due" << setw(9) << "Status" << "Date" << endl;
    line();
}

void viewBills() {
    heading("ALL BILLS");
    int count = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        ifstream file(deptFile("bills", d).c_str());
        string text;
        bool first = true;
        while (getline(file, text)) {
            if (first) {
                cout << "\n[ " << DEPT_NAMES[d] << " Department ]\n";
                billHeader();
                first = false;
            }
            Bill b;
            b.fromLine(text);
            b.show();
            count++;
        }
        file.close();
    }
    if (count == 0) {
        cout << "No bills found.\n";
    }
    pauseScreen();
}

void payBill() {
    heading("PAY BILL");
    string id = readText("Enter Bill ID: ");
    string found;
    if (findRecord("bills", id, found) == -1) {
        cout << "Bill not found!\n";
        pauseScreen();
        return;
    }
    Bill b;
    b.fromLine(found);
    cout << endl;
    billHeader();
    b.show();
    if (b.balance() <= 0) {
        cout << "\nThis bill is already fully paid.\n";
        pauseScreen();
        return;
    }
    cout << "\nBalance due: Rs " << b.balance() << endl;
    int amount = readMin("Amount paying now (Rs): ", 1);
    while (amount > b.balance()) {
        cout << "Amount is more than the balance due!\n";
        amount = readMin("Amount paying now (Rs): ", 1);
    }
    b.paid = b.paid + amount;
    updateRecord("bills", id, b.toLine());
    cout << "\nPayment received. Status: " << b.status() << ", balance due: Rs " << b.balance() << endl;
    pauseScreen();
}

void pendingBills() {
    heading("PENDING BILLS");
    billHeader();
    int count = 0;
    int totalDue = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        ifstream file(deptFile("bills", d).c_str());
        string text;
        while (getline(file, text)) {
            Bill b;
            b.fromLine(text);
            if (b.balance() > 0) {
                b.show();
                count++;
                totalDue = totalDue + b.balance();
            }
        }
        file.close();
    }
    if (count == 0) {
        cout << "No pending bills. Everything is cleared!\n";
    } else {
        cout << "\nTotal amount to collect: Rs " << totalDue << endl;
    }
    pauseScreen();
}

void checkPatientBills() {
    heading("CHECK PATIENT BILLS");
    string id = readText("Enter Patient ID: ");
    int count = 0;
    int due = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        ifstream file(deptFile("bills", d).c_str());
        string text;
        while (getline(file, text)) {
            Bill b;
            b.fromLine(text);
            if (b.patientID == id) {
                if (count == 0) {
                    billHeader();
                }
                b.show();
                count++;
                due = due + b.balance();
            }
        }
        file.close();
    }
    int unbilled = unbilledMedicineTotal(id);
    if (count == 0 && unbilled == 0) {
        cout << "No bills or medicines found for this patient.\n";
    } else if (due == 0 && unbilled == 0) {
        cout << "\nRESULT: All bills are CLEARED.\n";
    } else {
        cout << "\nDue on bills               : Rs " << due << endl;
        cout << "Medicines not yet billed   : Rs " << unbilled << endl;
        cout << "RESULT: Bills are NOT cleared.\n";
    }
    pauseScreen();
}

void billingMenu() {
    int choice;
    do {
        heading("BILLING");
        cout << "1. Generate Bill\n";
        cout << "2. View All Bills\n";
        cout << "3. Pay Bill\n";
        cout << "4. Pending Bills\n";
        cout << "5. Check a Patient's Bills\n";
        cout << "0. Back to Main Menu\n";
        line();
        choice = readNumber("Enter your choice: ");
        switch (choice) {
            case 1: generateBill(); break;
            case 2: viewBills(); break;
            case 3: payBill(); break;
            case 4: pendingBills(); break;
            case 5: checkPatientBills(); break;
            case 0: break;
            default: cout << "Invalid choice!\n"; pauseScreen();
        }
    } while (choice != 0);
}

// ---------- 12. PHARMACY MODULE ----------
void loadDefaultMedicines() {
    ifstream test(MEDICINE_FILE.c_str());
    if (test.is_open()) {
        test.close();
        return;
    }
    appendLine(MEDICINE_FILE, "MD-001|Paracetamol 500mg|3|300");
    appendLine(MEDICINE_FILE, "MD-002|Ibuprofen 400mg|6|200");
    appendLine(MEDICINE_FILE, "MD-003|Cetirizine 10mg|5|200");
    appendLine(MEDICINE_FILE, "MD-004|Amoxicillin 500mg|15|150");
    appendLine(MEDICINE_FILE, "MD-005|Azithromycin 500mg|40|100");
    appendLine(MEDICINE_FILE, "MD-006|Omeprazole 20mg|8|150");
    appendLine(MEDICINE_FILE, "MD-007|ORS Sachet|25|100");
    appendLine(MEDICINE_FILE, "MD-008|Cough Syrup 100ml|120|50");
    appendLine(MEDICINE_FILE, "MD-009|Vitamin C 500mg|4|250");
    appendLine(MEDICINE_FILE, "MD-010|Antiseptic Cream|90|40");
}

void medicineHeader() {
    cout << left << setw(9) << "ID" << setw(26) << "Medicine" << setw(11) << "Price (Rs)" << "Stock" << endl;
    line();
}

void viewMedicines() {
    heading("MEDICINE LIST");
    medicineHeader();
    ifstream file(MEDICINE_FILE.c_str());
    string text;
    while (getline(file, text)) {
        Medicine m;
        m.fromLine(text);
        m.show();
    }
    file.close();
    pauseScreen();
}

void addMedicine() {
    heading("ADD NEW MEDICINE");
    Medicine m;
    m.id = makeID("MD", highestInFile(MEDICINE_FILE) + 1);
    m.name = readText("Medicine name       : ");
    m.price = readMin("Price per unit (Rs) : ", 1);
    m.stock = readMin("Stock quantity      : ", 0);
    appendLine(MEDICINE_FILE, m.toLine());
    cout << "\nMedicine saved! Medicine ID = " << m.id << endl;
    pauseScreen();
}

void searchMedicine() {
    heading("SEARCH MEDICINE");
    string key = readText("Enter Medicine ID or name: ");
    medicineHeader();
    ifstream file(MEDICINE_FILE.c_str());
    string text;
    int found = 0;
    while (getline(file, text)) {
        Medicine m;
        m.fromLine(text);
        if (m.id == key || m.name.find(key) != string::npos) {
            m.show();
            found++;
        }
    }
    file.close();
    if (found == 0) {
        cout << "No matching medicine found.\n";
    }
    pauseScreen();
}

void restockMedicine() {
    heading("RESTOCK MEDICINE");
    string id = readText("Medicine ID : ");
    string found;
    if (!findInFile(MEDICINE_FILE, id, found)) {
        cout << "\nMedicine not found!\n";
        pauseScreen();
        return;
    }
    Medicine m;
    m.fromLine(found);
    cout << "Medicine    : " << m.name << " (current stock " << m.stock << ")\n";
    int qty = readMin("Units to add : ", 1);
    m.stock = m.stock + qty;
    replaceRecord(MEDICINE_FILE, m.id, m.toLine());
    cout << "\nStock updated. New stock = " << m.stock << endl;
    pauseScreen();
}

void dispenseMedicine() {
    heading("DISPENSE MEDICINE TO PATIENT");
    string found;
    Patient pt;
    string patientID = readText("Patient ID  : ");
    if (requireActivePatient(patientID, pt) == -1) {
        pauseScreen();
        return;
    }
    string medID = readText("Medicine ID : ");
    if (!findInFile(MEDICINE_FILE, medID, found)) {
        cout << "\nMedicine not found!\n";
        pauseScreen();
        return;
    }
    Medicine m;
    m.fromLine(found);
    cout << "Medicine    : " << m.name << " (Rs " << m.price << " each, stock " << m.stock << ")\n";
    int qty = readMin("Quantity    : ", 1);
    if (qty > m.stock) {
        cout << "\nNot enough stock! Only " << m.stock << " available.\n";
        pauseScreen();
        return;
    }
    Sale s;
    s.id = makeID("SL", highestInFile(SALES_FILE) + 1);
    s.patientID = patientID;
    s.medID = m.id;
    s.medName = m.name;
    s.qty = qty;
    s.total = m.price * qty;
    s.billed = 0;
    appendLine(SALES_FILE, s.toLine());
    m.stock = m.stock - qty;
    replaceRecord(MEDICINE_FILE, m.id, m.toLine());
    cout << "\nMedicine given. Sale ID = " << s.id << ", amount Rs " << s.total << endl;
    cout << "It will be added to the patient's next bill.\n";
    pauseScreen();
}

void patientMedicines() {
    heading("PATIENT MEDICINE HISTORY");
    string id = readText("Enter Patient ID: ");
    ifstream file(SALES_FILE.c_str());
    string text;
    int count = 0;
    while (getline(file, text)) {
        Sale s;
        s.fromLine(text);
        if (s.patientID == id) {
            if (count == 0) {
                cout << left << setw(9) << "Sale" << setw(26) << "Medicine" << setw(6) << "Qty" << setw(9) << "Amount" << "Status" << endl;
                line();
            }
            s.show();
            count++;
        }
    }
    file.close();
    if (count == 0) {
        cout << "No medicines found for this patient.\n";
    } else {
        cout << "\nNot yet billed: Rs " << unbilledMedicineTotal(id) << endl;
    }
    pauseScreen();
}

void counterSale() {
    heading("COUNTER SALE (WALK-IN CUSTOMER)");
    string customer = readText("Customer name (Enter for Walk-in): ");
    while (customer != "" && !isValidName(customer)) {
        cout << "Invalid name! Use letters only, with single spaces.\n";
        customer = readText("Customer name (Enter for Walk-in): ");
    }
    if (customer == "") {
        customer = "Walk-in";
    }
    string names[20];
    int qtys[20];
    int amounts[20];
    int n = 0, total = 0;
    bool more = true;
    while (more && n < 20) {
        string found;
        string medID = readText("Medicine ID : ");
        if (!findInFile(MEDICINE_FILE, medID, found)) {
            cout << "Medicine not found!\n";
        } else {
            Medicine m;
            m.fromLine(found);
            cout << "Medicine    : " << m.name << " (Rs " << m.price << " each, stock " << m.stock << ")\n";
            int qty = readMin("Quantity    : ", 1);
            if (qty > m.stock) {
                cout << "Not enough stock! Only " << m.stock << " available.\n";
            } else {
                m.stock = m.stock - qty;
                replaceRecord(MEDICINE_FILE, m.id, m.toLine());
                names[n] = m.name;
                qtys[n] = qty;
                amounts[n] = m.price * qty;
                total = total + amounts[n];
                n++;
                cout << "Added: " << m.name << " x " << qty << " = Rs " << m.price * qty << endl;
            }
        }
        more = confirm("Add another medicine?");
    }
    if (n == 0) {
        cout << "\nNo medicine was sold.\n";
        pauseScreen();
        return;
    }
    string items = "";
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            items = items + "; ";
        }
        items = items + names[i] + " x" + intToText(qtys[i]);
    }
    string id = makeID("CS", highestInFile(COUNTER_FILE) + 1);
    string when = nowText();
    appendLine(COUNTER_FILE, id + "|" + when + "|" + customer + "|" + items + "|" + intToText(total));
    cout << endl;
    line();
    cout << "          PHARMACY COUNTER BILL" << endl;
    line();
    cout << "Bill ID       : " << id << endl;
    cout << "Date and time : " << when << endl;
    cout << "Customer      : " << customer << endl;
    line();
    cout << left << setw(26) << "Medicine" << setw(6) << "Qty" << "Amount" << endl;
    for (int i = 0; i < n; i++) {
        cout << left << setw(26) << fit(names[i], 26) << setw(6) << qtys[i] << amounts[i] << endl;
    }
    line();
    cout << "TOTAL (PAID IN FULL) : Rs " << total << endl;
    line();
    pauseScreen();
}

void viewCounterSales() {
    heading("COUNTER SALES (WALK-IN CUSTOMERS)");
    cout << left << setw(8) << "Bill" << setw(18) << "Date and time" << setw(16) << "Customer" << setw(9) << "Total" << "Items" << endl;
    line();
    ifstream file(COUNTER_FILE.c_str());
    string text;
    int count = 0, sum = 0;
    while (getline(file, text)) {
        string p[15];
        splitLine(text, p);
        cout << left << setw(8) << p[0] << setw(18) << p[1] << setw(16) << fit(p[2], 16) << setw(9) << p[4] << p[3] << endl;
        sum = sum + atoi(p[4].c_str());
        count++;
    }
    file.close();
    if (count == 0) {
        cout << "No counter sales yet.\n";
    } else {
        cout << "\nTotal of " << count << " counter sale(s): Rs " << sum << endl;
    }
    pauseScreen();
}

void pharmacyMenu() {
    int choice;
    do {
        heading("PHARMACY");
        cout << "1. View Medicines\n";
        cout << "2. Add New Medicine\n";
        cout << "3. Search Medicine\n";
        cout << "4. Restock Medicine\n";
        cout << "5. Dispense Medicine to Patient\n";
        cout << "6. Patient Medicine History\n";
        cout << "7. Counter Sale (Walk-in Customer)\n";
        cout << "8. View Counter Sales\n";
        cout << "0. Back to Main Menu\n";
        line();
        choice = readNumber("Enter your choice: ");
        switch (choice) {
            case 1: viewMedicines(); break;
            case 2: addMedicine(); break;
            case 3: searchMedicine(); break;
            case 4: restockMedicine(); break;
            case 5: dispenseMedicine(); break;
            case 6: patientMedicines(); break;
            case 7: counterSale(); break;
            case 8: viewCounterSales(); break;
            case 0: break;
            default: cout << "Invalid choice!\n"; pauseScreen();
        }
    } while (choice != 0);
}

// ---------- 13. REPORTS ----------
void showReports() {
    heading("HOSPITAL REPORTS");
    cout << left << setw(14) << "Department" << setw(10) << "Patients" << setw(10) << "Doctors" << setw(14) << "Appointments" << "Bills" << endl;
    line();
    int totalPatients = 0, totalDoctors = 0, totalAppointments = 0, totalBills = 0;
    int active = 0, discharged = 0, minor = 0;
    int billed = 0, collected = 0;
    for (int d = 0; d < DEPT_COUNT; d++) {
        int pat = countLines(deptFile("patients", d));
        int doc = countLines(deptFile("doctors", d));
        int app = countLines(deptFile("appointments", d));
        int bil = countLines(deptFile("bills", d));
        cout << left << setw(14) << DEPT_NAMES[d] << setw(10) << pat << setw(10) << doc << setw(14) << app << bil << endl;
        totalPatients = totalPatients + pat;
        totalDoctors = totalDoctors + doc;
        totalAppointments = totalAppointments + app;
        totalBills = totalBills + bil;
        ifstream pfile(deptFile("patients", d).c_str());
        string ptext;
        while (getline(pfile, ptext)) {
            Patient p;
            p.fromLine(ptext);
            if (p.status == "Active") {
                active++;
            } else {
                discharged++;
            }
            if (p.treatment == "Minor") {
                minor++;
            }
        }
        pfile.close();
        ifstream file(deptFile("bills", d).c_str());
        string text;
        while (getline(file, text)) {
            Bill b;
            b.fromLine(text);
            billed = billed + b.total;
            collected = collected + b.paid;
        }
        file.close();
    }
    line();
    cout << left << setw(14) << "TOTAL" << setw(10) << totalPatients << setw(10) << totalDoctors << setw(14) << totalAppointments << totalBills << endl;
    cout << "\nActive patients        : " << active << "   Discharged: " << discharged << endl;
    cout << "Treated without doctor : " << minor << endl;
    cout << "\nTotal billed           : Rs " << billed << endl;
    cout << "Money collected        : Rs " << collected << endl;
    cout << "Pending to collect     : Rs " << billed - collected << endl;
    int counterCount = 0, counterSum = 0;
    ifstream cfile(COUNTER_FILE.c_str());
    string ctext;
    while (getline(cfile, ctext)) {
        string cp[15];
        splitLine(ctext, cp);
        counterSum = counterSum + atoi(cp[4].c_str());
        counterCount++;
    }
    cfile.close();
    cout << "Counter sales          : " << counterCount << " sale(s), Rs " << counterSum << endl;
    int medicines = countLines(MEDICINE_FILE);
    int lowStock = 0;
    ifstream mfile(MEDICINE_FILE.c_str());
    string line2;
    while (getline(mfile, line2)) {
        Medicine m;
        m.fromLine(line2);
        if (m.stock < LOW_STOCK) {
            lowStock++;
        }
    }
    mfile.close();
    cout << "\nMedicines in pharmacy : " << medicines << "  (low stock: " << lowStock << ")" << endl;
    pauseScreen();
}

// ---------- 14. MAIN FUNCTION ----------
int main() {
    if (!login()) {
        cout << "\nToo many wrong attempts. Program closed.\n";
        return 0;
    }
    loadDefaultMedicines();
    int choice;
    do {
        heading("HOSPITAL MANAGEMENT SYSTEM - MAIN MENU");
        cout << "1. Patient Management\n";
        cout << "2. Doctor Management\n";
        cout << "3. Appointment Management\n";
        cout << "4. Billing\n";
        cout << "5. Pharmacy\n";
        cout << "6. Reports\n";
        cout << "7. Exit\n";
        line();
        choice = readNumber("Enter your choice: ");
        switch (choice) {
            case 1: patientMenu(); break;
            case 2: doctorMenu(); break;
            case 3: appointmentMenu(); break;
            case 4: billingMenu(); break;
            case 5: pharmacyMenu(); break;
            case 6: showReports(); break;
            case 7: break;
            default: cout << "Invalid choice!\n"; pauseScreen();
        }
    } while (choice != 7);
    heading("THANK YOU");
    cout << "Hospital Management System closed. Goodbye!\n";
    return 0;
}
