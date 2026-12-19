
#include <iostream>
#include <string>
#include <limits>

#include "ComplaintManager.h"
#include "FileManager.h"

using namespace std;

// Get integer input safely
int getIntegerInput()
{
    int number;

    while (!(cin >> number))
    {
        cout << "Invalid input! Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return number;
}

// Display main menu
void displayMenu()
{
    cout << "\n====================================\n";
    cout << "       UNIRESOLVE COMPLAINT SYSTEM\n";
    cout << "====================================\n";
    cout << "1. Add New Complaint\n";
    cout << "2. View All Complaints\n";
    cout << "3. Update Complaint Status\n";
    cout << "4. Update Complaint Priority\n";
    cout << "5. Delete Complaint\n";
    cout << "6. Exit\n";
    cout << "====================================\n";
    cout << "Enter your choice: ";
}

// Add a new complaint
void addNewComplaint(
    ComplaintManager &manager,
    FileManager &fileManager)
{
    string studentID, category, location, description;

    cout << "\n========== ADD NEW COMPLAINT ==========\n";

    cout << "Enter Student ID: ";
    getline(cin, studentID);

    cout << "\nSelect Complaint Category:\n";
    cout << "1. Electrical\n";
    cout << "2. Water\n";
    cout << "3. AC\n";
    cout << "4. Fan\n";
    cout << "5. Projector\n";
    cout << "6. Door/Lock\n";
    cout << "7. Wi-Fi\n";
    cout << "8. Furniture\n";
    cout << "9. Other\n";
    cout << "Enter category choice: ";

    int categoryChoice = getIntegerInput();

    switch (categoryChoice)
    {
    case 1:
        category = "Electrical";
        break;

    case 2:
        category = "Water";
        break;

    case 3:
        category = "AC";
        break;

    case 4:
        category = "Fan";
        break;

    case 5:
        category = "Projector";
        break;

    case 6:
        category = "Door/Lock";
        break;

    case 7:
        category = "Wi-Fi";
        break;

    case 8:
        category = "Furniture";
        break;

    case 9:
        category = "Other";
        break;

    default:
        cout << "\nInvalid category choice!\n";
        return;
    }

    cout << "Enter Location: ";
    getline(cin, location);

    cout << "Enter Complaint Description: ";
    getline(cin, description);

    int complaintID = manager.addComplaint(
        studentID,
        category,
        location,
        description);

    if (complaintID == -1)
    {
        cout << "\nFailed to submit complaint!\n";
        cout << "Invalid complaint category.\n";
        return;
    }

    cout << "\nComplaint submitted successfully!\n";
    cout << "Your Complaint ID is: " << complaintID << endl;

    // Save complaints after successful addition
    fileManager.saveComplaints(manager);
}

// Update complaint status
void updateComplaintStatus(
    ComplaintManager &manager,
    FileManager &fileManager)
{
    int id;
    string newStatus;

    cout << "\n========== UPDATE COMPLAINT STATUS ==========\n";

    cout << "Enter Complaint ID: ";
    id = getIntegerInput();

    cout << "\nSelect New Status:\n";
    cout << "1. Assigned\n";
    cout << "2. In Progress\n";
    cout << "3. Resolved\n";
    cout << "Enter your choice: ";

    int statusChoice = getIntegerInput();

    switch (statusChoice)
    {
    case 1:
        newStatus = "Assigned";
        break;

    case 2:
        newStatus = "In Progress";
        break;

    case 3:
        newStatus = "Resolved";
        break;

    default:
        cout << "\nInvalid status choice!\n";
        return;
    }

    if (manager.updateStatus(id, newStatus))
    {
        cout << "\nComplaint status updated successfully!\n";

        // Save complaints after successful status update
        fileManager.saveComplaints(manager);
    }
    else
    {
        cout << "\nStatus update failed!\n";
        cout << "Invalid Complaint ID or status transition.\n";
    }
}

// Update complaint priority
void updateComplaintPriority(
    ComplaintManager &manager,
    FileManager &fileManager)
{
    int id;
    string newPriority;

    cout << "\n========== UPDATE COMPLAINT PRIORITY ==========\n";

    cout << "Enter Complaint ID: ";
    id = getIntegerInput();

    cout << "\nSelect New Priority:\n";
    cout << "1. High\n";
    cout << "2. Medium\n";
    cout << "3. Low\n";
    cout << "Enter your choice: ";

    int priorityChoice = getIntegerInput();

    switch (priorityChoice)
    {
    case 1:
        newPriority = "High";
        break;

    case 2:
        newPriority = "Medium";
        break;

    case 3:
        newPriority = "Low";
        break;

    default:
        cout << "\nInvalid priority choice!\n";
        return;
    }

    if (manager.updatePriority(id, newPriority))
    {
        cout << "\nComplaint priority updated successfully!\n";

        // Save complaints after successful priority update
        fileManager.saveComplaints(manager);
    }
    else
    {
        cout << "\nPriority update failed!\n";
        cout << "Invalid Complaint ID or priority.\n";
    }
}

// Delete complaint
void deleteComplaint(
    ComplaintManager &manager,
    FileManager &fileManager)
{
    int id;

    cout << "\n========== DELETE COMPLAINT ==========\n";

    cout << "Enter Complaint ID: ";
    id = getIntegerInput();

    cout << "\nAre you sure you want to delete this complaint?\n";
    cout << "1. Yes\n";
    cout << "2. No\n";
    cout << "Enter your choice: ";

    int confirmation = getIntegerInput();

    if (confirmation == 1)
    {
        if (manager.deleteComplaint(id))
        {
            cout << "\nComplaint deleted successfully!\n";

            // Save complaints after successful deletion
            fileManager.saveComplaints(manager);
        }
        else
        {
            cout << "\nDeletion failed! Complaint ID not found.\n";
        }
    }
    else if (confirmation == 2)
    {
        cout << "\nDeletion cancelled.\n";
    }
    else
    {
        cout << "\nInvalid choice! Deletion cancelled.\n";
    }
}

// Main function
int main()
{
    ComplaintManager manager;
    FileManager fileManager;

    int choice;

    cout << "\n====================================\n";
    cout << "       WELCOME TO UNIRESOLVE\n";
    cout << " University Complaint Management\n";
    cout << "====================================\n";

    // Load previously saved complaints at startup
    fileManager.loadComplaints(manager);

    do
    {
        displayMenu();

        choice = getIntegerInput();

        switch (choice)
        {
        case 1:
            addNewComplaint(manager, fileManager);
            break;

        case 2:
            manager.viewAllComplaints();
            break;

        case 3:
            updateComplaintStatus(manager, fileManager);
            break;

        case 4:
            updateComplaintPriority(manager, fileManager);
            break;

        case 5:
            deleteComplaint(manager, fileManager);
            break;

        case 6:
            cout << "\nThank you for using UNIRESOLVE!\n";
            cout << "Exiting program...\n";
            break;

        default:
            cout << "\nInvalid choice! Please select 1-6.\n";
        }

    } while (choice != 6);

    return 0;
}
