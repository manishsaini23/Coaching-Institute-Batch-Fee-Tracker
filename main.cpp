// Online C++ compiler (editor)
// Write and run C++ online using this editor.

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <limits>

using namespace std;

class Student {
private:
    int id;
    string name;
    string batchName;
    double totalFee;
    double paidFee;

public:
    Student() : id(0), totalFee(0.0), paidFee(0.0) {}

    Student(int studentId, const string& studentName, const string& batch,
            double fee, double paid = 0.0)
        : id(studentId), name(studentName), batchName(batch),
          totalFee(fee), paidFee(paid) {}

    int getId() const { return id; }
    string getName() const { return name; }
    string getBatchName() const { return batchName; }
    double getTotalFee() const { return totalFee; }
    double getPaidFee() const { return paidFee; }
    double getPendingFee() const { return totalFee - paidFee; }

    void addPayment(double amount) {
        if (amount <= 0)
            throw invalid_argument("Payment must be greater than zero.");
        if (amount > getPendingFee())
            throw invalid_argument("Payment cannot exceed the pending fee.");
        paidFee += amount;
    }
};

class Batch {
private:
    string batchName;
    int capacity;
    vector<Student> students;
    static int totalEnrolments;

public:
    Batch() : capacity(0) {}

    Batch(const string& name, int maxCapacity)
        : batchName(name), capacity(maxCapacity) {
        if (capacity <= 0)
            throw invalid_argument("Batch capacity must be greater than zero.");
    }

    string getName() const { return batchName; }
    int getCapacity() const { return capacity; }
    int getCurrentStrength() const { return static_cast<int>(students.size()); }
    const vector<Student>& getStudents() const { return students; }

    void enrolStudent(const Student& student) {
        if (getCurrentStrength() >= capacity)
            throw runtime_error("Batch is full. Admission rejected.");

        for (const Student& existing : students) {
            if (existing.getId() == student.getId())
                throw runtime_error("Duplicate enrolment in this batch rejected.");
        }

        students.push_back(student);
        ++totalEnrolments;
    }

    Student* findStudent(int studentId) {
        for (Student& student : students) {
            if (student.getId() == studentId)
                return &student;
        }
        return nullptr;
    }

    static int getTotalEnrolments() { return totalEnrolments; }
};

int Batch::totalEnrolments = 0;

class Institute {
private:
    vector<Batch> batches;
    const string fileName = "admissions.txt";

    Batch* findBatch(const string& name) {
        for (Batch& batch : batches) {
            if (batch.getName() == name)
                return &batch;
        }
        return nullptr;
    }

    void appendToFile(const string& record) {
        ofstream file(fileName, ios::app);
        if (!file)
            throw runtime_error("Unable to open admissions.txt for writing.");
        file << record << '\n';
    }

public:
    Institute() {
      
        batches.emplace_back("C++", 40);
        batches.emplace_back("Python", 30);
        batches.emplace_back("DSA", 20);
    }

    void admission() {
        string batchName, studentName;
        int id;
        double fee;

        cout << "Available batches:\n";
        listBatches();
        cout << "Enter batch name: ";
        getline(cin, batchName);

        Batch* batch = findBatch(batchName);
        if (!batch)
            throw runtime_error("Batch not found.");

        cout << "Enter student ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter student name: ";
        getline(cin, studentName);

        cout << "Enter total course fee: ";
        cin >> fee;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (id <= 0 || studentName.empty() || fee <= 0)
            throw invalid_argument("Enter a valid ID, name and fee.");

        // IDs are unique across the entire institute.
        for (const Batch& currentBatch : batches) {
            for (const Student& currentStudent : currentBatch.getStudents()) {
                if (currentStudent.getId() == id)
                    throw runtime_error("This student ID is already enrolled.");
            }
        }

        Student student(id, studentName, batchName, fee);
        batch->enrolStudent(student);

        ostringstream record;
        record << "ADMISSION," << id << ',' << studentName << ','
               << batchName << ',' << fixed << setprecision(2) << fee
               << ",0.00";
        appendToFile(record.str());

        cout << "Admission completed successfully.\n";
    }

    void feePayment() {
        int id;
        double amount;

        cout << "Enter student ID: ";
        cin >> id;
        cout << "Enter payment amount: ";
        cin >> amount;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (Batch& batch : batches) {
            Student* student = batch.findStudent(id);
            if (student) {
                student->addPayment(amount);

                ostringstream record;
                record << "PAYMENT," << id << ',' << student->getName()
                       << ',' << batch.getName() << ","
                       << fixed << setprecision(2) << amount;
                appendToFile(record.str());

                cout << "Payment recorded. Pending fee: Rs. "
                     << fixed << setprecision(2)
                     << student->getPendingFee() << '\n';
                return;
            }
        }
        throw runtime_error("Student ID not found.");
    }

    void listBatches() const {
        cout << left << setw(15) << "Batch"
             << setw(12) << "Strength" << "Capacity\n";
        cout << "----------------------------------------\n";
        for (const Batch& batch : batches) {
            cout << left << setw(15) << batch.getName()
                 << setw(12) << batch.getCurrentStrength()
                 << batch.getCapacity() << '\n';
        }
    }

    void batchWiseReport() const {
        cout << "\n========== BATCH-WISE REPORT ==========\n";
        for (const Batch& batch : batches) {
            cout << "\nBatch: " << batch.getName()
                 << " (" << batch.getCurrentStrength()
                 << "/" << batch.getCapacity() << ")\n";

            if (batch.getStudents().empty()) {
                cout << "No students enrolled.\n";
                continue;
            }

            cout << left << setw(8) << "ID" << setw(22) << "Name"
                 << setw(14) << "Total Fee" << setw(14) << "Paid"
                 << "Pending\n";

            for (const Student& student : batch.getStudents()) {
                cout << left << setw(8) << student.getId()
                     << setw(22) << student.getName()
                     << setw(14) << fixed << setprecision(2)
                     << student.getTotalFee()
                     << setw(14) << student.getPaidFee()
                     << student.getPendingFee() << '\n';
            }
        }
        cout << "\nTotal enrolments in institute: "
             << Batch::getTotalEnrolments() << '\n';
    }

    void pendingFeeReport() const {
        cout << "\n========== PENDING-FEE REPORT ==========\n";
        bool found = false;
        for (const Batch& batch : batches) {
            for (const Student& student : batch.getStudents()) {
                if (student.getPendingFee() > 0.001) {
                    found = true;
                    cout << "ID: " << student.getId()
                         << " | Name: " << student.getName()
                         << " | Batch: " << batch.getName()
                         << " | Pending: Rs. " << fixed << setprecision(2)
                         << student.getPendingFee() << '\n';
                }
            }
        }
        if (!found)
            cout << "No pending fees.\n";
    }

    void showMenu() {
        int choice;
        do {
            cout << "\n===== COACHING INSTITUTE BATCH & FEE TRACKER =====\n"
                 << "1. Student admission\n"
                 << "2. Fee payment\n"
                 << "3. List batches\n"
                 << "4. Batch-wise report\n"
                 << "5. Pending-fee report\n"
                 << "0. Exit\n"
                 << "Enter choice: ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            try {
                switch (choice) {
                    case 1: admission(); break;
                    case 2: feePayment(); break;
                    case 3: listBatches(); break;
                    case 4: batchWiseReport(); break;
                    case 5: pendingFeeReport(); break;
                    case 0: cout << "Thank you for using the tracker.\n"; break;
                    default: cout << "Invalid menu choice.\n";
                }
            } catch (const exception& error) {
                cout << "Error: " << error.what() << '\n';
            }
        } while (choice != 0);
    }
};

int main() {
    Institute institute;
    institute.showMenu();
    return 0;
}
