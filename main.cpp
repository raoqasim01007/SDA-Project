#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <cstdio>

using namespace std;



class Utility {
public:
    static vector<string> split(const string& line, char delimiter) {
        vector<string> parts;
        string item;
        stringstream ss(line);
        while (getline(ss, item, delimiter)) {
            parts.push_back(item);
        }
        return parts;
    }

    static string join(const vector<string>& parts, char delimiter) {
        string result;
        for (size_t i = 0; i < parts.size(); i++) {
            result += sanitize(parts[i]);
            if (i + 1 < parts.size()) result += delimiter;
        }
        return result;
    }

    static string sanitize(string value) {
        for (char& c : value) {
            if (c == '|') c = '/';
        }
        return value;
    }

    static int toInt(const string& value, int fallback = 0) {
        try {
            return stoi(value);
        } catch (...) {
            return fallback;
        }
    }

    static double toDouble(const string& value, double fallback = 0.0) {
        try {
            return stod(value);
        } catch (...) {
            return fallback;
        }
    }

    static string today() {
        time_t now = time(nullptr);
        tm localTime{};

#ifdef _WIN32
        localtime_s(&localTime, &now);
#else
        localtime_r(&now, &localTime);
#endif

        stringstream ss;
        ss << setfill('0') << setw(4) << localTime.tm_year + 1900 << "-"
            << setw(2) << localTime.tm_mon + 1 << "-"
            << setw(2) << localTime.tm_mday;

        return ss.str();
    }

    static string monthOf(const string& date) {
        if (date.size() >= 7) return date.substr(0, 7);
        return date;
    }

    static string inputLine(const string& prompt) {
        string value;
        cout << prompt;
        getline(cin, value);
        return value;
    }

    static int inputInt(const string& prompt) {
        string value = inputLine(prompt);
        return toInt(value, -1);
    }

    static double inputDouble(const string& prompt) {
        string value = inputLine(prompt);
        return toDouble(value, -1.0);
    }

    static void pause() {
        cout << "\nPress Enter to continue...";
        string temp;
        getline(cin, temp);
    }
};

class FileManager {
private:
    string path;

public:
    FileManager(const string& filePath) : path(filePath) {}

    vector<string> readAllLines() {
        vector<string> lines;
        ifstream file(path.c_str());
        string line;
        while (getline(file, line)) {
            if (!line.empty()) lines.push_back(line);
        }
        return lines;
    }

    void writeAllLines(const vector<string>& lines) {
        ofstream file(path.c_str(), ios::trunc);
        for (const string& line : lines) {
            file << line << "\n";
        }
    }

    void appendLine(const string& line) {
        ofstream file(path.c_str(), ios::app);
        file << line << "\n";
    }
};

class IdGenerator {
private:
    static int nextIdFromFile(const string& fileName) {
        FileManager fm(fileName);
        vector<string> lines = fm.readAllLines();
        int maxId = 0;
        for (const string& line : lines) {
            vector<string> parts = Utility::split(line, '|');
            if (!parts.empty()) {
                maxId = max(maxId, Utility::toInt(parts[0]));
            }
        }
        return maxId + 1;
    }

public:
    static int nextCustomerId() { return nextIdFromFile("data/customers.txt"); }
    static int nextVehicleId() { return nextIdFromFile("data/vehicles.txt"); }
    static int nextPolicyId() { return nextIdFromFile("data/policies.txt"); }
    static int nextClaimId() { return nextIdFromFile("data/claims.txt"); }
    static int nextInspectionId() { return nextIdFromFile("data/inspections.txt"); }
    static int nextStaffId() { return nextIdFromFile("data/staff.txt"); }
    static int nextWorkshopId() { return nextIdFromFile("data/workshops.txt"); }
};

class Customer {
public:
    int id;
    string name;
    string phone;
    string address;
    string registrationDate;

    Customer() : id(0) {}

    Customer(int id, string name, string phone, string address, string registrationDate) {
        this->id = id;
        this->name = name;
        this->phone = phone;
        this->address = address;
        this->registrationDate = registrationDate;
    }

    string toRecord() const {
        return Utility::join({to_string(id), name, phone, address, registrationDate}, '|');
    }

    static Customer fromRecord(const string& record) {
        vector<string> p = Utility::split(record, '|');
        Customer c;
        if (p.size() >= 5) {
            c.id = Utility::toInt(p[0]);
            c.name = p[1];
            c.phone = p[2];
            c.address = p[3];
            c.registrationDate = p[4];
        }
        return c;
    }
};

class Vehicle {
public:
    int id;
    int customerId;
    string registrationNo;
    string make;
    string model;
    int year;

    Vehicle() : id(0), customerId(0), year(0) {}

    Vehicle(int id, int customerId, string registrationNo, string make, string model, int year) {
        this->id = id;
        this->customerId = customerId;
        this->registrationNo = registrationNo;
        this->make = make;
        this->model = model;
        this->year = year;
    }

    string toRecord() const {
        return Utility::join({to_string(id), to_string(customerId), registrationNo, make, model, to_string(year)}, '|');
    }

    static Vehicle fromRecord(const string& record) {
        vector<string> p = Utility::split(record, '|');
        Vehicle v;
        if (p.size() >= 6) {
            v.id = Utility::toInt(p[0]);
            v.customerId = Utility::toInt(p[1]);
            v.registrationNo = p[2];
            v.make = p[3];
            v.model = p[4];
            v.year = Utility::toInt(p[5]);
        }
        return v;
    }
};

class Policy {
public:
    int id;
    int customerId;
    int vehicleId;
    string type;
    double premium;
    double coverageAmount;
    string startDate;
    string endDate;
    string status;

    Policy() : id(0), customerId(0), vehicleId(0), premium(0), coverageAmount(0) {}

    Policy(int id, int customerId, int vehicleId, string type, double premium, double coverageAmount,
           string startDate, string endDate, string status) {
        this->id = id;
        this->customerId = customerId;
        this->vehicleId = vehicleId;
        this->type = type;
        this->premium = premium;
        this->coverageAmount = coverageAmount;
        this->startDate = startDate;
        this->endDate = endDate;
        this->status = status;
    }

    string toRecord() const {
        return Utility::join({to_string(id), to_string(customerId), to_string(vehicleId), type,
                             to_string(premium), to_string(coverageAmount), startDate, endDate, status}, '|');
    }

    static Policy fromRecord(const string& record) {
        vector<string> p = Utility::split(record, '|');
        Policy pol;
        if (p.size() >= 9) {
            pol.id = Utility::toInt(p[0]);
            pol.customerId = Utility::toInt(p[1]);
            pol.vehicleId = Utility::toInt(p[2]);
            pol.type = p[3];
            pol.premium = Utility::toDouble(p[4]);
            pol.coverageAmount = Utility::toDouble(p[5]);
            pol.startDate = p[6];
            pol.endDate = p[7];
            pol.status = p[8];
        }
        return pol;
    }
};

class Staff {
public:
    int id;
    string name;
    string role;
    string phone;

    Staff() : id(0) {}

    Staff(int id, string name, string role, string phone) {
        this->id = id;
        this->name = name;
        this->role = role;
        this->phone = phone;
    }

    string toRecord() const {
        return Utility::join({to_string(id), name, role, phone}, '|');
    }

    static Staff fromRecord(const string& record) {
        vector<string> p = Utility::split(record, '|');
        Staff s;
        if (p.size() >= 4) {
            s.id = Utility::toInt(p[0]);
            s.name = p[1];
            s.role = p[2];
            s.phone = p[3];
        }
        return s;
    }
};

class Workshop {
public:
    int id;
    string name;
    string address;
    string phone;
    bool registered;

    Workshop() : id(0), registered(true) {}

    Workshop(int id, string name, string address, string phone, bool registered) {
        this->id = id;
        this->name = name;
        this->address = address;
        this->phone = phone;
        this->registered = registered;
    }

    string toRecord() const {
        return Utility::join({to_string(id), name, address, phone, registered ? "1" : "0"}, '|');
    }

    static Workshop fromRecord(const string& record) {
        vector<string> p = Utility::split(record, '|');
        Workshop w;
        if (p.size() >= 5) {
            w.id = Utility::toInt(p[0]);
            w.name = p[1];
            w.address = p[2];
            w.phone = p[3];
            w.registered = p[4] == "1";
        }
        return w;
    }
};

class Claim {
public:
    int id;
    int policyId;
    int customerId;
    int vehicleId;
    int workshopId;
    string claimDate;
    string description;
    double estimatedAmount;
    string status;

    Claim() : id(0), policyId(0), customerId(0), vehicleId(0), workshopId(0), estimatedAmount(0) {}

    Claim(int id, int policyId, int customerId, int vehicleId, int workshopId, string claimDate,
          string description, double estimatedAmount, string status) {
        this->id = id;
        this->policyId = policyId;
        this->customerId = customerId;
        this->vehicleId = vehicleId;
        this->workshopId = workshopId;
        this->claimDate = claimDate;
        this->description = description;
        this->estimatedAmount = estimatedAmount;
        this->status = status;
    }

    string toRecord() const {
        return Utility::join({to_string(id), to_string(policyId), to_string(customerId), to_string(vehicleId),
                             to_string(workshopId), claimDate, description, to_string(estimatedAmount), status}, '|');
    }

    static Claim fromRecord(const string& record) {
        vector<string> p = Utility::split(record, '|');
        Claim c;
        if (p.size() >= 9) {
            c.id = Utility::toInt(p[0]);
            c.policyId = Utility::toInt(p[1]);
            c.customerId = Utility::toInt(p[2]);
            c.vehicleId = Utility::toInt(p[3]);
            c.workshopId = Utility::toInt(p[4]);
            c.claimDate = p[5];
            c.description = p[6];
            c.estimatedAmount = Utility::toDouble(p[7]);
            c.status = p[8];
        }
        return c;
    }
};

class Inspection {
public:
    int id;
    int claimId;
    int surveyorId;
    string inspectionDate;
    string reportText;
    double approvedAmount;
    string recommendation;

    Inspection() : id(0), claimId(0), surveyorId(0), approvedAmount(0) {}

    Inspection(int id, int claimId, int surveyorId, string inspectionDate, string reportText,
               double approvedAmount, string recommendation) {
        this->id = id;
        this->claimId = claimId;
        this->surveyorId = surveyorId;
        this->inspectionDate = inspectionDate;
        this->reportText = reportText;
        this->approvedAmount = approvedAmount;
        this->recommendation = recommendation;
    }

    string toRecord() const {
        return Utility::join({to_string(id), to_string(claimId), to_string(surveyorId), inspectionDate,
                             reportText, to_string(approvedAmount), recommendation}, '|');
    }

    static Inspection fromRecord(const string& record) {
        vector<string> p = Utility::split(record, '|');
        Inspection i;
        if (p.size() >= 7) {
            i.id = Utility::toInt(p[0]);
            i.claimId = Utility::toInt(p[1]);
            i.surveyorId = Utility::toInt(p[2]);
            i.inspectionDate = p[3];
            i.reportText = p[4];
            i.approvedAmount = Utility::toDouble(p[5]);
            i.recommendation = p[6];
        }
        return i;
    }
};

template <class T>
class Repository {
private:
    string fileName;

public:
    Repository(const string& fileName) {
        this->fileName = fileName;
    }

    vector<T> getAll() {
        FileManager fm(fileName);
        vector<string> lines = fm.readAllLines();
        vector<T> objects;
        for (const string& line : lines) {
            objects.push_back(T::fromRecord(line));
        }
        return objects;
    }

    void saveAll(const vector<T>& objects) {
        vector<string> lines;
        for (const T& obj : objects) {
            lines.push_back(obj.toRecord());
        }
        FileManager fm(fileName);
        fm.writeAllLines(lines);
    }

    void add(const T& obj) {
        FileManager fm(fileName);
        fm.appendLine(obj.toRecord());
    }
};

class InsuranceService {
private:
    Repository<Customer> customerRepo;
    Repository<Vehicle> vehicleRepo;
    Repository<Policy> policyRepo;
    Repository<Claim> claimRepo;
    Repository<Inspection> inspectionRepo;
    Repository<Staff> staffRepo;
    Repository<Workshop> workshopRepo;

public:
    InsuranceService()
        : customerRepo("data/customers.txt"), vehicleRepo("data/vehicles.txt"),
          policyRepo("data/policies.txt"), claimRepo("data/claims.txt"),
          inspectionRepo("data/inspections.txt"), staffRepo("data/staff.txt"),
          workshopRepo("data/workshops.txt") {}

    bool customerExists(int id) {
        vector<Customer> customers = customerRepo.getAll();
        for (const Customer& c : customers) if (c.id == id) return true;
        return false;
    }

    bool vehicleExists(int id) {
        vector<Vehicle> vehicles = vehicleRepo.getAll();
        for (const Vehicle& v : vehicles) if (v.id == id) return true;
        return false;
    }

    bool policyExists(int id) {
        vector<Policy> policies = policyRepo.getAll();
        for (const Policy& p : policies) if (p.id == id && p.status == "Active") return true;
        return false;
    }

    bool registeredWorkshopExists(int id) {
        vector<Workshop> workshops = workshopRepo.getAll();
        for (const Workshop& w : workshops) if (w.id == id && w.registered) return true;
        return false;
    }

    bool surveyorExists(int id) {
        vector<Staff> staff = staffRepo.getAll();
        for (const Staff& s : staff) if (s.id == id && s.role == "Surveyor") return true;
        return false;
    }

    bool claimExists(int id) {
        vector<Claim> claims = claimRepo.getAll();
        for (const Claim& c : claims) if (c.id == id) return true;
        return false;
    }

    bool inspectionExistsForClaim(int claimId) {
        vector<Inspection> inspections = inspectionRepo.getAll();
        for (const Inspection& i : inspections) if (i.claimId == claimId) return true;
        return false;
    }

    void addCustomer() {
        cout << "\n--- Register New Customer ---\n";
        string name = Utility::inputLine("Name: ");
        string phone = Utility::inputLine("Phone: ");
        string address = Utility::inputLine("Address: ");
        Customer c(IdGenerator::nextCustomerId(), name, phone, address, Utility::today());
        customerRepo.add(c);
        cout << "Customer registered with ID: " << c.id << "\n";
    }

    void addVehicle() {
        cout << "\n--- Register Vehicle ---\n";
        int customerId = Utility::inputInt("Customer ID: ");
        if (!customerExists(customerId)) {
            cout << "Customer does not exist.\n";
            return;
        }
        string reg = Utility::inputLine("Registration No: ");
        string make = Utility::inputLine("Make: ");
        string model = Utility::inputLine("Model: ");
        int year = Utility::inputInt("Year: ");
        Vehicle v(IdGenerator::nextVehicleId(), customerId, reg, make, model, year);
        vehicleRepo.add(v);
        cout << "Vehicle registered with ID: " << v.id << "\n";
    }

    void issuePolicy() {
        cout << "\n--- Issue Insurance Policy ---\n";
        int customerId = Utility::inputInt("Customer ID: ");
        int vehicleId = Utility::inputInt("Vehicle ID: ");
        if (!customerExists(customerId) || !vehicleExists(vehicleId)) {
            cout << "Invalid customer or vehicle ID.\n";
            return;
        }
        string type = Utility::inputLine("Policy Type: ");
        double premium = Utility::inputDouble("Premium: ");
        double coverage = Utility::inputDouble("Coverage Amount: ");
        string start = Utility::inputLine("Start Date (YYYY-MM-DD): ");
        string end = Utility::inputLine("End Date (YYYY-MM-DD): ");
        Policy p(IdGenerator::nextPolicyId(), customerId, vehicleId, type, premium, coverage, start, end, "Active");
        policyRepo.add(p);
        cout << "Policy issued with ID: " << p.id << "\n";
    }

    void addStaff() {
        cout << "\n--- Add Staff ---\n";
        string name = Utility::inputLine("Name: ");
        cout << "Role should be Manager, Salesman, or Surveyor.\n";
        string role = Utility::inputLine("Role: ");
        string phone = Utility::inputLine("Phone: ");
        Staff s(IdGenerator::nextStaffId(), name, role, phone);
        staffRepo.add(s);
        cout << "Staff added with ID: " << s.id << "\n";
    }

    void addWorkshop() {
        cout << "\n--- Register Workshop ---\n";
        string name = Utility::inputLine("Workshop Name: ");
        string address = Utility::inputLine("Address: ");
        string phone = Utility::inputLine("Phone: ");
        Workshop w(IdGenerator::nextWorkshopId(), name, address, phone, true);
        workshopRepo.add(w);
        cout << "Workshop registered with ID: " << w.id << "\n";
    }

    void createClaim() {
        cout << "\n--- Create Claim ---\n";
        int policyId = Utility::inputInt("Policy ID: ");
        int customerId = Utility::inputInt("Customer ID: ");
        int vehicleId = Utility::inputInt("Vehicle ID: ");
        int workshopId = Utility::inputInt("Registered Workshop ID: ");
        if (!policyExists(policyId) || !customerExists(customerId) || !vehicleExists(vehicleId)) {
            cout << "Invalid policy, customer, or vehicle.\n";
            return;
        }
        if (!registeredWorkshopExists(workshopId)) {
            cout << "Vehicle can be repaired only at a registered workshop. Invalid workshop.\n";
            return;
        }
        string desc = Utility::inputLine("Damage Description: ");
        double amount = Utility::inputDouble("Estimated Amount: ");
        Claim c(IdGenerator::nextClaimId(), policyId, customerId, vehicleId, workshopId,
                Utility::today(), desc, amount, "Pending Inspection");
        claimRepo.add(c);
        cout << "Claim created with ID: " << c.id << "\n";
    }

    void submitInspection() {
        cout << "\n--- Submit Inspection Report ---\n";
        int claimId = Utility::inputInt("Claim ID: ");
        int surveyorId = Utility::inputInt("Surveyor ID: ");
        if (!claimExists(claimId)) {
            cout << "Claim not found.\n";
            return;
        }
        if (!surveyorExists(surveyorId)) {
            cout << "Surveyor not found.\n";
            return;
        }
        if (inspectionExistsForClaim(claimId)) {
            cout << "Inspection already exists for this claim.\n";
            return;
        }
        string report = Utility::inputLine("Inspection Report: ");
        double approvedAmount = Utility::inputDouble("Recommended Approved Amount: ");
        string recommendation = Utility::inputLine("Recommendation (Approve/Reject): ");
        Inspection i(IdGenerator::nextInspectionId(), claimId, surveyorId, Utility::today(), report, approvedAmount, recommendation);
        inspectionRepo.add(i);
        updateClaimStatus(claimId, "Inspected");
        cout << "Inspection report submitted with ID: " << i.id << "\n";
    }

    void approveOrRejectClaim() {
        cout << "\n--- Manager Claim Approval ---\n";
        int claimId = Utility::inputInt("Claim ID: ");
        if (!claimExists(claimId)) {
            cout << "Claim not found.\n";
            return;
        }
        if (!inspectionExistsForClaim(claimId)) {
            cout << "Manager cannot approve until surveyor submits inspection report.\n";
            return;
        }
        showInspectionForClaim(claimId);
        string decision = Utility::inputLine("Decision (Approved/Rejected): ");
        if (decision != "Approved" && decision != "Rejected") {
            cout << "Invalid decision.\n";
            return;
        }
        updateClaimStatus(claimId, decision);
        cout << "Claim status updated to " << decision << ".\n";
    }

    void updateClaimStatus(int claimId, const string& status) {
        vector<Claim> claims = claimRepo.getAll();
        for (Claim& c : claims) {
            if (c.id == claimId) {
                c.status = status;
                break;
            }
        }
        claimRepo.saveAll(claims);
    }

    void showAllCustomers() {
        vector<Customer> customers = customerRepo.getAll();
        cout << "\n--- Customers ---\n";
        cout << left << setw(6) << "ID" << setw(20) << "Name" << setw(15) << "Phone" << setw(25) << "Address" << setw(12) << "Reg Date" << "\n";
        for (const Customer& c : customers) {
            cout << left << setw(6) << c.id << setw(20) << c.name << setw(15) << c.phone << setw(25) << c.address << setw(12) << c.registrationDate << "\n";
        }
    }

    void showAllVehicles() {
        vector<Vehicle> vehicles = vehicleRepo.getAll();
        cout << "\n--- Vehicles ---\n";
        cout << left << setw(6) << "ID" << setw(10) << "CustID" << setw(16) << "RegNo" << setw(15) << "Make" << setw(15) << "Model" << setw(8) << "Year" << "\n";
        for (const Vehicle& v : vehicles) {
            cout << left << setw(6) << v.id << setw(10) << v.customerId << setw(16) << v.registrationNo << setw(15) << v.make << setw(15) << v.model << setw(8) << v.year << "\n";
        }
    }

    void showAllPolicies() {
        vector<Policy> policies = policyRepo.getAll();
        cout << "\n--- Policies ---\n";
        cout << left << setw(6) << "ID" << setw(8) << "Cust" << setw(8) << "Veh" << setw(15) << "Type" << setw(12) << "Premium" << setw(12) << "Coverage" << setw(12) << "Status" << "\n";
        for (const Policy& p : policies) {
            cout << left << setw(6) << p.id << setw(8) << p.customerId << setw(8) << p.vehicleId << setw(15) << p.type << setw(12) << p.premium << setw(12) << p.coverageAmount << setw(12) << p.status << "\n";
        }
    }

    void showAllClaims() {
        vector<Claim> claims = claimRepo.getAll();
        cout << "\n--- Claims ---\n";
        cout << left << setw(6) << "ID" << setw(8) << "Pol" << setw(8) << "Cust" << setw(8) << "Veh" << setw(8) << "Shop" << setw(12) << "Date" << setw(18) << "Amount" << setw(20) << "Status" << "\n";
        for (const Claim& c : claims) {
            cout << left << setw(6) << c.id << setw(8) << c.policyId << setw(8) << c.customerId << setw(8) << c.vehicleId << setw(8) << c.workshopId << setw(12) << c.claimDate << setw(18) << c.estimatedAmount << setw(20) << c.status << "\n";
        }
    }

    void showAllWorkshops() {
        vector<Workshop> workshops = workshopRepo.getAll();
        cout << "\n--- Registered Workshops ---\n";
        cout << left << setw(6) << "ID" << setw(25) << "Name" << setw(25) << "Address" << setw(15) << "Phone" << setw(12) << "Registered" << "\n";
        for (const Workshop& w : workshops) {
            cout << left << setw(6) << w.id << setw(25) << w.name << setw(25) << w.address << setw(15) << w.phone << setw(12) << (w.registered ? "Yes" : "No") << "\n";
        }
    }

    void showAllStaff() {
        vector<Staff> staff = staffRepo.getAll();
        cout << "\n--- Staff ---\n";
        cout << left << setw(6) << "ID" << setw(20) << "Name" << setw(15) << "Role" << setw(15) << "Phone" << "\n";
        for (const Staff& s : staff) {
            cout << left << setw(6) << s.id << setw(20) << s.name << setw(15) << s.role << setw(15) << s.phone << "\n";
        }
    }

    void showInspectionForClaim(int claimId) {
        vector<Inspection> inspections = inspectionRepo.getAll();
        cout << "\n--- Inspection Report for Claim " << claimId << " ---\n";
        for (const Inspection& i : inspections) {
            if (i.claimId == claimId) {
                cout << "Inspection ID: " << i.id << "\n";
                cout << "Surveyor ID: " << i.surveyorId << "\n";
                cout << "Date: " << i.inspectionDate << "\n";
                cout << "Report: " << i.reportText << "\n";
                cout << "Approved Amount: " << i.approvedAmount << "\n";
                cout << "Recommendation: " << i.recommendation << "\n";
                return;
            }
        }
        cout << "No inspection report found.\n";
    }

    void reportNewCustomersByMonth() {
        string month = Utility::inputLine("Enter month (YYYY-MM): ");
        vector<Customer> customers = customerRepo.getAll();
        cout << "\n--- New Customers in " << month << " ---\n";
        for (const Customer& c : customers) {
            if (Utility::monthOf(c.registrationDate) == month) {
                cout << c.id << " | " << c.name << " | " << c.phone << " | " << c.registrationDate << "\n";
            }
        }
    }

    void reportPendingClaims() {
        vector<Claim> claims = claimRepo.getAll();
        cout << "\n--- Pending Claims ---\n";
        for (const Claim& c : claims) {
            if (c.status != "Approved" && c.status != "Rejected") {
                cout << "Claim ID: " << c.id << ", Customer ID: " << c.customerId
                     << ", Vehicle ID: " << c.vehicleId << ", Status: " << c.status << "\n";
            }
        }
    }

    void reportAllInspections() {
        vector<Inspection> inspections = inspectionRepo.getAll();
        cout << "\n--- Inspection Reports ---\n";
        for (const Inspection& i : inspections) {
            cout << "Inspection ID: " << i.id << ", Claim ID: " << i.claimId
                 << ", Surveyor ID: " << i.surveyorId << ", Date: " << i.inspectionDate
                 << ", Recommendation: " << i.recommendation << ", Amount: " << i.approvedAmount << "\n";
        }
    }

    void reportCustomerClaimHistory() {
        int customerId = Utility::inputInt("Customer ID: ");
        vector<Claim> claims = claimRepo.getAll();
        cout << "\n--- Previous Claims for Customer " << customerId << " ---\n";
        for (const Claim& c : claims) {
            if (c.customerId == customerId) {
                cout << "Claim ID: " << c.id << ", Policy ID: " << c.policyId
                     << ", Vehicle ID: " << c.vehicleId << ", Date: " << c.claimDate
                     << ", Amount: " << c.estimatedAmount << ", Status: " << c.status << "\n";
            }
        }
    }
};

class Application {
private:
    InsuranceService service;

    void masterDataMenu() {
        while (true) {
            cout << "\n========== Master Data Menu ==========" << "\n";
            cout << "1. Register Customer\n";
            cout << "2. Register Vehicle\n";
            cout << "3. Issue Policy\n";
            cout << "4. Add Staff\n";
            cout << "5. Register Workshop\n";
            cout << "6. View Customers\n";
            cout << "7. View Vehicles\n";
            cout << "8. View Policies\n";
            cout << "9. View Staff\n";
            cout << "10. View Workshops\n";
            cout << "0. Back\n";
            int choice = Utility::inputInt("Choice: ");
            switch (choice) {
                case 1: service.addCustomer(); break;
                case 2: service.addVehicle(); break;
                case 3: service.issuePolicy(); break;
                case 4: service.addStaff(); break;
                case 5: service.addWorkshop(); break;
                case 6: service.showAllCustomers(); break;
                case 7: service.showAllVehicles(); break;
                case 8: service.showAllPolicies(); break;
                case 9: service.showAllStaff(); break;
                case 10: service.showAllWorkshops(); break;
                case 0: return;
                default: cout << "Invalid choice.\n";
            }
            Utility::pause();
        }
    }

    void claimMenu() {
        while (true) {
            cout << "\n========== Claims Menu ==========" << "\n";
            cout << "1. Create Claim\n";
            cout << "2. Submit Inspection Report\n";
            cout << "3. Approve/Reject Claim\n";
            cout << "4. View All Claims\n";
            cout << "5. View Inspection for Claim\n";
            cout << "0. Back\n";
            int choice = Utility::inputInt("Choice: ");
            switch (choice) {
                case 1: service.createClaim(); break;
                case 2: service.submitInspection(); break;
                case 3: service.approveOrRejectClaim(); break;
                case 4: service.showAllClaims(); break;
                case 5: {
                    int claimId = Utility::inputInt("Claim ID: ");
                    service.showInspectionForClaim(claimId);
                    break;
                }
                case 0: return;
                default: cout << "Invalid choice.\n";
            }
            Utility::pause();
        }
    }

    void reportMenu() {
        while (true) {
            cout << "\n========== Reports Menu ==========" << "\n";
            cout << "1. New Customers Won in a Month\n";
            cout << "2. Pending Claims\n";
            cout << "3. Inspection Reports\n";
            cout << "4. Previous Claims by Customer\n";
            cout << "0. Back\n";
            int choice = Utility::inputInt("Choice: ");
            switch (choice) {
                case 1: service.reportNewCustomersByMonth(); break;
                case 2: service.reportPendingClaims(); break;
                case 3: service.reportAllInspections(); break;
                case 4: service.reportCustomerClaimHistory(); break;
                case 0: return;
                default: cout << "Invalid choice.\n";
            }
            Utility::pause();
        }
    }

public:
    void run() {
        while (true) {
            cout << "\n============================================\n";
            cout << " Automobile Insurance Information System\n";
            cout << "============================================\n";
            cout << "1. Master Data Operations\n";
            cout << "2. Claim and Inspection Operations\n";
            cout << "3. Manager Reports\n";
            cout << "0. Exit\n";
            int choice = Utility::inputInt("Choice: ");
            switch (choice) {
                case 1: masterDataMenu(); break;
                case 2: claimMenu(); break;
                case 3: reportMenu(); break;
                case 0: cout << "Goodbye!\n"; return;
                default: cout << "Invalid choice.\n";
            }
        }
    }
};

void createDataFolderAndSeedNotice() {
    // The actual data files are shipped in the data folder.
    // This function exists to keep startup simple and portable.
}

int main() {
    createDataFolderAndSeedNotice();
    Application app;
    app.run();
    return 0;
}
