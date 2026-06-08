
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>

using namespace std;
namespace fs = std::filesystem;


void demo_perms(fs::perms p)
{
    std::cout
        << ((p & fs::perms::owner_read) != fs::perms::none ? "r" : "-") <<"\n"
        << ((p & fs::perms::owner_write) != fs::perms::none ? "w" : "-") << "\n"
        << ((p & fs::perms::owner_exec) != fs::perms::none ? "x" : "-") << "\n"

        << ((p & fs::perms::group_read) != fs::perms::none ? "r" : "-") << "\n"
        << ((p & fs::perms::group_write) != fs::perms::none ? "w" : "-") << "\n"
        << ((p & fs::perms::group_exec) != fs::perms::none ? "x" : "-") << "\n"

        << ((p & fs::perms::others_read) != fs::perms::none ? "r" : "-") << "\n"
        << ((p & fs::perms::others_write) != fs::perms::none ? "w" : "-") << "\n"
        << ((p & fs::perms::others_exec) != fs::perms::none ? "x" : "-") << "\n"

        << '\n';
}

int main()
{
    cout << "----filesystem DEMO----" << endl;

    fs::path work_dir = "DemoFolder";

    if (!fs::exists(work_dir)) {
        fs::create_directory(work_dir);
        cout << "The folder: " << work_dir.filename() << " created!" << endl;
    }
    
    fs::create_directories(work_dir / "Data" / "Images");

    std::ofstream file(work_dir / "test.txt", std:: ios::app);
    file << "Hello, World!\n";

    file.close();

    if (fs::exists(work_dir / "test.txt")) {
        cout << "The file exists!" << endl;
    }

    uintmax_t file_size = fs::file_size(work_dir / "test.txt");
    uintmax_t directory_size = fs::file_size(work_dir);

    cout << "File size: " << file_size << endl;
    cout << "Directory size: " << directory_size << endl;

    string absolute_path = fs::absolute(work_dir).string();

    cout << "Absolute path: " << absolute_path << endl;

    fs::copy_file( //Копирования файлов
        work_dir / "test.txt",
        work_dir / "test2.txt",
        fs::copy_options::overwrite_existing // Перезаписует файлы
    );

    cout << "Copied" << endl;

    fs::rename( // Перезапись файлов
        work_dir / "test2.txt",
        work_dir / "test5.txt"
        );

    cout << "Rename" << endl;

    for (const auto& file : fs::directory_iterator(work_dir)) {
        cout << file.path().filename() << endl;
        cout << fs::absolute(file.path()) << endl;
    }

    //Посчитать количество файлов, и количество файлов в папке
    int files_count = 0, directories_count = 0, some_count = 0;
    for (const auto& file : fs::directory_iterator(work_dir)) {
        cout << file.path().filename() << endl;
        if (fs::is_regular_file(file)) {
            files_count++;
        }
        else if(fs::is_directory(work_dir)) {
            directories_count++;
        }
        else {
            some_count++;
        }
    }

    cout << "File count: " << files_count << endl;
    cout << "Directories count : " << directories_count << endl;
    cout << "Some cont: " << some_count << endl;

    cout << "------Permissions------" << endl;
    fs::perms permissions = fs::status(work_dir / "test.txt").permissions();
    demo_perms(permissions);



    return 0;
}

