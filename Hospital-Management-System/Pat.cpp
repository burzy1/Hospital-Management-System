#include "Pat.h"
int Patient::NextID = 1001; 
//------------------ Patient Class ------------------//
 Patient::Patient()
    {
        ID = NextID++;
        Name = "";
        Age = 0.0;
        Disease = "";
    }
    Patient::Patient(bool loading)
    {
        if (!loading)
            ID = NextID++;
        else
            ID = 0;
        Name = "";
        Age = 0.0;
        Disease = "";
    }
     int Patient::GetNextID()
    {
        return NextID;
    }
    int Patient::getID()
    {
        return ID;
    }

    void Patient::AddDetailed()
    {
        cout << "\n=======================================" << endl;
        cout << "         ADD NEW PATIENT                 " << endl;
        cout << "=========================================" << endl;
        cout << "Enter Patient Name: ";
        getline(cin, Name);
        while (Name.empty())
        {
            cout << "Invalid! Name cannot be empty. Try again: ";
            getline(cin, Name);
        }
        cout << "Enter Patient Disease: ";
        getline(cin, Disease);
        while (Disease.empty())
        {
            cout << "Invalid! Disease cannot be empty. Try Again: ";
            getline(cin, Disease);
        }
        cout << "Enter Patient Age: ";
        cin >> Age;
        while (Age <= 0 || Age > 120)
        {
            cout << "Invalid Age! Age must be between 1-120. Try Again: ";
            cin >> Age;
        }
        cout << "\n=====================================" << endl;
        cout << "  [✓] Patient Registered! ID : " << ID << endl;
        cout << "========================================" << endl;
    }

    void Patient::ShowDetailed()
    {
        cout << "\n======================================" << endl;
        cout << "         PATIENT DETAILED RECORD        " << endl;
        cout << "========================================" << endl;
        cout << "  ID       : " << ID << endl;
        cout << "  Name     : " << Name << endl;
        cout << "  Age      : " << Age << endl;
        cout << "  Disease  : " << Disease << endl;
        cout << "========================================" << endl;
    }

    void Patient::UpdateDetailed()
    {
        char choice;
        string newName;
        double newAge;
        string newDisease;

        cout << "\n=======================================" << endl;
        cout << "         UPDATE PATIENT RECORD           " << endl;
        cout << "=========================================" << endl;

        // -------- Name --------
        cout << "  Update Name?  (y/n): ";
        cin >> choice;
        cin.ignore();
        if (choice == 'y' || choice == 'Y')
        {
            cout << "  Enter new Name: ";
            getline(cin, newName);
            if (newName.empty())
                cout << "  [!] Invalid! Name cannot be empty." << endl;
            else
            {
                Name = newName;
                cout << "  [✓] Name updated successfully!" << endl;
            }
        }

        // -------- Age --------
        cout << "  Update Age?  (y/n): ";
        cin >> choice;
        cin.ignore();
        if (choice == 'y' || choice == 'Y')
        {
            cout << "  Enter new Age: ";
            cin >> newAge;
            if (newAge <= 0 || newAge > 120)
                cout << "  [!] Invalid! Age must be between 1 and 120." << endl;
            else
            {
                Age = newAge;
                cout << "  [✓] Age updated successfully!" << endl;
            }
        }

        // -------- Disease --------
        cout << "  Update Disease?  (y/n): ";
        cin >> choice;
        cin.ignore();
        if (choice == 'y' || choice == 'Y')
        {
            cout << "  Enter new Disease: ";
            getline(cin, newDisease);

            if (newDisease.empty())
                cout << "  [!] Invalid! Disease cannot be empty." << endl;
            else
            {
                Disease = newDisease;
                cout << "  [✓] Disease updated successfully!" << endl;
            }
        }

        cout << "========================================" << endl;
        cout << "     RECORD UPDATE COMPLETED!           " << endl;
        cout << "========================================" << endl;
    }
    bool Patient::matchID(int id)
    {
        return (id == ID);
    }
    void Patient::DisplayFound()
    {

        cout << "\n=======================================" << endl;
        cout << "         PATIENT FOUND!                  " << endl;
        cout << "======================================== " << endl;
        cout << "  ID       : " << ID << endl;
        cout << "  Name     : " << Name << endl;
        cout << "  Age      : " << Age << endl;
        cout << "  Disease  : " << Disease << endl;
        cout << "======================================== " << endl;
    }

    bool Patient::SearchPatient(string name)
    {
        if (name == Name)
        {
            cout << "\n========================================" << endl;
            cout << "         PATIENT FOUND!                   " << endl;
            cout << "========================================  " << endl;
            cout << "  ID       : " << ID << endl;
            cout << "  Name     : " << Name << endl;
            cout << "  Age      : " << Age << endl;
            cout << "  Disease  : " << Disease << endl;
            cout << "========================================  " << endl;
            return true;
        }
        return false;
    }

    void Patient::DisplayShortInfo()
    {
        cout << "\n========================================" << endl;
        cout << "         PATIENT SHORT INFO               " << endl;
        cout << "==========================================" << endl;
        cout << "  ID       : " << ID << endl;
        cout << "  Name     : " << Name << endl;
        cout << "===========================================" << endl;
    }

    void Patient::SaveToFile(ofstream &file) const
    {
        file << ID << endl;
        file << Name << endl;
        file << Age << endl;
        file << Disease << endl;
    }
    void Patient::LoadFromFile(ifstream &file)
    {
        file >> ID;
        file.ignore();
        getline(file, Name);
        file >> Age;
        file.ignore();
        getline(file, Disease);

        if (ID >= NextID)
            NextID = ID + 1;
    }
void SavePatientsToFile(const vector<Patient> &patients)
{
    ofstream file("patients.txt");
    if (!file)
    {
        cout << "\n [!] Error! Could not save data." << endl;
        return;
    }
    file << patients.size() << endl;
    for (int i = 0; i < (int)patients.size(); i++)
    {
        patients[i].SaveToFile(file);
    }
    file.close();
    cout << "\n  [✓] Patients saved to file successfully!" << endl;
}
void LoadPatientsFromFile(vector<Patient> &patients)
{
    ifstream file("patients.txt");
    if (!file)
    {
        cout << "\n  [!] No existing data file found. Starting with an empty patient list." << endl;
        return;
    }
    int count;
    file >> count;
    file.ignore();
    for (int i = 0; i < count; i++)
    {
        Patient p(true);
        p.LoadFromFile(file);
        patients.push_back(p);
    }
    file.close();
    cout << "\n  [✓] " << count << " patient(s) loaded from file." << endl;
}
