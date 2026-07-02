#include "App.h"
#include "Pat.h"
#include "Doc.h"
Appointment::Appointment()
{
    patientID = 0;
    doctorID = 0;
    date = "";
    time = "";
}
int Appointment::GetPatientID()
{
    return patientID;
}
int Appointment::GetDoctorID()
{
    return doctorID;
}
bool Appointment::Create_Appointment()
{
    cout << "\n==========================================" << endl;
        cout << "         CREATE NEW APPOINTMENT            " << endl;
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
        cout << "Enter Appointment Date (YYYY-MM-DD): ";
        getline(cin, date);
        cout << "Enter Appointment Time (HH:MM): ";
        getline(cin, time);
        cout << "\n==========================================" << endl;
        cout << "  [✓] Appointment Created Successfully!   " << endl;
        cout << "===========================================" << endl;
        return true;
}
void Appointment::Show_Appointment()
{
    cout << "\n==========================================" << endl;
        cout << "         APPOINTMENT DETAILS              " << endl;
        cout << "===========================================" << endl;
        cout << "  Patient ID : " << patientID << endl;
        cout << "  Doctor ID  : " << doctorID << endl;
        cout << "  Date       : " << date << endl;
        cout << "  Time       : " << time << endl;
        cout << "==========================================" << endl;
}
void Appointment::SaveToFile(ofstream &file) const
{
    file << patientID << endl;
    file << doctorID << endl;
    file << date << endl;
    file << time << endl;
}
void Appointment::LoadFromFile(ifstream &file)
{
    file >> patientID;
    file >> doctorID;
    file.ignore();
    getline(file, date);
    getline(file, time);
}
void SaveAppointmentsToFile(const vector<Appointment> &appointments)
{
     ofstream file("Appointments.txt");
    if (!file)
    {
        cout << "\n [!] Error! Could not save data." << endl;
        return;
    }
    file << appointments.size() << endl;
    for (int i = 0; i < (int)appointments.size(); i++)
    {
        appointments[i].SaveToFile(file);
    }
    file.close();
    cout << "\n  [✓] Appointments saved to file successfully!" << endl;
}
void LoadAppointmentsFromFile(vector<Appointment> &appointments)
{
    
    ifstream file("Appointments.txt");
    if (!file)
    {
        cout << "\n  [!] No existing data file found. Starting with an empty appointment list." << endl;
        return;
    }
    int count;
    file >> count;
    file.ignore();
    for (int i = 0; i < count; i++)
    {
        Appointment a;
        a.LoadFromFile(file);
        if (a.GetPatientID() < 1001 || a.GetPatientID() >= Patient::GetNextID())
        {
            cout << "  [!] Skipping appointment - patient ID is no longer valid: " << a.GetPatientID() << endl;
            continue;
        }
        if (a.GetDoctorID() < 2001 || a.GetDoctorID() >= Doctor::GetNextID())
        {
            cout << "  [!] Skipping appointment - doctor ID is no longer valid: " << a.GetDoctorID() << endl;
            continue;
        }
        appointments.push_back(a);
    }
    file.close();
    cout << "\n  [✓] " << count << " appointment(s) loaded from file." << endl;;
}