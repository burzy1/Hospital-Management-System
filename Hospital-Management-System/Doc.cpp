#include "Doc.h"
#include "Pat.h"
int Doctor::NextID = 2001;

Doctor::Doctor(bool Loading)
{
    if (!Loading)
        ID = NextID++;
    else
        ID = 0;
    Name = "";
    Specialization = "";
    Experience = 0;
}
int Doctor::GetNextID()
{
    return NextID;
}
void Doctor::Add_Doctor()
{
    cout << "\n==========================================" << endl;
    cout << "         ADD NEW DOCTOR                   " << endl;
    cout << "===========================================" << endl;
    cout << "Enter Doctor Name: ";
    getline(cin, Name);
    while (Name.empty())
    {
        cout << "Invalid! Name cannot be empty. Try again: ";
        getline(cin, Name);
    }
    cout << "Enter Doctor Specialization: ";
    getline(cin, Specialization);
    while (Specialization.empty())
    {
        cout << "Invalid! Specialization cannot be empty. Try Again: ";
        getline(cin, Specialization);
    }
    cout << "Enter Doctor Experience (years): ";
    cin >> Experience;
    while (Experience < 0 || Experience > 60)
    {
        cout << "Invalid Experience! Must be between 0-60 years. Try Again: ";
        cin >> Experience;
    }
    cout << "\n==========================================" << endl;
    cout << "  [✓] Doctor Registered! ID : " << ID << endl;
    cout << "===========================================" << endl;
}
void Doctor::Show_Doctor()
{
    cout << "\n==========================================" << endl;
    cout << "         DOCTOR DETAILED RECORD           " << endl;
    cout << "===========================================" << endl;
    cout << "  ID             : " << ID << endl;
    cout << "  Name           : " << Name << endl;
    cout << "  Specialization : " << Specialization << endl;
    cout << "  Experience     : " << Experience << " years" << endl;
    cout << "===========================================" << endl;
}
void Doctor::display_short_info()
{
    cout << "\n==========================================" << endl;
    cout << "         DOCTOR SHORT INFO                " << endl;
    cout << "===========================================" << endl;
    cout << "  ID             : " << ID << endl;
    cout << "  Name           : " << Name << endl;
    cout << "===========================================" << endl;
}
void Doctor::Update_Doctor()
{
    char choice;
    string newName;
    string newSpecialization;
    int newExperience;

    cout << "\n==========================================" << endl;
    cout << "         UPDATE DOCTOR RECORD             " << endl;
    cout << "===========================================" << endl;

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

    // -------- Specialization --------
    cout << "  Update Specialization?  (y/n): ";
    cin >> choice;
    cin.ignore();
    if (choice == 'y' || choice == 'Y')
    {
        cout << "  Enter new Specialization: ";
        getline(cin, newSpecialization);
        if (newSpecialization.empty())
            cout << "  [!] Invalid! Specialization cannot be empty." << endl;
        else
        {
            Specialization = newSpecialization;
            cout << "  [✓] Specialization updated successfully!" << endl;
        }
    }

    // -------- Experience --------
    cout << "  Update Experience?  (y/n): ";
    cin >> choice;
    cin.ignore();
    if (choice == 'y' || choice == 'Y')
    {
        cout << "  Enter new Experience (years): ";
        cin >> newExperience;
        if (newExperience < 0 || newExperience > 60)
            cout << "  [!] Invalid! Experience must be between 0 and 60 years." << endl;
        else
        {
            Experience = newExperience;
            cout << "  [✓] Experience updated successfully!" << endl;
        }
    }

    cout << "==========================================" << endl;
    cout << "     RECORD UPDATE COMPLETED!             " << endl;
    cout << "==========================================" << endl;
    cin.ignore();
}
bool Doctor::matchID(int id)
{
    if (id == ID)
    {
        Show_Doctor();
        return true;
    }
    return false;
}
bool Doctor::Get_ID(int id)
{
    return (id == ID);
};
bool Doctor::searchbyName(string name)
{
    if (name == Name)
    {
        Show_Doctor();
        return true;
    }
    return false;
}
void Doctor::SaveToFile(ofstream &file) const
{
    file << ID << endl;
    file << Name << endl;
    file << Specialization << endl;
    file << Experience << endl;
}
void Doctor::LoadFromFile(ifstream &file)
{
    file >> ID;
    file.ignore();
    getline(file, Name);
    getline(file, Specialization);
    file >> Experience;
    file.ignore();

    if (ID >= NextID)
        NextID = ID + 1;
}
void SaveDoctorsToFile(const vector<Doctor> &doctors)
{
    ofstream file("Doctors.txt");
    if (!file)
    {
        cout << "\n [!] Error! Could not save data." << endl;
        return;
    }
    file << doctors.size() << endl;
    for (int i = 0; i < (int)doctors.size(); i++)
    {
        doctors[i].SaveToFile(file);
    }
    file.close();
    cout << "\n  [✓] Doctors saved to file successfully!" << endl;
}
void LoadDoctorsFromFile(vector<Doctor> &doctors)
{
    ifstream file("Doctors.txt");
    if (!file)
    {
        cout << "\n  [!] No existing data file found. Starting with an empty doctor list." << endl;
        return;
    }
    int count;
    file >> count;
    file.ignore();
    for (int i = 0; i < count; i++)
    {
        Doctor d(true);
        d.LoadFromFile(file);
        doctors.push_back(d);
    }
    file.close();
    cout << "\n  [✓] " << count << " doctor(s) loaded from file." << endl;
}