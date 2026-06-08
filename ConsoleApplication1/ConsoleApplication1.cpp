#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>

using namespace std;
namespace fs = filesystem;

const string BASE_DIR = "DemoFolder";

void printMenu() {
    cout << "-----File Manager-----\n";
    cout << "1. | Create directory\n";
    cout << "2. | Create txt\n";
    cout << "3. | Number of files\n";
    cout << "4. | Rename file\n";
    cout << "5. | Copy file\n";
    cout << "6. | File path\n";
    cout << "0. | Exit\n";
    cout << ">>> ";
}

void createDirectory() {
    string name;
    cout << "Directory name: ";
    cin >> name;
    fs::path p = BASE_DIR + "/" + name;
    if (fs::exists(p)) {
        cout << "Already exists!\n";
    }
    else {
        fs::create_directories(p);
        cout << "Created: " << p.string() << "\n";
    }
}

void createTxt() {
    string name;
    cout << "File name: ";
    cin >> name;
    fs::path p = BASE_DIR + "/" + name + ".txt";
    ofstream f(p);
    f << "";
    f.close();
    cout << "Created: " << p.string() << "\n";
}

void countFiles() {
    int files = 0, dirs = 0;
    for (const auto& entry : fs::recursive_directory_iterator(BASE_DIR)) {
        if (fs::is_regular_file(entry)) files++;
        else if (fs::is_directory(entry)) dirs++;
    }
    cout << "Files: " << files << "\n";
    cout << "Directories: " << dirs << "\n";
}

void renameFile() {
    string oldName, newName;
    cout << "Old name: ";
    cin >> oldName;
    cout << "New name: ";
    cin >> newName;
    fs::path from = BASE_DIR + "/" + oldName;
    fs::path to = BASE_DIR + "/" + newName;
    if (!fs::exists(from)) {
        cout << "File not found!\n";
        return;
    }
    fs::rename(from, to);
    cout << "Renamed: " << oldName << " -> " << newName << "\n";
}

void copyFile() {
    string src, dst;
    cout << "Source file: ";
    cin >> src;
    cout << "Destination file: ";
    cin >> dst;
    fs::path from = BASE_DIR + "/" + src;
    fs::path to = BASE_DIR + "/" + dst;
    if (!fs::exists(from)) {
        cout << "File not found!\n";
        return;
    }
    fs::copy_file(from, to, fs::copy_options::overwrite_existing);
    cout << "Copied: " << src << " -> " << dst << "\n";
}

void filePath() {
    string name;
    cout << "File name: ";
    cin >> name;
    fs::path p = BASE_DIR + "/" + name;
    if (!fs::exists(p)) {
        cout << "File not found!\n";
        return;
    }
    cout << "File path: " << fs::absolute(p).string() << "\n";
}

int main() {
    if (!fs::exists(BASE_DIR))
        fs::create_directory(BASE_DIR);

    int choice;
    do {
        printMenu();
        cin >> choice;
        cout << "\n";
        switch (choice) {
        case 1: createDirectory(); break;
        case 2: createTxt();       break;
        case 3: countFiles();      break;
        case 4: renameFile();      break;
        case 5: copyFile();        break;
        case 6: filePath();        break;
        case 0: cout << "\n"; break;
        default: cout << "Unknown option\n";
        }
        cout << "\n";
    } while (choice != 0);

    return 0;
}