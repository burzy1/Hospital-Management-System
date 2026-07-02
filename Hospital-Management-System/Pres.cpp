#include "Pres.h"
#include "Pat.h"
#include "Doc.h"
int Prescription::NextID = 1;
Prescription::Prescription(bool laoding)
{
    if (!laoding)
        {
            prescriptionID = NextID++;
        }
        else
        {
            prescriptionID = 0;
            patientID = 0;
            doctorID = 0;
            medicines = "";
            notes = "";
            date = "";
        }
}
int Prescription::GetPatientID()
{
    return patientID;
}
int Prescription::GetDoctorID()
{
    return doctorID;
}
bool Prescription::Add_Prescription()
{
     cout << "\n==========================================" << endl;
        cout << "         CREATE NEW PRESCRIPTION           " << endl;
        cout << "===========================================" << endl;
        cout << "Enter Patient ID: ";
        cin >> patientID;
        if (patientID <= 0)
        {
            cout << "  [!] Invalid! Patient ID must be a positive integer." << endl;
            return false;
        }

        if (patientID < 1001 || patientID >= Patient::GetNextID())
        {
            cout << "  [!] Patient ID " << patientID << " does not exist." << endl;
            return false;
        }

        cout << "Enter Doctor ID: ";
        cin >> doctorID;
        if (doctorID <= 0)
        {
            cout << "  [!] Invalid! Doctor ID must be a positive integer." << endl;
            return false;
        }

        if (doctorID < 2001 || doctorID >= Doctor::GetNextID())
        {
            cout << "  [!] Doctor ID " << doctorID << " does not exist." << endl;
            return false;
        }
        cin.ignore();
        cout << "Enter Medicines Prescribed: ";
        getline(cin, medicines);
        while (medicines.empty())
        {
            cout << "Invalid! Medicines cannot be empty. Try again: ";
            getline(cin, medicines);
        }
        cout << "Enter Additional Notes: ";
        getline(cin, notes);
        cout << "Enter Prescription Date (YYYY-MM-DD): ";
        getline(cin, date);
        cout << "\n==========================================" << endl;
        cout << "  [✓] Prescription Created Successfully!   " << endl;
        cout << "===========================================" << endl;
        return true;
}
void Prescription::Show_Prescription()
{
    cout << "\n==========================================" << endl;
    cout << "         PRESCRIPTION DETAILS              " << endl;
    cout << "===========================================" << endl;
    cout << "  Prescription ID : " << prescriptionID << endl;
    cout << "  Patient ID      : " << patientID << endl;
    cout << "  Doctor ID       : " << doctorID << endl;
    cout << "  Medicines       : " << medicines << endl;
    cout << "  Additional Notes: " << notes << endl;
    cout << "  Date            : " << date << endl;
    cout << "===========================================" << endl;
};
void Prescription::SaveToFile(ofstream &file) const
{
    file << prescriptionID << endl;
    file << patientID << endl;
    file << doctorID << endl;
    file << medicines << endl;
    file << notes << endl;
    file << date << endl;
};  
void Prescription::LoadFromFile(ifstream &file)
{
        file >> prescriptionID;
        file >> patientID;
        file >> doctorID;
        file.ignore();
        getline(file, medicines);
        getline(file, notes);
        getline(file, date);
        if (prescriptionID >= NextID)
            NextID = prescriptionID + 1;
}
void SavePrescriptionsToFile(const vector<Prescription> &prescriptions)
{
    ofstream file("prescriptions.txt");
    if (!file)
    {
        cout << "\n [!] Error! Could not save data." << endl;
        return;
    }
    file << prescriptions.size() << endl;
    for (int i = 0; i < (int)prescriptions.size(); i++)
    {
        prescriptions[i].SaveToFile(file);
    }
    file.close();
    cout << "\n  [✓] Prescriptions saved to file successfully!" << endl;
}
void LoadPrescriptionsFromFile(vector<Prescription> &prescriptions)
{
     ifstream file("prescriptions.txt");
    if (!file)
    {
        cout << "\n  [!] No existing data file found. Starting with an empty prescription list." << endl;
        return;
    }
    int count;
    file >> count;
    file.ignore();
    for (int i = 0; i < count; i++)
    {
        Prescription p(true);
        p.LoadFromFile(file);
        if (p.GetPatientID() < 1001 || p.GetPatientID() >= Patient::GetNextID())
        {
            cout << "  [!] Skipping prescription - patient ID is no longer valid: " << p.GetPatientID() << endl;
            continue;
        }
        if (p.GetDoctorID() < 2001 || p.GetDoctorID() >= Doctor::GetNextID())
        {
            cout << "  [!] Skipping prescription - doctor ID is no longer valid: " << p.GetDoctorID() << endl;
            continue;
        }
        prescriptions.push_back(p);
    }
    file.close();
    cout << "\n  [✓] " << count << " prescription(s) loaded from file." << endl;
}
