#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;
//------------------ Doctor Class ------------------//
class Doctor
{
private:
    int ID;
    string Name;
    string Specialization;
    int Experience;
    static int NextID;
public:
    Doctor(bool Loading = false);
    static int GetNextID();
    void Add_Doctor();
    void Show_Doctor();
    void display_short_info();
    void Update_Doctor();
    bool matchID(int id);
    bool Get_ID(int id);
    bool searchbyName(string name);
    void SaveToFile(ofstream &file) const;
    void LoadFromFile(ifstream &file);
};
void SaveDoctorsToFile(const vector<Doctor> &doctors);
void LoadDoctorsFromFile(vector<Doctor> &doctors);
