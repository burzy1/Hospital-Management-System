#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;
//------------------ Patient Class ------------------//
class Patient
{
private:
    int ID;
    string Name;
    string Disease;
    double Age;
    static int NextID;
public:
    Patient();
    Patient(bool loading);
    static int GetNextID();
    int getID();
    void AddDetailed();
    void ShowDetailed();
    void UpdateDetailed();
    bool matchID(int id);
    void DisplayFound();
    bool SearchPatient(string name);
    void DisplayShortInfo();
    void SaveToFile(ofstream &file) const;
    void LoadFromFile(ifstream &file);
    
};
void SavePatientsToFile(const vector<Patient> &patients);
void LoadPatientsFromFile(vector<Patient> &patients);
