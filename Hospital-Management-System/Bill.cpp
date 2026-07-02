#include "Bill.h"
int Bill::NextID = 1; 
Bill::Bill()
{
    billID = 0;
    patientID = 0;
    doctorFee = 0.0;
    medicineCost = 0.0;
    totalAmount = 0.0;
    status = "Unpaid";
}

string Bill::GetStatus()
{
    return status;
}

double Bill::GetTotalAmount()
{
    return totalAmount;
}
int Bill::GetBillID()
{
    return billID;
}
bool Bill::CreateBill()
{
    cout << "\n====================================" << endl;
    cout << "          CREATE BILL               " << endl;
    cout << "====================================" << endl;
    cout << "Enter Patient ID: ";
    cin >> patientID;
    if (patientID <= 0)
    {
        cout << "  [!] Invalid! Patient ID must be a positive integer." << endl;
        return false;
    }
    cout<<"Enter Doctor Fee: ";
    cin >> doctorFee;
    if (doctorFee < 0)
    {
        cout << "  [!] Invalid! Doctor fee cannot be negative." << endl;
        return false;
    }
    cout << "Enter Medicine Cost: ";
    cin >> medicineCost;
    if (medicineCost < 0)
    {
        cout << "  [!] Invalid! Medicine cost cannot be negative." << endl;
        return false;
    }
    totalAmount = doctorFee + medicineCost;
    
    cout<<"Enter Status (Paid/Unpaid): ";
    cin >> status;
    if (status != "Paid" && status != "Unpaid")
    {
        cout << "  [!] Invalid! Status must be 'Paid' or 'Unpaid'." << endl;
        return false;
    }

    cout<<"Enter Prescription ID (or 0 if none): ";
    cin >> prescriptionID;
    if (prescriptionID < 0)
    {
        cout << "  [!] Invalid! Prescription ID cannot be negative." << endl;
        return false;
    }
    cout << "\n====================================" << endl;
    cout<< "  [✓] Bill Created Successfully!     " << endl;
    cout << "  Total Amount: $" << totalAmount << endl;
    return true;
}
void Bill::ShowBill()
{
    cout << "\n====================================" << endl;
    cout << "          BILL DETAILS               " << endl;
    cout << "====================================" << endl;
    cout << "  Bill ID      : " << billID << endl;
    cout << "  Patient ID   : " << patientID << endl;
    cout << "  Doctor Fee   : $" << doctorFee << endl;
    cout << "  Medicine Cost: $" << medicineCost << endl;
    cout << "  Total Amount : $" << totalAmount << endl;
    cout << "  Payment Status       : " << status << endl;
    cout << "  Prescription ID      : " << prescriptionID << endl;
    cout << "====================================" << endl;
}
void Bill::SaveToFile(ofstream &file) const
{
    file << billID << endl;
    file << patientID << endl;
    file << doctorFee << endl;
    file << medicineCost << endl;
    file << totalAmount << endl;
    file << status << endl;
    file << prescriptionID << endl;
}
void Bill::LoadFromFile(ifstream &file)
{
    file >> billID;
    file >> patientID;
    file >> doctorFee;
    file >> medicineCost;
    file >> totalAmount;
    file >> status;
    file >> prescriptionID;
    if (billID >= NextID)
        NextID = billID + 1;
}
void SaveBillsToFile(const vector<Bill> &bills)
{
    ofstream file("bills.txt");
    if (!file)
    {
        cout << "\n  [!] Error opening file for writing!" << endl;
        return;
    }
    file << bills.size() << endl;
    for (int i = 0; i < (int)bills.size(); i++)    {
        bills[i].SaveToFile(file);
    }
    file.close();
    cout << "\n  [✓] Bills saved to file successfully!" << endl;
}
void LoadBillsFromFile(vector<Bill> &bills)
{
    ifstream file("bills.txt");
    if (!file)
    {
        cout << "\n  [!] Error opening file for reading!" << endl;
        return;
    }
    int size;
    file >> size;
    file.ignore();
    bills.clear();
    for (int i = 0; i < size; i++)
    {
        Bill bill;
        bill.LoadFromFile(file);
        bills.push_back(bill);
    }
    file.close();
    cout << "\n  [✓] Bills loaded from file successfully!" << endl;
}