#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <cstddef>
using namespace std;

// Structure for Voter Node
struct Voter {
    string name;
    string cnic;
    string dob;
    int age;
    string areaCode;
    bool hasVoted = false;
    Voter* next;
};

// Structure for Candidate Node
struct Candidate {
    string name;
    string cnic;
    string dob;
    int age;
    string party;
    string areaCode;
    int votes = 0;
    Candidate* next;
};

// Global Linked List Pointers
Voter* voterHead = NULL;
Candidate* candidateHead = NULL;

// Function Prototypes
int calculateAge(string dob);
void registerVoter();
void registerCandidate();
void displayAreaCandidates(string areaCode);
void castVote();
void displayResults();
void viewRegisteredVoters();
void resetElectionData();
void deleteVoter(string cnic);
void deleteCandidate(string cnic);
void saveDataToFile();
void loadDataFromFile();
void clearScreen();
void centerText(const string& text);

// ** Clear Screen Function **
void clearScreen() {
    system("cls");
}

// ** Center Text Function **
void centerText(const string& text) {
    cout << setw((80 + text.length()) / 2) << text << endl;
}

// ** Calculate Age from Date of Birth **
int calculateAge(string dob) {
    int year, month, day;
    sscanf(dob.c_str(), "%d-%d-%d", &year, &month, &day);

    time_t t = time(0);
    tm* now = localtime(&t);
    int currentYear = now->tm_year + 1900;
    int currentMonth = now->tm_mon + 1;
    int currentDay = now->tm_mday;

    int age = currentYear - year;
    if (currentMonth < month || (currentMonth == month && currentDay < day)) {
        age--;
    }
    return age;
}



// ** Register a New Voter **
void registerVoter() {
    clearScreen();
    centerText("--- Register Voter ---");
    Voter* newVoter = new Voter;

    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, newVoter->name);
    cout << "Enter CNIC: ";
    cin >> newVoter->cnic;
    cout << "Enter Date of Birth (YYYY-MM-DD): ";
    cin >> newVoter->dob;

    newVoter->age = calculateAge(newVoter->dob);
    if (newVoter->age < 18) {
        centerText("Voter must be at least 18 years old!");
        delete newVoter;
        return;
    }

    cout << "Enter Area Code: ";
    cin >> newVoter->areaCode;
    newVoter->next = voterHead;
    voterHead = newVoter;

    centerText("Voter registered successfully!");
}


// Function to View Registered Voters
void viewRegisteredVoters() {
    clearScreen();
    centerText("--- Registered Voters ---");

    Voter* temp = voterHead;
    if (!temp) {
        centerText("No voters registered yet.");
        return;
    }

    while (temp) {
        cout << "Name: " << temp->name << ", CNIC: " << temp->cnic << ", DOB: " << temp->dob << ", Age: " << temp->age << endl;
        temp = temp->next;
    }
}

// ** Register a New Candidate **
void registerCandidate() {
    clearScreen();
    centerText("--- Register Candidate ---");
    Candidate* newCandidate = new Candidate;

    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, newCandidate->name);
    cout << "Enter CNIC: ";
    cin >> newCandidate->cnic;
    cout << "Enter Date of Birth (YYYY-MM-DD): ";
    cin >> newCandidate->dob;

    newCandidate->age = calculateAge(newCandidate->dob);
    if (newCandidate->age < 18) {
        centerText("Candidate must be at least 18 years old!");
        delete newCandidate;
        return;
    }

    cout << "Enter Party Name: ";
    cin.ignore();
    getline(cin, newCandidate->party);
    cout << "Enter Area Code: ";
    cin >> newCandidate->areaCode;

    // Check if another candidate from the same party is already contesting in this area
    Candidate* temp = candidateHead;
    while (temp) {
        if (temp->party == newCandidate->party && temp->areaCode == newCandidate->areaCode) {
            centerText("A candidate from this party is already contesting in this area!");
            delete newCandidate;
            return;
        }
        temp = temp->next;
    }

    newCandidate->next = candidateHead;
    candidateHead = newCandidate;

    centerText("Candidate registered successfully!");
}

// ** Display Candidates in an Area **
void displayAreaCandidates(string areaCode) {
    clearScreen();
    centerText("--- Candidates in Area: " + areaCode + " ---");
    Candidate* temp = candidateHead;
    bool found = false;
    while (temp) {
        if (temp->areaCode == areaCode) {
            cout << "Name: " << temp->name << ", Party: " << temp->party
                 << ", Votes: " << temp->votes << endl;
            found = true;
        }
        temp = temp->next;
    }
    if (!found) {
        centerText("No candidates found in this area.");
    }
}

// ** Cast Vote **
void castVote() {
    clearScreen();
    centerText("--- Cast Vote ---");
    string voterCnic, candidateName, areaCode;

    cout << "Enter Voter CNIC: ";
    cin >> voterCnic;

    Voter* voter = voterHead;
    while (voter && voter->cnic != voterCnic) {
        voter = voter->next;
    }

    if (!voter) {
        centerText("Voter not found!");
        return;
    }

    if (voter->hasVoted) {
        centerText("Voter has already cast their vote!");
        return;
    }

    cout << "Enter Area Code: ";
    cin >> areaCode;
    cout << "Enter Candidate Name: ";
    cin.ignore();
    getline(cin, candidateName);

    Candidate* candidate = candidateHead;
    while (candidate && (candidate->name != candidateName || candidate->areaCode != areaCode)) {
        candidate = candidate->next;
    }

    if (!candidate) {
        centerText("Candidate not found in this area!");
        return;
    }

    candidate->votes++;
    voter->hasVoted = true;
    centerText("Vote cast successfully!");
}

// ** Delete Voter **
void deleteVoter(string cnic) {
    clearScreen();
    centerText("--- Delete Voter ---");

    Voter* temp = voterHead;
    Voter* prev = NULL;

    while (temp && temp->cnic != cnic) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        centerText("Voter not found!");
        return;
    }

    if (!prev) {
        voterHead = temp->next;
    } else {
        prev->next = temp->next;
    }

    delete temp;
    centerText("Voter deleted successfully!");
}

// ** Delete Candidate **
void deleteCandidate(string cnic) {
    clearScreen();
    centerText("--- Delete Candidate ---");

    Candidate* temp = candidateHead;
    Candidate* prev = NULL;

    while (temp && temp->cnic != cnic) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        centerText("Candidate not found!");
        return;
    }

    if (!prev) {
        candidateHead = temp->next;
    } else {
        prev->next = temp->next;
    }

    delete temp;
    centerText("Candidate deleted successfully!");
}

// ** Save Data to Separate Files **
void saveDataToFile() {
    // Save Voters to "voters.txt"
    ofstream voterFile("voters.txt");
    Voter* voterTemp = voterHead;
    while (voterTemp) {
        voterFile << voterTemp->name << "\n" << voterTemp->cnic << "\n"
                  << voterTemp->dob << "\n" << voterTemp->age << "\n"
                  << voterTemp->areaCode << "\n" << voterTemp->hasVoted << "\n";
        voterTemp = voterTemp->next;
    }
    voterFile.close();

    // Save Candidates to "candidates.txt"
    ofstream candidateFile("candidates.txt");
    Candidate* candidateTemp = candidateHead;
    while (candidateTemp) {
        candidateFile << candidateTemp->name << "\n" << candidateTemp->cnic << "\n"
                      << candidateTemp->dob << "\n" << candidateTemp->age << "\n"
                      << candidateTemp->party << "\n" << candidateTemp->areaCode << "\n"
                      << candidateTemp->votes << "\n";
        candidateTemp = candidateTemp->next;
    }
    candidateFile.close();
}

// ** Load Data from Separate Files **
void loadDataFromFile() {
    // Load Voters from "voters.txt"
    ifstream voterFile("voters.txt");
    if (voterFile) {
        string name, cnic, dob, areaCode;
        int age;
        bool hasVoted;
        while (getline(voterFile, name) && getline(voterFile, cnic) &&
               getline(voterFile, dob) && voterFile >> age &&
               voterFile.ignore() && getline(voterFile, areaCode) &&
               voterFile >> hasVoted && voterFile.ignore()) {
            Voter* newVoter = new Voter;
            newVoter->name = name;
            newVoter->cnic = cnic;
            newVoter->dob = dob;
            newVoter->age = age;
            newVoter->areaCode = areaCode;
            newVoter->hasVoted = hasVoted;
            newVoter->next = voterHead;
            voterHead = newVoter;
        }
        voterFile.close();
    }
    
    
    
    
    
    

    // Load Candidates from "candidates.txt"
    ifstream candidateFile("candidates.txt");
    if (candidateFile) {
        string name, cnic, dob, party, areaCode;
        int age, votes;
        while (getline(candidateFile, name) && getline(candidateFile, cnic) &&
               getline(candidateFile, dob) && candidateFile >> age &&
               candidateFile.ignore() && getline(candidateFile, party) &&
               getline(candidateFile, areaCode) && candidateFile >> votes &&
               candidateFile.ignore()) {
            Candidate* newCandidate = new Candidate;
            newCandidate->name = name;
            newCandidate->cnic = cnic;
            newCandidate->dob = dob;
            newCandidate->age = age;
            newCandidate->party = party;
            newCandidate->areaCode = areaCode;
            newCandidate->votes = votes;
            newCandidate->next = candidateHead;
            candidateHead = newCandidate;
        }
        candidateFile.close();
    }
}

// ** Display Election Results **
void displayResults() {
    clearScreen();
    centerText("--- Election Results ---");
    Candidate* temp = candidateHead;
    if (!temp) {
        centerText("No candidates found!");
        return;
    }
    while (temp) {
        cout << "Candidate: " << temp->name << ", Party: " << temp->party
             << ", Area: " << temp->areaCode << ", Votes: " << temp->votes << endl;
        temp = temp->next;
    }
}

// ** Reset Election Data **
void resetElectionData() {
    clearScreen();
    centerText("--- Reset Election Data ---");

    // Clear Voter List
    while (voterHead) {
        Voter* temp = voterHead;
        voterHead = voterHead->next;
        delete temp;
    }

    // Clear Candidate List
    while (candidateHead) {
        Candidate* temp = candidateHead;
        candidateHead = candidateHead->next;
        delete temp;
    }

    // Remove Files
    ofstream voterFile("voters.txt", ios::trunc);
    voterFile.close();
    ofstream candidateFile("candidates.txt", ios::trunc);
    candidateFile.close();

    centerText("All election data has been reset!");
}

// ** Menu Function **
void menu() {
    int choice;
    do {
        clearScreen();
        centerText("--- Election Voting System ---");
        centerText("=======VOTER MENU========");
        centerText("1. Register Voter");
        centerText("2. Cast Vote");
        centerText("=======CANDIDATE MENU========");
        centerText("3. Register Candidate");
        centerText("=======ADMIN MENU========");
        centerText("4. Display Election Results");
        centerText("5. Display Candidates in an Area");
        centerText("6. View Registered Voters");
        centerText("7. Delete Voter");
        centerText("8. Delete Candidate");
        centerText("9. Reset Election Data");
        centerText("10. Exit");
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerVoter();
                break;
            case 2:
                
                 castVote();
                break;
            case 3:
               registerCandidate();
                break;
            case 4:
                displayResults();
                break;
            case 5: {
                string areaCode;
                cout << "Enter Area Code: ";
                cin >> areaCode;
                displayAreaCandidates(areaCode);
                break;
            }
            case 6:
                viewRegisteredVoters();
                break;
            case 7: {
                string cnic;
                cout << "Enter Voter CNIC to delete: ";
                cin >> cnic;
                deleteVoter(cnic);
                break;
            }
            case 8: {
                string cnic;
                cout << "Enter Candidate CNIC to delete: ";
                cin >> cnic;
                deleteCandidate(cnic);
                break;
            }
            case 9:
                resetElectionData();
                break;
            case 10:
                saveDataToFile();
                centerText("Thank you for using the Election Voting System!");
                return;
            default:
                centerText("Invalid choice! Please try again.");
        }
        system("pause");
    } while (true);
}

int main() {
    // Load data from files at the start
    loadDataFromFile();

    // Display the main menu
    menu();

    saveDataToFile();

    return 0;
}

