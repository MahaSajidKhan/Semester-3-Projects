# Election Management System

A comprehensive C++ application for managing elections using data structures and algorithms. This system handles voter registration, candidate registration, vote casting, and election results.

## Features

- **Voter Registration**: Register voters with validation (age >= 18)
- **Candidate Registration**: Register candidates with party affiliation
- **Area-based Voting**: Manage voting in different geographical areas
- **Vote Casting**: Secure vote casting with duplicate prevention
- **Election Results**: Display election results with vote counts
- **Data Persistence**: Save and load election data from files
- **Duplicate Prevention**: Ensure one party only has one candidate per area

## Technical Details

### Data Structures Used
- **Linked Lists**: Used for storing voters and candidates
- **Dynamic Memory Management**: Efficient allocation and deallocation

### Core Components

#### Voter Structure
```cpp
struct Voter {
    string name;
    string cnic;
    string dob;
    int age;
    string areaCode;
    bool hasVoted;
    Voter* next;
};
```

#### Candidate Structure
```cpp
struct Candidate {
    string name;
    string cnic;
    string dob;
    int age;
    string party;
    string areaCode;
    int votes;
    Candidate* next;
};
```

## Key Functions

- `registerVoter()` - Register a new voter with validation
- `registerCandidate()` - Register a new candidate with party constraints
- `castVote()` - Allow a voter to cast their vote
- `displayResults()` - Show election results
- `viewRegisteredVoters()` - Display all registered voters
- `displayAreaCandidates()` - Show candidates in a specific area
- `saveDataToFile()` - Persist election data
- `loadDataFromFile()` - Load election data from disk
- `calculateAge()` - Compute voter/candidate age from DOB

## Requirements

- Dev C++ IDE (or any C++ compiler)
- Windows environment

## Compilation & Execution

### Using Dev C++
1. Open Dev C++
2. Go to **File → Open Project** and select `ElectionManagementSystem.cpp`
3. Click **Compile & Run** (or press `F11`)
4. The program will execute in the console window

## Usage

Once compiled and run in Dev C++, follow the interactive menu to:
1. Register voters and candidates
2. Cast votes
3. View election results
4. Manage election data

## Validation Rules

- **Age Requirement**: Voters and candidates must be at least 18 years old
- **Duplicate Voting**: Each voter can vote only once per election
- **Party Constraints**: Only one candidate per party per area
- **CNIC Verification**: Candidates and voters must have unique CNIC numbers

## File Operations

The system can save and load election data using file I/O operations:
- Voter data is stored with all personal information
- Candidate data includes vote counts
- Data persists between sessions

## Future Enhancements

- Support for multiple election rounds
- Postal voting system
- Voter demographics analysis
- Real-time result updates
- Enhanced security features
- Cross-platform compatibility

## License

This project is created for educational and academic purposes as part of a university Data Structures and Algorithms (DSA) course.


## Author

**Maha Sajid Khan**  
BS Computer Science Student

