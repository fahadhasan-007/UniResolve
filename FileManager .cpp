#include "FileManager.h"
#include <iomanip>
#include <sstream>
#include <vector>

// Save all complaints
void FileManager::saveComplaints(const ComplaintManager &manager)
{
    ofstream outFile("complaints.txt");

    if (!outFile)
    {
        cout << "Error opening file for saving!" << endl;
        return;
    }

    const vector<Complaint>& complaints = manager.getComplaints();

    // Save each complaint
    for (size_t i = 0; i < complaints.size(); i++)
    {
        const Complaint& complaint = complaints[i];

        outFile
            << complaint.getComplaintID() << " "
            << quoted(complaint.getStudentID()) << " "
            << quoted(complaint.getCategory()) << " "
            << quoted(complaint.getLocation()) << " "
            << quoted(complaint.getDescription()) << " "
            << quoted(complaint.getPriority()) << " "
            << quoted(complaint.getStatus())
            << '\n';
    }

    outFile.flush();

    if (!outFile)
    {
        cout << "Error writing complaint data!" << endl;
        return;
    }

    outFile.close();

    if (!outFile)
    {
        cout << "Error closing complaint file!" << endl;
        return;
    }

    cout << "Complaints saved successfully!" << endl;
}


// Load all complaints
void FileManager::loadComplaints(ComplaintManager &manager)
{
    ifstream inFile("complaints.txt");

    if (!inFile)
    {
        cout << "No previous complaint data found." << endl;
        return;
    }

    vector<Complaint> loadedComplaints;

    string line;
    int lineNumber = 0;
    int skippedRecords = 0;

    while (getline(inFile, line))
    {
        lineNumber++;

        // Skip empty lines
        if (line.empty())
        {
            continue;
        }

        istringstream record(line);

        int id;

        string studentID;
        string category;
        string location;
        string description;
        string priority;
        string status;

        // Read all seven fields
        if (!(record
            >> id
            >> quoted(studentID)
            >> quoted(category)
            >> quoted(location)
            >> quoted(description)
            >> quoted(priority)
            >> quoted(status)))
        {
            cout << "Invalid record at line "
                 << lineNumber << ". Skipping..." << endl;

            skippedRecords++;
            continue;
        }

        // Check for unexpected extra data
        record >> ws;

        if (!record.eof())
        {
            cout << "Extra data at line "
                 << lineNumber << ". Skipping..." << endl;

            skippedRecords++;
            continue;
        }

        // Validate complaint ID
        if (id < 1001)
        {
            cout << "Invalid complaint ID at line "
                 << lineNumber << ". Skipping..." << endl;

            skippedRecords++;
            continue;
        }

        // Validate priority
        if (
            priority != "High" &&
            priority != "Medium" &&
            priority != "Low")
        {
            cout << "Invalid priority at line "
                 << lineNumber << ". Skipping..." << endl;

            skippedRecords++;
            continue;
        }

        // Validate status
        if (
            status != "Pending" &&
            status != "Assigned" &&
            status != "In Progress" &&
            status != "Resolved")
        {
            cout << "Invalid status at line "
                 << lineNumber << ". Skipping..." << endl;

            skippedRecords++;
            continue;
        }

        // Create complaint object
        Complaint complaint(
            id,
            studentID,
            category,
            location,
            description,
            priority
        );

        // Restore saved status
        complaint.setStatus(status);

        loadedComplaints.push_back(complaint);
    }

    // Check for file reading errors
    if (inFile.bad())
    {
        cout << "Error reading complaint file!" << endl;
        return;
    }

    inFile.close();

    // Replace current records with loaded records
    manager.clearComplaints();

    int loadedCount = 0;

    for (size_t i = 0; i < loadedComplaints.size(); i++)
    {
        if (manager.addLoadedComplaint(loadedComplaints[i]))
        {
            loadedCount++;
        }
        else
        {
            cout << "Duplicate complaint ID found: "
                 << loadedComplaints[i].getComplaintID()
                 << ". Skipping..." << endl;

            skippedRecords++;
        }
    }

    cout << "\nComplaints loaded successfully!" << endl;
    cout << "Total loaded: " << loadedCount << endl;
    cout << "Total skipped: " << skippedRecords << endl;
}