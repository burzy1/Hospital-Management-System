#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;
//------------------ Appointment Class ------------------//
class Appointment
{
private:
    int patientID;
    int doctorID;
    string date;
    string time;
public:
    Appointment();
    int GetPatientID();
    int GetDoctorID();
    bool Create_Appointment();
    void Show_Appointment();
    void SaveToFile(ofstream &file) const;
    void LoadFromFile(ifstream &file);
};
void SaveAppointmentsToFile(const vector<Appointment> &appointments);
void LoadAppointmentsFromFile(vector<Appointment> &appointments);


