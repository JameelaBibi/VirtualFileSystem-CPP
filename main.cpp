#include <iostream>
#include <unordered_map>
using namespace std;

class File {
public:
    string name;
    File(string n) { name = n; }
};

class Folder {
public:
    string name;
    unordered_map<string, Folder*> subFolders;
    unordered_map<string, File*> files;

    Folder(string n) { name = n; }
};


Folder* root = new Folder("Root");


unordered_map<string, string> fileMap;
unordered_map<string, string> folderMap;

Folder* getFolder(Folder* current, string path) {
    if (path == "Root") return root;
    Folder* temp = root;
    size_t pos = 0;
    string token;
    while ((pos = path.find('/')) != string::npos) {
        token = path.substr(0, pos);
        if (temp->subFolders.find(token) != temp->subFolders.end())
            temp = temp->subFolders[token];
        else return nullptr;
        path.erase(0, pos + 1);
    }
    if (!path.empty()) {
        if (temp->subFolders.find(path) != temp->subFolders.end())
            temp = temp->subFolders[path];
        else return nullptr;
    }
    return temp;
}

void createFolder() {
    string path, name;
    cout << "Enter Path (e.g Root/work): ";
    cin >> path;
    cout << "Enter Folder Name: ";
    cin >> name;
    Folder* parent = getFolder(root, path);
    if (!parent) { cout << "Path Not Found!\n"; return; }
    if (parent->subFolders.find(name) != parent->subFolders.end()) {
        cout << "Folder Already Exists!\n"; return;
    }
    parent->subFolders[name] = new Folder(name);
    folderMap[name] = path + "/" + name;
    cout << "Folder Created Successfully!\n";
}

void createFile() {
    string path, name;
    cout << "Enter Path (e.g Root/work): ";
    cin >> path;
    cout << "Enter File Name: ";
    cin >> name;
    Folder* parent = getFolder(root, path);
    if (!parent) { cout << "Path Not Found!\n"; return; }
    if (parent->files.find(name) != parent->files.end()) {
        cout << "File Already Exists!\n"; return;
    }
    parent->files[name] = new File(name);
    fileMap[name] = path + "/" + name;
    cout << "File Created Successfully!\n";
}

void deleteFile() {
    string path, name;
    cout << "Enter Path: ";
    cin >> path;
    cout << "Enter File Name: ";
    cin >> name;
    Folder* parent = getFolder(root, path);
    if (!parent) { cout << "Path Not Found!\n"; return; }
    if (parent->files.find(name) != parent->files.end()) {
        delete parent->files[name];
        parent->files.erase(name);
        fileMap.erase(name);
        cout << "File Deleted!\n";
    } else {
        cout << "File Not Found!\n";
    }
}

void deleteFolderRecursive(Folder* parent, string name) {
    if (parent->subFolders.find(name) != parent->subFolders.end()) {
        Folder* toDelete = parent->subFolders[name];

        for (auto& f : toDelete->files) fileMap.erase(f.first);

          for (auto& sf : toDelete->subFolders) {
            deleteFolderRecursive(toDelete, sf.first);
        }

        folderMap.erase(name);
        delete toDelete;
        parent->subFolders.erase(name);
        cout << "Folder Deleted Successfully!\n";
    } else {
        cout << "Folder Not Found!\n";
    }
}

void deleteFolderMenu() {
    string path, name;
    cout << "Enter Parent Path: ";
    cin >> path;
    cout << "Enter Folder Name: ";
    cin >> name;
    Folder* parent = getFolder(root, path);
    if (!parent) { cout << "Path Not Found!\n"; return; }
    deleteFolderRecursive(parent, name);
}

void searchFile() {
    string name;
    cout << "Enter File Name to Search: ";
    cin >> name;
    if (fileMap.find(name) != fileMap.end())
        cout << "File Found -> " << fileMap[name] << endl;
    else
        cout << "File Not Found\n";
}

void searchFolder() {
    string name;
    cout << "Enter Folder Name to Search: ";
    cin >> name;
    if (folderMap.find(name) != folderMap.end())
        cout << "Folder Found -> " << folderMap[name] << endl;
    else
        cout << "Folder Not Found\n";
}

void display(Folder* current, string indent) {
    cout << indent << current->name << "/\n";
    for (auto& f : current->files) {
        cout << indent << "  " << f.first << endl;
    }
    for (auto& sf : current->subFolders) {
        display(sf.second, indent + "  ");
    }
}

int main() {
    int ch;
    while (true) {
        cout << "\n===== Virtual File System =====\n";
        cout << "1. Create Folder\n";
        cout << "2. Create File\n";
        cout << "3. Delete File\n";
        cout << "4. Delete Folder\n";
        cout << "5. Search File\n";
        cout << "6. Search Folder\n";
        cout << "7. Display Structure\n";
        cout << "8. Exit\n";
        cout << "Enter Choice: ";
        cin >> ch;
        switch (ch) {
            case 1: createFolder(); break;
            case 2: createFile(); break;
            case 3: deleteFile(); break;
            case 4: deleteFolderMenu(); break;
            case 5: searchFile(); break;
            case 6: searchFolder(); break;
            case 7: display(root, ""); break;
            case 8: return 0;
            default: cout << "Invalid Option!\n";
        }
    }
}
