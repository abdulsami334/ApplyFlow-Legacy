



#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

struct Application
{
    int id;
    string company;
    string position;
    string date;
    string status;
    string notes;
};

vector<Application> applications;

void loadApplications()
{
    ifstream file("applications.txt");

    if (!file.is_open())
        return;

    string line;

    while (getline(file, line))
    {
        vector<string> fields;
        string temp = "";

        for (char c : line)
        {
            if (c == '|')
            {
                fields.push_back(temp);
                temp = "";
            }
            else
            {
                temp += c;
            }
        }

        fields.push_back(temp);

        if (fields.size() != 6)
            continue;

        Application app;

        app.id = stoi(fields[0]);
        app.company = fields[1];
        app.position = fields[2];
        app.date = fields[3];
        app.status = fields[4];
        app.notes = fields[5];

        applications.push_back(app);
    }

    file.close();
}

void saveApplications()
{
    ofstream file("applications.txt");

    for (auto &app : applications)
    {
        file << app.id << "|"
             << app.company << "|"
             << app.position << "|"
             << app.date << "|"
             << app.status << "|"
             << app.notes << endl;
    }

    file.close();
}

int generateId()
{
    int maxId = 0;

    for (auto &app : applications)
    {
        if (app.id > maxId)
            maxId = app.id;
    }

    return maxId + 1;
}

void addApplication()
{
    Application app;

    app.id = generateId();

    cin.ignore();

    cout << "\nCompany Name: ";
    getline(cin, app.company);

    cout << "Position: ";
    getline(cin, app.position);

    cout << "Application Date: ";
    getline(cin, app.date);

    cout << "Status (Applied/Screening/Interview/Offer/Rejected): ";
    getline(cin, app.status);

    cout << "Notes: ";
    getline(cin, app.notes);

    applications.push_back(app);

    saveApplications();

    cout << "\nApplication Added Successfully.\n";
}

void viewApplications()
{
    cout << "\n========== APPLICATIONS ==========\n";

    if (applications.empty())
    {
        cout << "No Applications Found.\n";
        return;
    }

    for (auto &app : applications)
    {
        cout << "\nID: " << app.id
             << "\nCompany: " << app.company
             << "\nPosition: " << app.position
             << "\nDate: " << app.date
             << "\nStatus: " << app.status
             << "\nNotes: " << app.notes
             << "\n----------------------------------\n";
    }
}

void updateStatus()
{
    int id;

    cout << "\nEnter Application ID: ";
    cin >> id;

    cin.ignore();

    for (auto &app : applications)
    {
        if (app.id == id)
        {
            cout << "New Status: ";
            getline(cin, app.status);

            saveApplications();

            cout << "\nStatus Updated Successfully.\n";
            return;
        }
    }

    cout << "\nApplication Not Found.\n";
}

void deleteApplication()
{
    int id;

    cout << "\nEnter Application ID: ";
    cin >> id;

    for (int i = 0; i < applications.size(); i++)
    {
        if (applications[i].id == id)
        {
            applications.erase(applications.begin() + i);

            saveApplications();

            cout << "\nApplication Deleted Successfully.\n";
            return;
        }
    }

    cout << "\nApplication Not Found.\n";
}

void searchApplications()
{
    string keyword;

    cin.ignore();

    cout << "\nSearch Company or Position: ";
    getline(cin, keyword);

    bool found = false;

    for (auto &app : applications)
    {
        if (app.company.find(keyword) != string::npos ||
            app.position.find(keyword) != string::npos)
        {
            cout << "\nID: " << app.id
                 << "\nCompany: " << app.company
                 << "\nPosition: " << app.position
                 << "\nStatus: " << app.status
                 << "\n-----------------------------\n";

            found = true;
        }
    }

    if (!found)
        cout << "\nNo Matching Applications Found.\n";
}

void viewStatistics()
{
    int applied = 0;
    int screening = 0;
    int interview = 0;
    int offer = 0;
    int rejected = 0;

    for (auto &app : applications)
    {
        if (app.status == "Applied")
            applied++;
        else if (app.status == "Screening")
            screening++;
        else if (app.status == "Interview")
            interview++;
        else if (app.status == "Offer")
            offer++;
        else if (app.status == "Rejected")
            rejected++;
    }

    cout << "\n========== STATISTICS ==========\n";
    cout << "Total Applications: " << applications.size() << endl;
    cout << "Applied: " << applied << endl;
    cout << "Screening: " << screening << endl;
    cout << "Interview: " << interview << endl;
    cout << "Offers: " << offer << endl;
    cout << "Rejected: " << rejected << endl;
}

int main()
{
    loadApplications();

    int choice;

    while (true)
    {
        cout << "\n=====================================\n";
        cout << "         APPLYFLOW LEGACY\n";
        cout << "=====================================\n";
        cout << "1. Add Application\n";
        cout << "2. View Applications\n";
        cout << "3. Update Status\n";
        cout << "4. Delete Application\n";
        cout << "5. Search Applications\n";
        cout << "6. View Statistics\n";
        cout << "0. Exit\n";
        cout << "=====================================\n";
        cout << "Enter Choice: ";

        cin >> choice;

        switch (choice)
        {
        case 1:
            addApplication();
            break;
        case 2:
            viewApplications();
            break;
        case 3:
            updateStatus();
            break;
        case 4:
            deleteApplication();
            break;
        case 5:
            searchApplications();
            break;
        case 6:
            viewStatistics();
            break;
        case 0:
            saveApplications();
            cout << "\nGoodbye!\n";
            return 0;
        default:
            cout << "\nInvalid Choice.\n";
        }
    }

    return 0;
}
