#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <cctype>
using namespace std;

// -------- VALIDATION FUNCTIONS --------
bool isStrictNumber(string s)
{
    if (s.empty())
        return false;
    for (char c : s)
        if (!isdigit(c))
            return false;
    return true;
}

bool isValidPhone(string s)
{
    if (s.length() != 10)
        return false;
    for (char c : s)
        if (!isdigit(c))
            return false;
    return true;
}

bool isValidName(string s)
{
    if (s.empty())
        return false;
    for (char c : s)
        if (!isalpha(c) && c != ' ')
            return false;
    return true;
}

// ================= PATIENT =================
class Patient
{
private:
    int id, age;
    string name, phone;

public:
    Patient(int i, string n, int a, string p)
        : id(i), name(n), age(a), phone(p) {}

    int getID() { return id; }

    void display()
    {
        cout << "ID: " << id << " | Name: " << name
             << " | Age: " << age << " | Phone: " << phone << endl;
    }

    string toFile()
    {
        return to_string(id) + "," + name + "," + to_string(age) + "," + phone;
    }
};

// ================= VISIT =================
class Visit
{
private:
    int patientID;
    string date, diagnosis, prescription;

public:
    Visit(int id, string d, string diag, string pres)
        : patientID(id), date(d), diagnosis(diag), prescription(pres) {}

    int getPatientID() { return patientID; }

    void display()
    {
        cout << "Date: " << date
             << " | Diagnosis: " << diagnosis
             << " | Prescription: " << prescription << endl;
    }

    string toFile()
    {
        return to_string(patientID) + "," + date + "," + diagnosis + "," + prescription;
    }
};

// ================= SYSTEM =================
class HospitalSystem
{
private:
    vector<Patient> patients;
    vector<Visit> visits;

public:
    // -------- LOAD --------
    void loadData()
    {
        ifstream pf("patients.txt");
        ifstream vf("visits.txt");
        string line;

        while (getline(pf, line))
        {
            stringstream ss(line);
            string id, name, age, phone;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, age, ',');
            getline(ss, phone, ',');

            if (isStrictNumber(id) && isStrictNumber(age))
                patients.push_back(Patient(stoi(id), name, stoi(age), phone));
        }

        while (getline(vf, line))
        {
            stringstream ss(line);
            string id, date, diag, pres;
            getline(ss, id, ',');
            getline(ss, date, ',');
            getline(ss, diag, ',');
            getline(ss, pres, ',');

            if (isStrictNumber(id))
                visits.push_back(Visit(stoi(id), date, diag, pres));
        }
    }

    // -------- SAVE --------
    void saveData()
    {
        ofstream pf("patients.txt");
        ofstream vf("visits.txt");

        for (auto &p : patients)
            pf << p.toFile() << endl;
        for (auto &v : visits)
            vf << v.toFile() << endl;
    }

    bool patientExists(int id)
    {
        for (auto &p : patients)
            if (p.getID() == id)
                return true;
        return false;
    }

    // -------- INPUT HELPERS --------
    int inputNumber(string msg)
    {
        string input;
        while (true)
        {
            cout << msg;
            cin >> input;

            if (isStrictNumber(input))
                return stoi(input);

            cout << "Invalid input! No spaces, tabs, or characters allowed.\n";
        }
    }

    string inputName()
    {
        string name;
        while (true)
        {
            cout << "Enter Name: ";
            cin.ignore();
            getline(cin, name);

            if (isValidName(name))
                return name;

            cout << "Invalid name! Only alphabets allowed.\n";
        }
    }

    string inputPhone()
    {
        string phone;
        while (true)
        {
            cout << "Enter Phone (10 digits): ";
            cin >> phone;

            if (isValidPhone(phone))
                return phone;

            cout << "Invalid phone! Must be exactly 10 digits with no spaces.\n";
        }
    }

    // -------- ADD PATIENT --------
    void addPatient()
    {
        int id = inputNumber("Enter Patient ID: ");

        if (patientExists(id))
        {
            cout << "Duplicate Patient ID!\n";
            return;
        }

        string name = inputName();

        int age;
        while (true)
        {
            age = inputNumber("Enter Age: ");
            if (age > 0)
                break;
            cout << "Age must be positive!\n";
        }

        string phone = inputPhone();

        patients.push_back(Patient(id, name, age, phone));
        cout << "Patient registered successfully.\n";
    }

    // -------- ADD VISIT --------
    void addVisit()
    {
        int id = inputNumber("Enter Patient ID: ");

        if (!patientExists(id))
        {
            cout << "Patient not found!\n";
            return;
        }

        string date;
        cout << "Enter Date: ";
        cin >> date;

        string diag, pres;
        cout << "Enter Diagnosis: ";
        cin.ignore();
        getline(cin, diag);

        cout << "Enter Prescription: ";
        getline(cin, pres);

        visits.push_back(Visit(id, date, diag, pres));
        cout << "Visit added successfully.\n";
    }

    // -------- SEARCH --------
    void searchPatient()
    {
        int id = inputNumber("Enter Patient ID: ");
        bool found = false;

        for (auto &p : patients)
        {
            if (p.getID() == id)
            {
                p.display();
                cout << "Visit History:\n";

                for (auto &v : visits)
                    if (v.getPatientID() == id)
                        v.display();

                found = true;
            }
        }

        if (!found)
            cout << "Patient not found.\n";
    }

    // -------- DELETE --------
    void deletePatient()
    {
        int id = inputNumber("Enter Patient ID to delete: ");

        if (!patientExists(id))
        {
            cout << "Patient not found!\n";
            return;
        }

        char confirm;
        cout << "Confirm delete (y/n): ";
        cin >> confirm;

        if (confirm != 'y')
        {
            cout << "Cancelled.\n";
            return;
        }

        for (int i = 0; i < patients.size(); i++)
        {
            if (patients[i].getID() == id)
            {
                patients.erase(patients.begin() + i);
                break;
            }
        }

        cout << "Deleted successfully.\n";
    }

    // -------- REPORT --------
    void frequentVisitors()
    {
        int n = inputNumber("Enter minimum visits: ");

        for (auto &p : patients)
        {
            int count = 0;

            for (auto &v : visits)
                if (v.getPatientID() == p.getID())
                    count++;

            if (count > n)
            {
                p.display();
                cout << "Visits: " << count << endl;
            }
        }
    }

    // -------- RECEIPT --------
    void generateReceipt()
    {
        cout << "\n===== SYSTEM SUMMARY =====\n";
        cout << "Total Patients: " << patients.size() << endl;
        cout << "Total Visits: " << visits.size() << endl;
        cout << "==========================\n";
    }
};

// ================= MAIN =================
int main()
{
    HospitalSystem hs;
    hs.loadData();

    string input;
    int choice;

    while (true)
    {
        cout << "\n--- Hospital System ---\n";
        cout << "1. Register Patient\n";
        cout << "2. Add Visit\n";
        cout << "3. Search Patient\n";
        cout << "4. Delete Patient\n";
        cout << "5. Frequent Visitors Report\n";
        cout << "6. Exit\n";

        cout << "Enter choice: ";
        cin >> input;

        if (!isStrictNumber(input))
        {
            cout << "Invalid menu input! No spaces or characters allowed.\n";
            continue;
        }

        choice = stoi(input);

        switch (choice)
        {
        case 1:
            hs.addPatient();
            break;
        case 2:
            hs.addVisit();
            break;
        case 3:
            hs.searchPatient();
            break;
        case 4:
            hs.deletePatient();
            break;
        case 5:
            hs.frequentVisitors();
            break;
        case 6:
            hs.saveData();
            hs.generateReceipt();
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
}