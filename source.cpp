// Aly Hegazy
// Wakeem Widdi
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

class User {
protected:
    int login_id;
    string password;
    string first_name;
    string last_name;

public:
    virtual bool authenticate(int id, const string& pass) = 0;
    virtual string getRole() const = 0;
    virtual ~User() = default;
    int getLoginId() const { return login_id; }
    string getFullName() const { return first_name + " " + last_name; }
};

class Physician : public User {
    string title;
    string expertise;
public:
    Physician(int id, const string& pw, const string& fn, const string& ln,
        const string& t, const string& exp) {
        login_id = id;
        password = pw;
        first_name = fn;
        last_name = ln;
        title = t;
        expertise = exp;
    }

    bool authenticate(int id, const string& pass) override {
        return id == login_id && password == pass;
    }

    string getRole() const override {
        return "Physician";
    }

    void display() const {
        cout << login_id << ": Dr. " << first_name << " " << last_name << " (" << expertise << ")\n";
    }
};

class Patient : public User {
    double weight;
    double height;
    string blood_pressure;
    int physician_id;
public:
    Patient(int id, const string& pw, const string& fn, const string& ln,
        double w, double h, const string& bp, int pid) {
        login_id = id;
        password = pw;
        first_name = fn;
        last_name = ln;
        weight = w;
        height = h;
        blood_pressure = bp;
        physician_id = pid;
    }

    bool authenticate(int id, const string& pass) override {
        return id == login_id && password == pass;
    }

    string getRole() const override {
        return "Patient";
    }

    void display() const {
        cout << login_id << ": " << first_name << " " << last_name
            << " | Weight: " << weight << ", Height: " << height
            << ", BP: " << blood_pressure << ", Physician ID: " << physician_id << "\n";
    }

    void assignPhysician(int new_id) {
        physician_id = new_id;
    }

    string getPassword() const { return password; }
    string getFirstName() const { return first_name; }
    string getLastName() const { return last_name; }
    double getWeight() const { return weight; }
    double getHeight() const { return height; }
    string getBloodPressure() const { return blood_pressure; }
    int getPhysicianId() const { return physician_id; }
};

vector<Physician> loadPhysicians(const string& filename) {
    vector<Physician> list;
    ifstream file(filename);
    string line;
    getline(file, line); // Skip header

    while (getline(file, line)) {
        stringstream ss(line);
        string id_str, pw, fn, ln, title, exp;
        getline(ss, id_str, ',');
        getline(ss, pw, ',');
        getline(ss, fn, ',');
        getline(ss, ln, ',');
        getline(ss, title, ',');
        getline(ss, exp, ',');

        int id = stoi(id_str);
        list.emplace_back(id, pw, fn, ln, title, exp);
    }
    return list;
}

vector<Patient> loadPatients(const string& filename) {
    vector<Patient> list;
    ifstream file(filename);
    string line;
    getline(file, line); // Skip header

    while (getline(file, line)) {
        stringstream ss(line);
        string id_str, pw, fn, ln, w_str, h_str, bp, pid_str;
        getline(ss, id_str, ',');
        getline(ss, pw, ',');
        getline(ss, fn, ',');
        getline(ss, ln, ',');
        getline(ss, w_str, ',');
        getline(ss, h_str, ',');
        getline(ss, bp, ',');
        getline(ss, pid_str, ',');

        int id = stoi(id_str);
        double weight = stod(w_str);
        double height = stod(h_str);
        int pid = stoi(pid_str);
        list.emplace_back(id, pw, fn, ln, weight, height, bp, pid);
    }
    return list;
}

void savePatientsToFile(const string& filename, const vector<Patient>& patients) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Error saving to file: " << filename << "\n";
        return;
    }

    file << "login_id,password,first_name,last_name,weight,height,blood_pressure,physician_id\n";
    for (const Patient& p : patients) {
        file << p.getLoginId() << ","
            << p.getPassword() << ","
            << p.getFirstName() << ","
            << p.getLastName() << ","
            << p.getWeight() << ","
            << p.getHeight() << ","
            << p.getBloodPressure() << ","
            << p.getPhysicianId() << "\n";
    }

    file.close();
    cout << "Patient data saved to file successfully.\n";
}

int main() {
    vector<Physician> physicians = loadPhysicians("Physician.csv");
    vector<Patient> patients = loadPatients("Patient.csv");

    int input_id;
    string input_pw;
    cout << "Login ID: ";
    cin >> input_id;
    cout << "Password: ";
    cin >> input_pw;

    for (Physician& p : physicians) {
        if (p.authenticate(input_id, input_pw)) {
            cout << "Welcome Dr. " << p.getFullName() << "!\n";

            vector<Patient*> my_patients;
            for (Patient& pat : patients) {
                if (pat.getPhysicianId() == p.getLoginId()) {
                    my_patients.push_back(&pat);
                }
            }

            if (my_patients.empty()) {
                cout << "You have no assigned patients.\n";
            } else {
                cout << "Your patients:\n";
                for (Patient* pat : my_patients) {
                    pat->display();
                }

                cout << "Enter patient ID to update: ";
                int pid;
                cin >> pid;

                for (Patient* pat : my_patients) {
                    if (pat->getLoginId() == pid) {
                        double new_w, new_h;
                        string new_bp;

                        cout << "Enter new weight: ";
                        cin >> new_w;
                        cout << "Enter new height: ";
                        cin >> new_h;
                        cout << "Enter new blood pressure: ";
                        cin >> new_bp;

                        *pat = Patient(pat->getLoginId(), pat->getPassword(), pat->getFirstName(), pat->getLastName(), new_w, new_h, new_bp, p.getLoginId());

                        cout << "Patient data updated.\n";
                        break;
                    }
                }

                savePatientsToFile("Patient.csv", patients);
            }

            return 0;
        }
    }

    for (Patient& p : patients) {
        if (p.authenticate(input_id, input_pw)) {
            cout << "Welcome " << p.getFullName() << "!\n";

            cout << "\nAvailable Physicians:\n";
            for (const Physician& doc : physicians) {
                cout << doc.getLoginId() << ": Dr. " << doc.getFullName() << "\n";
            }

            cout << "Enter new physician ID to assign: ";
            int new_phys_id;
            cin >> new_phys_id;

            p.assignPhysician(new_phys_id);
            cout << "Physician updated successfully.\n";

            savePatientsToFile("Patient.csv", patients);
            return 0;
        }
    }

    cout << "Login failed.\n";
    return 0;
}
