#include <iostream>
#include <string>
#include <map>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>
#include <limits>

using namespace std;

// Function to convert integer to string (manual version)
string intToString(int num) {
    stringstream ss;
    ss << num;
    return ss.str();
}

// Struct to store patient information
struct Patient {
    string name, gender, phone, email, address, medHistory, allergies, bloodGroup, emergencyContact;
    int age;
    string patientType, insuranceInfo, preferredDoctor;
    int patientID;
    string password;

    Patient() : name(""), gender(""), phone(""), email(""), address(""), medHistory(""), allergies(""),
                bloodGroup(""), emergencyContact(""), age(0), patientType(""), insuranceInfo(""), preferredDoctor(""), 
                patientID(0), password("") {}

    Patient(string n, int a, string g, string p, string e, string addr, string medHist, string allrg, string bloodGrp, string emerCont, string pType, string insInfo = "", string prefDoc = "") 
    : name(n), age(a), gender(g), phone(p), email(e), address(addr), medHistory(medHist), allergies(allrg), bloodGroup(bloodGrp), emergencyContact(emerCont), patientType(pType), insuranceInfo(insInfo), preferredDoctor(prefDoc) {
        patientID = rand() % 9000 + 1000; // Random 4-digit ID
    }

    void displaySummary() const {
        cout << "\n****************************" << endl;
        cout << "        Patient Summary      " << endl;
        cout << "****************************" << endl;
        cout << "Patient Name  : " << name << endl;
        cout << "Patient ID    : " << patientID << endl;
        cout << "Password      : " << password << endl;
        cout << "****************************" << endl;
    }

    string toFileString() const {
        return intToString(patientID) + "," + name + "," + gender + "," + intToString(age) + "," + phone + "," + email + "," + address + "," + medHistory + "," + allergies + "," + bloodGroup + "," + emergencyContact + "," + patientType + "," + insuranceInfo + "," + preferredDoctor + "," + password + "\n";
    }
};

// Struct to store doctor information
struct Doctor {
    string name;
    int age;
    string gender;
    string specialty;
    string dateOfJoining;
    double salary;
    int doctorID;

    // Default constructor
    Doctor() 
        : name(""), age(0), gender(""), specialty(""), dateOfJoining(""), salary(0.0), doctorID(0) {}

    // Parameterized constructor
    Doctor(string n, int a, string g, string spec, string doj, double sal)
        : name(n), age(a), gender(g), specialty(spec), dateOfJoining(doj), salary(sal) {
        doctorID = rand() % 9000 + 1000; // Generate a random 4-digit ID
    }

    // Function to display doctor information
    void displayInfo() const {
        cout << "Doctor ID       : " << doctorID << endl;
        cout << "Name            : " << name << endl;
        cout << "Age             : " << age << endl;
        cout << "Gender          : " << gender << endl;
        cout << "Specialty       : " << specialty << endl;
        cout << "Date of Joining : " << dateOfJoining << endl;
        cout << "Salary          : $" << salary << endl;
        cout << "-----------------------------" << endl;
    }

    // Function to convert doctor information to a string for file storage
    string toFileString() const {
        return intToString(doctorID) + "," + name + "," + gender + "," + intToString(age) + "," +
               specialty + "," + dateOfJoining + "," + intToString(salary) + "\n";
    }
};

// Databases to store patient and doctor information
map<int, Patient> patientsDatabase;
map<int, Doctor> doctorsDatabase;

// Function to validate phone number (exactly 10 digits)
bool validatePhoneNumber(const string& phone) {
    if (phone.length() != 10) return false;
    for (int i = 0; i < phone.length(); ++i) {
        if (!isdigit(phone[i])) return false;
    }
    return true;
}

// Function to validate email format (manual)
bool validateEmail(const string& email) {
    size_t atPos = email.find('@');
    size_t dotPos = email.find('.', atPos);
    
    if (atPos == string::npos || dotPos == string::npos) {
        return false;
    }
    
    string domain = email.substr(dotPos + 1);
    return domain == "com" && email.find("gmail", atPos) != string::npos;
}

// Function to validate gender input (menu-based selection)
string validateGender() {
    int genderChoice;
    string genderOptions[] = {"Male", "Female", "Others"};

    cout << "\nSelect Gender:" << endl;
    cout << "1. Male\n2. Female\n3. Others\n";
    
    do {
        cout << "Enter choice (1-3): ";
        cin >> genderChoice;
        if (genderChoice < 1 || genderChoice > 3) {
            cout << "Error: Please select a valid option (1-3)." << endl;
        }
    } while (genderChoice < 1 || genderChoice > 3);

    return genderOptions[genderChoice - 1];
}

// Function to register a new patient
void registerNewPatient() {
    string name, gender, phone, email, address, medHistory, allergies, bloodGroup, emergencyContact, patientType, insuranceInfo, preferredDoctor, password;
    int age;
    string bloodGroups[] = {"AB+", "AB-", "A+", "A-", "B+", "B-", "O+", "O-"}; 

    cout << "\n--- Register New Patient ---" << endl;

    // Patient Name
    cout << "\nEnter Patient Name: ";
    cin.ignore(); // Ignore the leftover newline character from previous input
    getline(cin, name);

    // Age validation (must be <= 110)
    do {
        cout << "Enter Age (0-110): ";
        cin >> age;
        if (age > 110) {
            cout << "Error: Age cannot be greater than 110." << endl;
        }
    } while (age > 110);

    // Gender selection
    gender = validateGender();

    // Phone number validation (must be exactly 10 digits)
    do {
        cout << "Enter Phone Number (10 digits): ";
        cin >> phone;
        if (!validatePhoneNumber(phone)) {
            cout << "Error: Phone number must be exactly 10 digits." << endl;
        }
    } while (!validatePhoneNumber(phone));

    // Email validation (must be in the format xyz@gmail.com)
    do {
        cout << "Enter Email (format: xyz@gmail.com): ";
        cin >> email;
        if (!validateEmail(email)) {
            cout << "Error: Email must be in the format xyz@gmail.com." << endl;
        }
    } while (!validateEmail(email));

    cin.ignore(); // Ignore remaining newline character after email input

    // Address
    cout << "Enter Address: ";
    getline(cin, address);

    // Medical History
    cout << "Enter Medical History: ";
    getline(cin, medHistory);

    // Allergies
    cout << "Enter Allergies: ";
    getline(cin, allergies);

    // Blood group selection
    int bloodGroupChoice;
    cout << "\nSelect Blood Group:" << endl;
    for (int i = 0; i < 8; ++i) {
        cout << i + 1 << ". " << bloodGroups[i] << endl;
    }
    do {
        cout << "Enter choice (1-8): ";
        cin >> bloodGroupChoice;
        if (bloodGroupChoice < 1 || bloodGroupChoice > 8) {
            cout << "Error: Please select a valid option (1-8)." << endl;
        }
    } while (bloodGroupChoice < 1 || bloodGroupChoice > 8);
    bloodGroup = bloodGroups[bloodGroupChoice - 1];

    // Emergency Contact validation (must be exactly 10 digits)
    do {
        cout << "Enter Emergency Contact (10 digits): ";
        cin >> emergencyContact;
        if (!validatePhoneNumber(emergencyContact)) {
            cout << "Error: Emergency contact must be exactly 10 digits." << endl;
        }
    } while (!validatePhoneNumber(emergencyContact));

    // Patient Type (choose from options)
    cout << "\nSelect Patient Type:" << endl;
    cout << "1. Inpatient\n2. Outpatient\n3. Visiting\n";
    int patientTypeChoice;
    do {
        cout << "Enter choice (1-3): ";
        cin >> patientTypeChoice;
        if (patientTypeChoice < 1 || patientTypeChoice > 3) {
            cout << "Error: Please select a valid option (1-3)." << endl;
        }
    } while (patientTypeChoice < 1 || patientTypeChoice > 3);

    if (patientTypeChoice == 1) {
        patientType = "Inpatient";
    } else if (patientTypeChoice == 2) {
        patientType = "Outpatient";
    } else {
        patientType = "Visiting";
    }

    // Insurance and Preferred Doctor (optional)
    cout << "\nEnter Insurance Information (optional): ";
    cin.ignore();  // Ignore leftover newline from previous input
    getline(cin, insuranceInfo);

    cout << "Enter Preferred Doctor (optional): ";
    getline(cin, preferredDoctor);

    // Password creation
    cout << "\nCreate Password: ";
    cin >> password;

    // Add patient to the database
    Patient newPatient(name, age, gender, phone, email, address, medHistory, allergies, bloodGroup, emergencyContact, patientType, insuranceInfo, preferredDoctor);
    newPatient.password = password;

    // Display summary for the user to note down
    newPatient.displaySummary();

    // Store patient information in the database
    patientsDatabase[newPatient.patientID] = newPatient;

    // Save patient information to a file
    ofstream outFile("patientsDatabase.txt", ios::app);
    outFile << newPatient.toFileString();
    outFile.close();
}

// Function to handle patient login
void patientLogin() {
    int patientID;
    string password;

    cout << "\n--- Patient Login ---" << endl;
    cout << "Enter Patient ID: ";
    cin >> patientID;

    // Check if the patient ID exists in the database
    if (patientsDatabase.find(patientID) != patientsDatabase.end()) {
        cout << "Enter Password: ";
        cin >> password;

        // Verify password
        if (patientsDatabase[patientID].password == password) {
            cout << "Login Successful!" << endl;
            // Post-login options menu
            int option;
            do {
                cout << "\n--- Post-Login Menu ---" << endl;
                cout << "1. View Patient Information" << endl;
                cout << "2. Schedule an Appointment" << endl;
                cout << "3. View Payment History" << endl;
                cout << "4. View Payment Details" << endl;
                cout << "5. Exit" << endl;

                cout << "Enter choice (1-5): ";
                cin >> option;

                switch (option) {
                    case 1:
                        cout << "\n--- Patient Information ---" << endl;
                        cout << "Name             : " << patientsDatabase[patientID].name << endl;
                        cout << "Age              : " << patientsDatabase[patientID].age << endl;
                        cout << "Gender           : " << patientsDatabase[patientID].gender << endl;
                        cout << "Phone Number     : " << patientsDatabase[patientID].phone << endl;
                        cout << "Email            : " << patientsDatabase[patientID].email << endl;
                        cout << "Address          : " << patientsDatabase[patientID].address << endl;
                        cout << "Medical History  : " << patientsDatabase[patientID].medHistory << endl;
                        cout << "Allergies        : " << patientsDatabase[patientID].allergies << endl;
                        cout << "Blood Group      : " << patientsDatabase[patientID].bloodGroup << endl;
                        cout << "Emergency Contact: " << patientsDatabase[patientID].emergencyContact << endl;
                        cout << "Patient Type     : " << patientsDatabase[patientID].patientType << endl;
                        if (!patientsDatabase[patientID].insuranceInfo.empty()) {
                            cout << "Insurance Info   : " << patientsDatabase[patientID].insuranceInfo << endl;
                        }
                        if (!patientsDatabase[patientID].preferredDoctor.empty()) {
                            cout << "Preferred Doctor : " << patientsDatabase[patientID].preferredDoctor << endl;
                        }
                        cout << "Patient ID       : " << patientsDatabase[patientID].patientID << endl;
                        cout << "\nPress Enter to return to the menu...";
                        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
                        cin.get(); // Wait for Enter key
                        break;

                    case 2:
                        cout << "Schedule an Appointment (functionality to be added)." << endl;
                        break;
                    case 3:
                        cout << "\n ---No Records Found!---" << endl;
                        break;
                    case 4:
                        cout << "\n ---No Records Found!---" << endl;
                        break;
                    case 5:
                        cout << "Exiting to main menu..." << endl;
                        break;
                    default:
                        cout << "/n ---Invalid option! Please select again.---" << endl;
                }
            } while (option != 5);
        } else {
            cout << "Invalid Password!" << endl;
        }
    } else {
        cout << "Invalid Patient ID!" << endl;
    }
}

void adminPanel() {
    // Admin login
    string adminUsername = "admin", adminPassword = "admin123";
    string enteredUsername, enteredPassword;
    cout << "Enter Admin Username: ";
    cin >> enteredUsername;
    cout << "Enter Admin Password: ";
    cin >> enteredPassword;

    if (enteredUsername != adminUsername || enteredPassword != adminPassword) {
        cout << "Invalid credentials!" << endl;
        return;
    }

    cout << "Admin login successful!" << endl;

    // Main menu options for Admin
    int option;
    do {
        cout << "\n1. Register New Patient\n2. View Doctors\n3. Add Doctor\n4. Remove Doctor\n5. Exit\n";
        cout << "Enter your choice: ";
        cin >> option;

        // Clear input buffer to handle any leftover input
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (option) {
            case 1:
                registerNewPatient();
                break;
            case 2:
                cout << "\n--- Doctor List ---" << endl;
                if (doctorsDatabase.empty()) {
                    cout << "No doctors registered yet." << endl;
                } else {
				for (map<int, Doctor>::iterator it = doctorsDatabase.begin(); it != doctorsDatabase.end(); ++it) {
				it->second.displayInfo();
				}
				}
                break;
            case 3: {
                string name, gender, specialty, dateOfJoining;
                int age;
                double salary;
                cout << "\nEnter Doctor Name: ";
                getline(cin, name);
                do {
                    cout << "Enter Age: ";
                    cin >> age;
                    if(age <= 0){
                        cout << "Error: Age must be positive." << endl;
                    }
                } while(age <= 0);
                cin.ignore(); // Ignore leftover newline
                cout << "Enter Gender (Male/Female/Others): ";
                getline(cin, gender);
                cout << "Enter Specialty: ";
                getline(cin, specialty);
                cout << "Enter Date of Joining (YYYY-MM-DD): ";
                getline(cin, dateOfJoining);
                do {
                    cout << "Enter Monthly Salary: ";
                    cin >> salary;
                    if(salary < 0){
                        cout << "Error: Salary cannot be negative." << endl;
                    }
                } while(salary < 0);

                Doctor newDoctor(name, age, gender, specialty, dateOfJoining, salary);
                doctorsDatabase[newDoctor.doctorID] = newDoctor;

                // Optionally, save to a file
                ofstream outFile("doctorsDatabase.txt", ios::app);
                outFile << newDoctor.toFileString();
                outFile.close();

                cout << "\nDoctor added successfully!" << endl;
                break;
            }
            case 4: {
                int doctorID;
                cout << "Enter Doctor ID to remove: ";
                cin >> doctorID;
                if (doctorsDatabase.find(doctorID) != doctorsDatabase.end()) {
                    doctorsDatabase.erase(doctorID);
                    cout << "Doctor removed successfully!" << endl;

                    // Optionally, update the file by rewriting it
                    ofstream outFile("doctorsDatabase.txt", ios::trunc);
                    for (map<int, Doctor>::iterator it = doctorsDatabase.begin(); it != doctorsDatabase.end(); ++it) 
					{
					it->second.displayInfo();
					}
                } else {
                    cout << "Doctor ID not found!" << endl;
                }
                break;
            }
            case 5:
                cout << "Exiting admin panel..." << endl;
                break;
            default:
                cout << "Invalid option! Please try again." << endl;
                break;
        }
    } while (option != 5);
}

// Main program flow
int main() {
    srand(time(0)); // Seed for random number generation
    int choice;

    // Optionally, load existing data from files
    // For patients
    ifstream inFilePatients("patientsDatabase.txt");
    if (inFilePatients.is_open()) {
        string line;
        while (getline(inFilePatients, line)) {
            stringstream ss(line);
            string token;
            Patient p;
            stringstream(token) >> p.patientID;
            getline(ss, p.name, ',');
            getline(ss, p.gender, ',');
            stringstream(token) >> p.age;
            getline(ss, p.phone, ',');
            getline(ss, p.email, ',');
            getline(ss, p.address, ',');
            getline(ss, p.medHistory, ',');
            getline(ss, p.allergies, ',');
            getline(ss, p.bloodGroup, ',');
            getline(ss, p.emergencyContact, ',');
            getline(ss, p.patientType, ',');
            getline(ss, p.insuranceInfo, ',');
            getline(ss, p.preferredDoctor, ',');
            getline(ss, p.password, ',');
            patientsDatabase[p.patientID] = p;
        }
        inFilePatients.close();
    }

    // For doctors
    ifstream inFileDoctors("doctorsDatabase.txt");
    if (inFileDoctors.is_open()) {
        string line;
        while (getline(inFileDoctors, line)) {
            stringstream ss(line);
            string token;
            Doctor d;
            stringstream(token) >> d.doctorID;
            getline(ss, d.name, ',');
            getline(ss, d.gender, ',');
            stringstream(token) >> d.age;
            getline(ss, d.specialty, ',');
            getline(ss, d.dateOfJoining, ',');
            getline(ss, token, ',');
			std::stringstream(token) >> d.salary; 
            doctorsDatabase[d.doctorID] = d;
        }
        inFileDoctors.close();
    }

    do {
        cout << "\n    *****************************************   " << endl;
        cout << "    Welcome to the Hospital Management System!" << endl;
        cout << "    *****************************************" << endl;
        cout << "    1. New Patient Registration" << endl;
        cout << "    2. Login (Existing Patient)" << endl;
        cout << "    3. Admin Panel" << endl;
        cout << "    4. Exit" << endl;

        cout << "Enter choice (1-4): ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerNewPatient();
                break;
            case 2:
                patientLogin();
                break;
            case 3:
                adminPanel();
                break;
            case 4:
                cout << "Exiting the system. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice! Please select again." << endl;
        }
    } while (choice != 4);
    

    return 0;
}

