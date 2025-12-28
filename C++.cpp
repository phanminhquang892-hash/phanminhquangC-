#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>

using namespace std;

class Employee {
private:
    int id;
    string name;
    float salary;

public:
    Employee() {
        id = 0;
        salary = 0;
    }

    void input(int id) {
        this->id = id;

        cout << "Nhap ten nhan vien: ";
        getline(cin, name);
        while (name == "") {
            cout << "Ten khong duoc de trong. Nhap lai: ";
            getline(cin, name);
        }

        string s;
        cout << "Nhap luong: ";
        getline(cin, s);
        while (s == "" || !(stringstream(s) >> salary) || salary <= 0) {
            cout << "Luong khong duoc de trong, phai la so va > 0. Nhap lai: ";
            getline(cin, s);
        }
    }

    void printInfo() {
        cout << "ID: " << id
             << " - Ten: " << name
             << " - Luong: " << fixed << setprecision(0) << salary << endl;
    }

    int getId() {
        return id;
    }

    void setSalary(float salary) {
        this->salary = salary;
    }
};

class EmployeeManager {
private:
    vector<Employee> list;
    int nextId;

public:
    EmployeeManager() {
        nextId = 3001;
    }

    void addEmployee() {
        Employee emp;
        emp.input(nextId);
        list.push_back(emp);
        cout << "Them nhan vien thanh cong!\n";
        nextId++;
    }

    void showAll() {
        if (list.size() == 0) {
            cout << "Danh sach nhan vien rong!\n";
            return;
        }

        for (int i = 0; i < list.size(); i++) {
            list[i].printInfo();
        }
    }

    void updateSalaryById() {
        if (list.size() == 0) {
            cout << "Danh sach rong!\n";
            return;
        }

        string s;
        int id;
        cout << "Nhap ID can cap nhat: ";
        getline(cin, s);
        while (s == "" || !(stringstream(s) >> id)) {
            cout << "ID khong duoc de trong va phai la so. Nhap lai: ";
            getline(cin, s);
        }

        for (int i = 0; i < list.size(); i++) {
            if (list[i].getId() == id) {
                float newSalary;
                cout << "Nhap luong moi: ";
                getline(cin, s);
                while (s == "" || !(stringstream(s) >> newSalary) || newSalary <= 0) {
                    cout << "Luong khong duoc de trong, phai la so va > 0. Nhap lai: ";
                    getline(cin, s);
                }
                list[i].setSalary(newSalary);
                cout << "Cap nhat luong thanh cong!\n";
                return;
            }
        }

        cout << "Khong tim thay nhan vien!\n";
    }

    void deleteById() {
        if (list.size() == 0) {
            cout << "Danh sach rong!\n";
            return;
        }

        string s;
        int id;
        cout << "Nhap ID can xoa: ";
        getline(cin, s);
        while (s == "" || !(stringstream(s) >> id)) {
            cout << "ID khong duoc de trong va phai la so. Nhap lai: ";
            getline(cin, s);
        }

        for (int i = 0; i < list.size(); i++) {
            if (list[i].getId() == id) {
                list.erase(list.begin() + i);
                cout << "Xoa nhan vien thanh cong!\n";
                return;
            }
        }

        cout << "Khong tim thay nhan vien!\n";
    }

    void menu() {
        string input;
        int choice;

        do {
            cout << "\n----- MENU -----\n";
            cout << "1. Them nhan vien\n";
            cout << "2. Hien thi danh sach\n";
            cout << "3. Cap nhat luong\n";
            cout << "4. Xoa nhan vien\n";
            cout << "5. Thoat\n";
            cout << "----------------\n";
            cout << "Chon chuc nang (1-5): ";

            getline(cin, input);
            while (input == "" ||
                   !(stringstream(input) >> choice) ||
                   choice < 1 || choice > 5) {
                cout << "Chuc nang khong duoc de trong va phai tu 1 den 5. Nhap lai: ";
                getline(cin, input);
            }

            switch (choice) {
                case 1: {
                    addEmployee();
                    break;
                }
                case 2: {
                    showAll();
                    break;
                }
                case 3: {
                    updateSalaryById();
                    break;
                }
                case 4: {
                    deleteById();
                    break;
                }
                case 5: {
                    cout << "Thoat chuong trinh.\n";
                    break;
                }
            }
        } while (choice != 5);
    }
};

int main() {
    EmployeeManager manager;
    manager.menu();
    return 0;
}

