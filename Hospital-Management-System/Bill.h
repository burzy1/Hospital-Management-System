#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;
//------------------ Bill Class ------------------//
class Bill
{
private:
    int billID;
    int patientID;
    double doctorFee;
    double medicineCost;
    double totalAmount;
    string status;
    int prescriptionID;
    static int NextID;
public:
    Bill();
    bool CreateBill();
    void ShowBill();
    string GetStatus();
    double GetTotalAmount();
    int GetBillID();
    
    void SaveToFile(ofstream &file) const;
    void LoadFromFile(ifstream &file);
};
void SaveBillsToFile(const vector<Bill> &bills);
void LoadBillsFromFile(vector<Bill> &bills);