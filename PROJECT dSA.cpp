#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <vector>
using namespace std;

// Patient structure
struct Patient {
    string name;
    int age;
    string symptoms;
    int severity;
};

// Linked List Node
struct Node {
    Patient patient;
    Node* next;
    Node(Patient p) {
        patient = p;
        next = nullptr;
    }
};

// Linked List for patient records
class LinkedList {
public:
    Node* head;
    LinkedList() {
        head = nullptr;
    }

    void insert(Patient p) {
        Node* newNode = new Node(p);
        newNode->next = head;
        head = newNode;
    }

    Patient* search(string name) {
        Node* current = head;
        while (current) {
            if (current->patient.name == name) {
                return &current->patient;
            }
            current = current->next;
        }
        return nullptr;
    }

    void display() {
        Node* current = head;
        cout << "Patient Records (Linked List)\n";
        while (current) {
            cout << current->patient.name << " (Age " << current->patient.age
                 << ", Severity " << current->patient.severity
                 << ", Symptoms " << current->patient.symptoms << ")\n";
            current = current->next;
        }
    }
};

// Comparator for emergency priority queue
struct CompareSeverity {
    bool operator()(Patient const& p1, Patient const& p2) {
        return p1.severity < p2.severity; // higher severity first
    }
};

// Data structures
priority_queue<Patient, vector<Patient>, CompareSeverity> emergencyQueue;
queue<Patient> normalQueue;
stack<Patient> treatmentHistory;
vector<Patient> patientArray;
LinkedList records;

// Functions
void addPatient() {
    Patient p;
    cout << "Enter name: ";
    cin >> p.name;
    cout << "Enter age: ";
    cin >> p.age;
    cout << "Enter symptoms: ";
    cin >> p.symptoms;
    cout << "Enter severity (1-5): ";
    cin >> p.severity;

    // Store in linked list and array
    records.insert(p);
    patientArray.push_back(p);

    // Place in appropriate queue
    if (p.severity >= 3) {
        emergencyQueue.push(p);
        cout << "Patient added to Emergency Queue."<<endl;
    } else {
        normalQueue.push(p);
        cout << "Patient added to Normal Queue."<<endl;
    }
}

void treatEmergency() {
    if (!emergencyQueue.empty()) {
        Patient p = emergencyQueue.top();
        emergencyQueue.pop();
        cout << "Treating emergency patient: " << p.name <<endl;
        treatmentHistory.push(p);
    } else {
        cout << "No emergency patients."<<endl;
    }
}

void treatNormal() {
    if (!normalQueue.empty()) {
        Patient p = normalQueue.front();
        normalQueue.pop();
        cout << "Treating normal patient: " << p.name <<endl;
        treatmentHistory.push(p);
    } else {
        cout << "No normal patients."<<endl;
    }
}

void showHistory() {
    if (!treatmentHistory.empty()) {
        cout << "Last treated patient: " << treatmentHistory.top().name <<endl;
    } else {
        cout << "No treatment history."<<endl;
    }
}

void showAllPatients() {
    cout << "All Patients (Array)\n";
    for (int i = 0; i < patientArray.size(); i++) {
        Patient p = patientArray[i];
        cout << p.name << " (Age " << p.age
             << ", Severity " << p.severity
             << ", Symptoms " << p.symptoms <<endl;
    }
}

void searchPatient() {
    string name;
    cout << "Enter patient name to search: ";
    cin >> name;
    Patient* found = records.search(name);
    if (found) {
        cout << "Found: " << found->name << " (Age " << found->age
             << ", Severity " << found->severity
             << ", Symptoms " << found->symptoms<<endl;
    } else {
        cout << "Patient not found."<<endl;
    }
}

int main() {
    int choice;
    do {
        cout << "\n--- Hospital Emergency Management System ---"<<endl;
        cout << "1. Add Patient"<<endl;
        cout << "2. Treat Emergency Patient"<<endl;
        cout << "3. Treat Normal Patient"<<endl;
        cout << "4. Show Treatment History"<<endl;
        cout << "5. Show All Patients (Array)"<<endl;
        cout << "6. Show Patient Records (Linked List)"<<endl;;
        cout << "7. Search Patient by Name "<<endl;
        cout << "0. Exit "<<endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: 
			addPatient(); 
			break;
            case 2:
			 treatEmergency();
			 break;
            case 3:
			 treatNormal(); 
			 break;
            case 4: 
			showHistory(); 
			break;
            case 5:
			 showAllPatients();
			  break;
            case 6: 
			records.display(); 
			break;
            case 7: 
			searchPatient(); 
			break;
            case 0: cout << "Exiting..."<<endl; break;
            default: cout << "Invalid choice."<<endl;
        }
    } while (choice != 0);

    return 0;
}
