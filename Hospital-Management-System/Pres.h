#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;
//------------------ Prescription  Class ------------------//
class Prescription
{   
private:
    int prescriptionID;
    int patientID;
    int doctorID;
    string medicines;
    string notes;
    string date;
    static int NextID;
public:
    Prescription(bool laoding);
    int GetPatientID();
    int GetDoctorID();
    bool Add_Prescription();
    void Show_Prescription();
    void SaveToFile(ofstream &file) const;
    void LoadFromFile(ifstream &file);
};
void LoadPrescriptionsFromFile(vector<Prescription> &prescriptions);
void SavePrescriptionsToFile(const vector<Prescription> &prescriptions);
