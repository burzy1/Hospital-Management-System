#include <iostream>
#include <algorithm>
#include <string>
#include <fstream>
#include <vector>
#include "Pat.h"
#include "Doc.h"
#include "App.h"
#include "Pres.h"
#include "Bill.h"
using namespace std;

int main()
{
    vector<Patient> patients;
    vector<Doctor> doctors;
    vector<Appointment> appointments;
    vector<Prescription> prescriptions;
    vector<Bill> bills;
    int choice;

    cout << "\n==========================================" << endl;
    cout << "   WELCOME TO PATIENT MANAGEMENT SYSTEM     " << endl;
    cout << "============================================" << endl;
    LoadPatientsFromFile(patients);
    LoadDoctorsFromFile(doctors);
    LoadAppointmentsFromFile(appointments);
    LoadPrescriptionsFromFile(prescriptions);
    LoadBillsFromFile(bills);

    while (true)
    {
        cout << "\n-----------------------------------------" << endl;
        cout << "             MAIN MENU                     " << endl;
        cout << "-------------------------------------------" << endl;
        cout << "  [1] Add Patient                          " << endl;
        cout << "  [2] View All Patients                    " << endl;
        cout << "  [3] Search Patient by ID                 " << endl;
        cout << "  [4] Search Patient by Name               " << endl;
        cout << "  [5] Update Patient                       " << endl;
        cout << "  [6] Delete Patient                       " << endl;
        cout << "  [7] Add Doctor                           " << endl;
        cout << "  [8] View All Doctors                     " << endl;
        cout << "  [9] Search Doctor by ID                  " << endl;
        cout << "  [10] Search Doctor by Name               " << endl;
        cout << "  [11] Update Doctor                       " << endl;
        cout << "  [12] Delete Doctor                       " << endl;
        cout << "  [13] Create Appointment                  " << endl;
        cout << "  [14] View All Appointments               " << endl;
        cout << "  [15] Create Prescription                 " << endl;
        cout << "  [16] View All Prescriptions              " << endl;
        cout << "  [17] View Patient History                " << endl;
        cout << "  [18] View Doctor's Dashboard             " << endl;
        cout << "  [19] View Patient link with Doctors      " << endl;
        cout << "  [20] Generate Bill                       " << endl;
        cout << "  [21] View All Bills                      " << endl;
        cout<<  "  [22] View total revenue                  " << endl;
        cout<<  "  [23] Search Bill by ID                   " << endl;
        cout << "  [0] Exit                                 " << endl;
        cout << "-------------------------------------------" << endl;
        cout << "  Enter your choice: ";
        cin >> choice;
        switch (choice)
        {
            //------------------ Patient Management ------------------//
        case 1:
        {
            Patient p1;
            cin.ignore();
            p1.AddDetailed();
            patients.push_back(p1);
            SavePatientsToFile(patients);
        }
        break;
        case 2:
            if (patients.empty())
            {
                cout << "\n  [!] No patients registered yet." << endl;
            }
            else
            {
                cout << "\n  Total Patients: " << patients.size() << endl;
                for (int i = 0; i < (int)patients.size(); i++)
                {
                    patients[i].DisplayShortInfo();
                }
            }
            break;
        case 3:
        {
            int searchID;
            cout << "\n Enter Patient ID: " << endl;
            cin >> searchID;
            bool found = false;
            for (int i = 0; i < (int)patients.size(); i++)
            {
                if (patients[i].matchID(searchID))
                {
                    patients[i].DisplayFound();
                    found = true;
                    break;
                }
            }
            if (!found)

                cout << "\n  [!] Patient with ID " << searchID << " not found." << endl;
        }
        break;
        case 4:
        {
            string Searchname;
            cout << "\n Enter Patient Name to search: " << endl;
            cin.ignore();
            getline(cin, Searchname);
            bool found = false;
            for (int i = 0; i < (int)patients.size(); i++)
            {
                if (patients[i].SearchPatient(Searchname))
                {
                    found = true;
                    break;
                }
            }
            if (!found)

                cout << "\n  [!] Patient '" << Searchname << "' not found." << endl;

            break;
        }
        case 5:
        {
            int updateID;
            cout << "\n  Enter Patient ID to update: ";
            cin >> updateID;
            bool found = false;
            for (int i = 0; i < (int)patients.size(); i++)
            {
                if (patients[i].matchID(updateID))
                {
                    patients[i].UpdateDetailed();
                    SavePatientsToFile(patients);
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "\n  [!] Patient ID " << updateID << " not found." << endl;
        }
        break;
        case 6:
        {
            int delID;
            cout << "\n  Enter Patient ID to delete: ";
            cin >> delID;
            bool found = false;
            for (int i = 0; i < (int)patients.size(); i++)
            {
                if (patients[i].getID() == delID)
                {
                    patients.erase(patients.begin() + i);
                    SavePatientsToFile(patients);
                    cout << "\n  [✓] Patient deleted successfully!" << endl;
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "\n  [!] Patient ID " << delID << " not found." << endl;
        }
        break;
        //------------------ Doctor Management ------------------//
        case 7:
        {
            Doctor d1;
            cin.ignore();
            d1.Add_Doctor();
            doctors.push_back(d1);
            SaveDoctorsToFile(doctors);
        }
        break;
        case 8:
        {
            if (doctors.empty())
            {
                cout << "\n  [!] No doctors registered yet." << endl;
            }
            else
            {
                cout << "\n  Total Doctors: " << doctors.size() << endl;
                for (int i = 0; i < (int)doctors.size(); i++)
                {
                    doctors[i].Show_Doctor();
                }
            }
        }
        break;
        case 9:
        {
            int searchID;
            cout << "\n Enter Doctor ID: " << endl;
            cin >> searchID;
            bool found = false;
            for (int i = 0; i < (int)doctors.size(); i++)
            {
                if (doctors[i].matchID(searchID))
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "\n  [!] Doctor with ID " << searchID << " not found." << endl;
        }
        break;
        case 10:
        {
            string Searchname;
            cout << "\n Enter Doctor Name to search: " << endl;
            cin.ignore();
            getline(cin, Searchname);
            bool found = false;
            for (int i = 0; i < (int)doctors.size(); i++)
            {
                if (doctors[i].searchbyName(Searchname))
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "\n  [!] Doctor '" << Searchname << "' not found." << endl;
        }
        break;

        case 11:
        {
            int updateID;
            cout << "\n  Enter Doctor ID to update: ";
            cin >> updateID;
            bool found = false;
            for (int i = 0; i < (int)doctors.size(); i++)
            {
                if (doctors[i].Get_ID(updateID))
                {
                    doctors[i].Update_Doctor();
                    SaveDoctorsToFile(doctors);
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "\n  [!] Doctor ID " << updateID << " not found." << endl;
        }
        break;

        case 12:
        {
            int delID;
            cout << "\n  Enter Doctor ID to delete: ";
            cin >> delID;
            bool found = false;
            for (int i = 0; i < (int)doctors.size(); i++)
            {
                if (doctors[i].Get_ID(delID))
                {
                    doctors.erase(doctors.begin() + i);
                    cout << "\n  [✓] Doctor deleted successfully!" << endl;
                    SaveDoctorsToFile(doctors);
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "\n  [!] Doctor ID " << delID << " not found." << endl;
        }
        break;
            //------------------ Appointment Management ------------------//

        case 13:
        {

            if (patients.empty())
            {
                cout << "\n  [!] No patients registered yet. Please add patients before creating appointments." << endl;
                break;
            }
            if (doctors.empty())
            {
                cout << "\n  [!] No doctors registered yet. Please add doctors before creating appointments." << endl;
                break;
            }
            Appointment a1;
            if (a1.Create_Appointment())
            {
                appointments.push_back(a1);
                SaveAppointmentsToFile(appointments);
            }
        }
        break;
        case 14:
        {
            if (appointments.empty())
            {
                cout << "\n  [!] No appointments scheduled yet." << endl;
            }
            else
            {
                cout << "\n  Total Appointments: " << appointments.size() << endl;
                for (int i = 0; i < (int)appointments.size(); i++)
                {
                    appointments[i].Show_Appointment();
                }
            }
        }
        break;
        case 15:
        {
            if (patients.empty())
            {
                cout << "\n  [!] No patients registered yet. Please add patients before creating prescriptions." << endl;
                break;
            }
            if (doctors.empty())
            {
                cout << "\n  [!] No doctors registered yet. Please add doctors before creating prescriptions." << endl;
                break;
            }
            Prescription p1(true);
            if (p1.Add_Prescription())
            {

                prescriptions.push_back(p1);
                SavePrescriptionsToFile(prescriptions);
            }
        }
        break;
        case 16:
        {
            if (prescriptions.empty())
            {
                cout << "\n  [!] No prescriptions created yet." << endl;
            }
            else
            {
                cout << "\n  Total Prescriptions: " << prescriptions.size() << endl;
                for (int i = 0; i < (int)prescriptions.size(); i++)
                {
                    prescriptions[i].Show_Prescription();
                }
            }
        }
        break;
        case 17:
        {
            int searchID;
            cout << "\n Enter Patient ID to view history: " << endl;
            cin >> searchID;
            bool found = false;
            for (int i = 0; i < (int)patients.size(); i++)
            {
                if (patients[i].matchID(searchID))
                {
                    patients[i].DisplayShortInfo();
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                cout << "\n  [!] Patient with ID " << searchID << " not found." << endl;
                break;
            }

            cout << "\n  --- Appointments for Patient ID --- " << searchID << " ---" << endl;
            bool hasAppointments = false;
            for (int i = 0; i < (int)appointments.size(); i++)
            {
                if (appointments[i].GetPatientID() == searchID)
                {
                    appointments[i].Show_Appointment();
                    hasAppointments = true;
                }
            }
            if (!hasAppointments)
                cout << "  No appointments found for this patient." << endl;

            cout << "\n  --- Prescriptions for Patient ID --- " << searchID << " ---" << endl;
            bool hasPrescriptions = false;
            for (int i = 0; i < (int)prescriptions.size(); i++)
            {
                if (prescriptions[i].GetPatientID() == searchID)
                {
                    prescriptions[i].Show_Prescription();
                    hasPrescriptions = true;
                }
            }
            if (!hasPrescriptions)
                cout << "  No prescriptions found for this patient." << endl;
        }
        break;
        case 18:
        {
            int searchID;
            cout << "\n Enter Doctor ID to view dashboard: " << endl;
            cin >> searchID;
            bool found = false;
            for (int i = 0; i < (int)doctors.size(); i++)
            {
                if (doctors[i].Get_ID(searchID))
                {
                    doctors[i].Show_Doctor();
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                cout << "\n  [!] Doctor with ID " << searchID << " not found." << endl;
                break;
            }

            cout << "\n  --- Appointments for Doctor ID --- " << searchID << " ---" << endl;
            bool hasAppointments = false;
            for (int i = 0; i < (int)appointments.size(); i++)
            {
                if (appointments[i].GetDoctorID() == searchID)
                {
                    appointments[i].Show_Appointment();
                    hasAppointments = true;
                }
            }
            if (!hasAppointments)
                cout << "  No appointments found for this doctor." << endl;

            cout << "\n  --- Prescriptions for Doctor ID --- " << searchID << " ---" << endl;
            bool hasPrescriptions = false;
            for (int i = 0; i < (int)prescriptions.size(); i++)
            {
                if (prescriptions[i].GetDoctorID() == searchID)
                {
                    prescriptions[i].Show_Prescription();
                    hasPrescriptions = true;
                }
            }
            if (!hasPrescriptions)
                cout << "  No prescriptions found for this doctor." << endl;
        }
        break;
        case 19:
        {
            int searchID;
            cout << "\n Enter Patient ID to view linked doctors: " << endl;
            cin >> searchID;
            bool found = false;
            for (int i = 0; i < (int)patients.size(); i++)
            {
                if (patients[i].matchID(searchID))
                {
                    patients[i].DisplayShortInfo();
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                cout << "\n  [!] Patient with ID " << searchID << " not found." << endl;
                break;
            }

            cout << "\n  --- Doctors linked to Patient ID --- " << searchID << " ---" << endl;
            vector<int> linkedDoctorIDs;
            for (int i = 0; i < (int)appointments.size(); i++)
            {
                if (appointments[i].GetPatientID() == searchID)
                {
                    int docID = appointments[i].GetDoctorID();
                    if (find(linkedDoctorIDs.begin(), linkedDoctorIDs.end(), docID) == linkedDoctorIDs.end())
                    {
                        linkedDoctorIDs.push_back(docID);
                    }
                }
            }
            if (linkedDoctorIDs.empty())
            {
                cout << "  No doctors linked to this patient." << endl;
            }
            else
            {
                for (int i = 0; i < (int)linkedDoctorIDs.size(); i++)
                {
                    int id = linkedDoctorIDs[i];
                    for (int j = 0; j < (int)doctors.size(); j++)
                    {
                        if (doctors[j].Get_ID(id))
                        {
                            doctors[j].Show_Doctor();
                            break;
                        }
                    }
                }
            }
        }
        break;
        case 20:
        {
            if (patients.empty())
            {
                cout << "No patients available.\n";
                break;
            }

            Bill b1;
            if (b1.CreateBill())
            {
                bills.push_back(b1);
            }
        }
        break;
        case 21:
        {
            if (bills.empty())
            {
                cout << "No bills generated yet.\n";
            }
            else
            {
                for (int i = 0; i < bills.size(); i++)
                {
                    bills[i].ShowBill();
                }
            }
        }
        case 22:
        {
            double totalRevenue = 0.0;
            for (int i = 0; i < bills.size(); i++)
            {
                if (bills[i].GetStatus() == "Paid")
                {
                    totalRevenue += bills[i].GetTotalAmount();
                }
            }
            cout << "\n  Total Revenue from Paid Bills: $" << totalRevenue << endl;
        }
        case 23:
        {
            int searchID;
            cout << "\n Enter Bill ID to search: " << endl;
            cin >> searchID;
            bool found = false;
            for (int i = 0; i < (int)bills.size(); i++)
            {
                if (bills[i].GetBillID() == searchID)
                {
                    bills[i].ShowBill();
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "\n  [!] Bill with ID " << searchID << " not found." << endl;
        }

        case 0:
            SavePatientsToFile(patients);
            SaveDoctorsToFile(doctors);
            SaveAppointmentsToFile(appointments);
            SavePrescriptionsToFile(prescriptions);
            SaveBillsToFile(bills);
            cout << "\n  Exiting... Goodbye!" << endl;
            return 0;

        default:
            cout << "\n  [!] Invalid choice. Please enter 0-19  ." << endl;
        }
    }

    return 0;
}